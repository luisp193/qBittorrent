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

#pragma once

class QObject;

// Propio: "modo película". Mientras se ve una película se activan los límites
// de velocidad alternativos (la tortuga) y se quitan al cerrar VLC.
// Solo hace algo en Linux.
namespace MovieMode
{
    // Vigila si VLC está abierto. Llamar una vez, con la sesión ya creada.
    void startWatcher(QObject *parent);

    // Baja la velocidad al momento, sin esperar a que VLC aparezca.
    // Llamar justo antes de abrir una película.
    void movieRequested();

    // Quita la tortuga si la puso el modo película. Llamar al salir.
    void restore();
}
