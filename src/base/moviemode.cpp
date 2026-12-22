/*
 * Bittorrent Client using Qt and libtorrent.
 * Copyright (C) 2026  Luis Perez
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
 *
 * In addition, as a special exception, the copyright holders give permission to
 * link this program with the OpenSSL project's "OpenSSL" library (or with
 * modified versions of it that use the same license as the "OpenSSL" library),
 * and distribute the linked executables. You must obey the GNU General Public
 * License in all respects for all of the code used other than "OpenSSL".  If you
 * modify file(s), you may extend this exception to your version of the file(s),
 * but you are not obligated to do so. If you do not wish to do so, delete this
 * exception statement from your version.
 */

#include "moviemode.h"

#include <QtSystemDetection>

#ifdef Q_OS_LINUX
#include <QCoreApplication>
#include <QDeadlineTimer>
#include <QDir>
#include <QFile>
#include <QStringList>
#include <QTimer>

#include "base/bittorrent/session.h"
#include "base/global.h"
#include "base/logger.h"

namespace
{
    const int CHECK_INTERVAL_MS = 2000;
    // Tiempo que se espera a que aparezca VLC después de pedir una película
    const int PLAYER_START_TIMEOUT_MS = 60000;

    bool vlcOpen = false;
    bool changedByUs = false;
    bool waitingForPlayer = false;
    QDeadlineTimer playerStartDeadline;

    bool isVlcRunning()
    {
        const QStringList pids = QDir(u"/proc"_s).entryList(QDir::Dirs | QDir::NoDotAndDotDot);
        for (const QString &pid : pids)
        {
            if (pid.isEmpty() || !pid.at(0).isDigit())
                continue;

            QFile commFile {u"/proc/"_s + pid + u"/comm"_s};
            if (!commFile.open(QIODevice::ReadOnly))
                continue;

            if (commFile.readAll().trimmed() == "vlc")
                return true;
        }
        return false;
    }

    void slowDown()
    {
        auto *session = BitTorrent::Session::instance();
        if (!session || session->isAltGlobalSpeedLimitEnabled())
            return;

        session->setAltGlobalSpeedLimitEnabled(true);
        changedByUs = true;
        LogMsg(QCoreApplication::translate("MovieMode", "Modo película: velocidad reducida. Límites alternativos: bajada %1 KiB/s, subida %2 KiB/s (0 = sin límite).")
            .arg(QString::number(session->altGlobalDownloadSpeedLimit() / 1024), QString::number(session->altGlobalUploadSpeedLimit() / 1024)));
    }

    void checkPlayer()
    {
        const bool wasOpen = vlcOpen;
        vlcOpen = isVlcRunning();

        if (vlcOpen)
        {
            waitingForPlayer = false;
            if (!wasOpen)
                slowDown();
            return;
        }

        if (waitingForPlayer && !playerStartDeadline.hasExpired())
            return;

        waitingForPlayer = false;
        MovieMode::restore();
    }
}

void MovieMode::startWatcher(QObject *parent)
{
    auto *timer = new QTimer(parent);
    QObject::connect(timer, &QTimer::timeout, parent, &checkPlayer);
    timer->start(CHECK_INTERVAL_MS);
}

void MovieMode::movieRequested()
{
    waitingForPlayer = true;
    playerStartDeadline.setRemainingTime(PLAYER_START_TIMEOUT_MS);
    slowDown();
}

void MovieMode::restore()
{
    if (!changedByUs)
        return;

    changedByUs = false;
    auto *session = BitTorrent::Session::instance();
    if (!session || !session->isAltGlobalSpeedLimitEnabled())
        return;

    session->setAltGlobalSpeedLimitEnabled(false);
    LogMsg(QCoreApplication::translate("MovieMode", "Modo película terminado: se quitan los límites de velocidad alternativos."));
}
#else
void MovieMode::startWatcher([[maybe_unused]] QObject *parent) {}
void MovieMode::movieRequested() {}
void MovieMode::restore() {}
#endif
