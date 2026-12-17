/*
    SPDX-FileCopyrightText: 2026 Joseph Crowell <joseph.w.crowell@gmail.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#pragma once

#include <QString>

#include <Sonic/Ipc/Server>

// Protocol between the polkit authentication agent and SonicDE programs that wait for a polkit
// check. Each message is one Sonic IPC frame with an empty payload.
namespace Sonic::PolkitAgentIpc {

// Raise on any incompatible change.
inline constexpr quint16 ProtocolVersion = 1;
inline constexpr qint64 MaxPayload = 0;

enum Message : quint32 {
    CancelAuthentication = 1, // client → server: stop the prompt opened for the sending process
    Cancelled, // server → client: the prompt was cancelled, so polkit refuses
    NothingToCancel, // server → client: no prompt is open for the sending process
};

// Empty when Sonic IPC finds no safe location.
inline QString socketPath()
{
    return Sonic::Ipc::Server::userSocketPath(QStringLiteral("polkit-agent.sock"));
}

}
