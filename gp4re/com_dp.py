"""DirectPlay 4 and DirectPlayLobby 3 models for the COM oracle.

The tables follow dplay.h / dplobby.h. Only what GP4's networking uses is modelled semantically:
CoCreateInstance for CLSID_DirectPlay / CLSID_DirectPlayLobby, IDirectPlay4A::EnumConnections,
InitializeConnection, Open, CreatePlayer, GetCaps and GetPlayerAddress, and
IDirectPlayLobby3A::EnumAddress and CreateCompoundAddress.
Every other method is present at its real vtable slot and ends the run as external when called.

GetPlayerAddress hands out a persistent seeded compound address per object and player. It is a
sequence of DPADDRESS chunks (DPAID_TotalSize, DPAID_ServiceProvider and zero to five ANSI
DPAID_Modem strings), so EnumAddress can parse it exactly rather than recognising one private
blob. EnumAddress dispatches the chunks through the shared callback machinery; a callback that
mutates the address bytes does not change the pre-parsed remainder, which is the one semantic
shortcut of this minimal model.

CreateCompoundAddress follows Wine's dlls/dplayx/dplobby.c (DPL_CreateCompoundAddress): the size
query, the DPAID_TotalSize chunk and the element chunks in order. Two points are the model's own:
an element's data is copied whole (Wine's lstrcpynA would cut the last character of a string whose
size leaves out the terminator), and a count of 0 returns DPERR_INVALIDPARAMS as in Wine, which
itself marks that result as unsure.

EnumConnections calls the callback for zero to four of the standard service providers (IPX, TCP/IP,
serial, modem) in seeded order, with a seeded connection of its own for each. Open answers
DPERR_CONNECTING now and then (callers repeat it), CreatePlayer writes a seeded player number, and
GetCaps fills a DPCAPS. Sessions and players are not tracked from one call to the next.
"""
from __future__ import annotations

import struct

from .com import M, S_OK, Unsupported
from .com_dx import IIDS, QI_FROM, IUNKNOWN, _guid, put_sized, put_u32

E_INVALIDARG = 0x80070057
DPERR_BUFFERTOOSMALL, DPERR_INVALIDPARAM = 0x8877001E, E_INVALIDARG
DPERR_NOCONNECTION, DPERR_UNINITIALIZED = 0x887700AA, 0x88770140
DPERR_CONNECTING, DPERR_NOSESSIONS, DPERR_CANTCREATEPLAYER = 0x8877015E, 0x887700C8, 0x8877003C
MAX_ADDRESS, MAX_ELEMENTS = 0x10000, 64

CLSID_DIRECTPLAY = _guid(0xD1EB6D20, 0x8923, 0x11D0, 0x9D, 0x97, 0x00, 0xA0, 0xC9, 0x0A, 0x43, 0xCB)
CLSID_DIRECTPLAYLOBBY = _guid(0x2FE8F810, 0xB2A5, 0x11D0, 0xA7, 0x87, 0x00, 0x00, 0xF8, 0x03, 0xAB, 0xFC)
IID_DIRECTPLAY4A = _guid(0x0AB1C531, 0x4745, 0x11D1, 0xA7, 0xA1, 0x00, 0x00, 0xF8, 0x03, 0xAB, 0xFC)
IID_DIRECTPLAYLOBBY3A = _guid(0x2DB72491, 0x652C, 0x11D1, 0xA7, 0xA8, 0x00, 0x00, 0xF8, 0x03, 0xAB, 0xFC)

DPAID_TOTALSIZE = _guid(0x1318F560, 0x912C, 0x11D0, 0x9D, 0xAA, 0x00, 0xA0, 0xC9, 0x0A, 0x43, 0xCB)
DPAID_SERVICE_PROVIDER = _guid(0x07D916C0, 0xE0AF, 0x11CF, 0x9C, 0x4E, 0x00, 0xA0, 0xC9, 0x05, 0x42, 0x5E)
DPAID_MODEM = _guid(0xF6DCC200, 0xA2FE, 0x11D0, 0x9C, 0x4F, 0x00, 0xA0, 0xC9, 0x05, 0x42, 0x5E)
DPSPGUID_MODEM = _guid(0x44EAA760, 0xCB68, 0x11CF, 0x9C, 0x4E, 0x00, 0xA0, 0xC9, 0x05, 0x42, 0x5E)
DPSPGUID_IPX = _guid(0x685BC400, 0x9D2C, 0x11CF, 0xA9, 0xCD, 0x00, 0xAA, 0x00, 0x68, 0x86, 0xE3)
DPSPGUID_TCPIP = _guid(0x36E95EE0, 0x8577, 0x11CF, 0x96, 0x0C, 0x00, 0x80, 0xC7, 0x53, 0x4E, 0x82)
DPSPGUID_SERIAL = _guid(0x0F1D6860, 0x88D9, 0x11CF, 0x9C, 0x4E, 0x00, 0xA0, 0xC9, 0x05, 0x42, 0x5E)

IIDS[IID_DIRECTPLAY4A] = "IDirectPlay4A"
IIDS[IID_DIRECTPLAYLOBBY3A] = "IDirectPlayLobby3A"
QI_FROM["IDirectPlay4A"] = ("IDirectPlay4A",)
QI_FROM["IDirectPlayLobby3A"] = ("IDirectPlayLobby3A",)

COCREATE = {
    CLSID_DIRECTPLAY: {IID_DIRECTPLAY4A: "IDirectPlay4A"},
    CLSID_DIRECTPLAYLOBBY: {IID_DIRECTPLAYLOBBY3A: "IDirectPlayLobby3A"},
}
COCREATE_NAMES = {
    CLSID_DIRECTPLAY: "CLSID_DirectPlay",
    CLSID_DIRECTPLAYLOBBY: "CLSID_DirectPlayLobby",
    IID_DIRECTPLAY4A: "IID_IDirectPlay4A",
    IID_DIRECTPLAYLOBBY3A: "IID_IDirectPlayLobby3A",
}


def _u(name, n):
    return M(name, n, unsupported=f"IDirectPlay method {name} is not modelled")


def _ul(name, n):
    return M(name, n, unsupported=f"IDirectPlayLobby method {name} is not modelled")


def _chunk(guid: bytes, data: bytes) -> bytes:
    return guid + struct.pack("<I", len(data)) + data


def player_blob(model, this: int, player: int) -> bytes:
    st = model.state(this)
    key = ("player_address", player)
    if key not in st:
        r = model.rng
        body = _chunk(DPAID_SERVICE_PROVIDER, DPSPGUID_MODEM)
        for k in range(r.choice((0, 1, 1, 2, 3, 4, 5))):
            text = f"modem{k}-{r.randrange(1000):03d}".encode() + b"\0"
            body += _chunk(DPAID_MODEM, text)
        total = 24 + len(body)
        st[key] = _chunk(DPAID_TOTALSIZE, struct.pack("<I", total)) + body
    return st[key]


def initialize_connection(model, this, a, ok):
    if not ok:
        return None
    if not a[0]:
        return DPERR_INVALIDPARAM
    model.state(this)["connection"] = a[0]
    return None


def get_player_address(model, this, a, ok):
    if not a[2]:
        return DPERR_INVALIDPARAM
    if not ok:
        return None
    if "connection" not in model.state(this):
        return DPERR_UNINITIALIZED
    blob = player_blob(model, this, a[0])
    have = struct.unpack("<I", model.read(a[2], 4))[0]
    model.put(a[2], struct.pack("<I", len(blob)))
    if not a[1] or have < len(blob):
        return DPERR_BUFFERTOOSMALL
    model.put(a[1], blob)
    return S_OK


def enum_connections(model, this, a, ok):
    """EnumConnections(lpguidApplication, lpEnumCallback, lpContext, dwFlags): the callback gets the
    provider's GUID, a connection, its size, a DPNAME, the flags and the context."""
    if not ok:
        return None
    if not a[1]:
        return DPERR_INVALIDPARAM
    r, alloc, items = model.rng, model.stubs._alloc_bytes, []
    for guid in r.sample((DPSPGUID_IPX, DPSPGUID_TCPIP, DPSPGUID_SERIAL, DPSPGUID_MODEM), r.randrange(5)):
        connection = _chunk(DPAID_TOTALSIZE, struct.pack("<I", 24 + 36)) + _chunk(DPAID_SERVICE_PROVIDER, guid)
        text = alloc(f"Service provider {r.randrange(8)}".encode() + b"\0")
        items.append((alloc(guid), alloc(connection), len(connection),
                      alloc(struct.pack("<4I", 16, 0, text, 0)), a[3], a[2]))
    ret, caller_esp = model._cur_call
    return model.stubs.start_callback_enum(ret, caller_esp, a[1], items, S_OK, "IDirectPlay4A::EnumConnections")


def play_caps(model, this, a, size):
    r = model.rng
    return struct.pack("<9I", r.choice((0, 2, 0x40, 0x42)), r.choice((0x200, 0x598, 0xFFFF)), 0, r.choice((16, 64, 0x10000)),
                       r.choice((288, 560, 100000)), r.choice((0, 50, 250)), r.choice((16, 64)), r.choice((0, 20)),
                       r.choice((500, 5000)))


def enum_address(model, this, a, ok):
    if not ok:
        return None
    cb, address, size, context = a
    if not cb or not address or not size or size > MAX_ADDRESS:
        return DPERR_INVALIDPARAM
    data = model.read(address, size)
    pos, items = 0, []
    while pos < size:
        if size - pos < 20:
            return DPERR_INVALIDPARAM
        n = struct.unpack_from("<I", data, pos + 16)[0]
        if n > size - pos - 20:
            return DPERR_INVALIDPARAM
        items.append((address + pos, n, address + pos + 20, context))
        pos += 20 + n
    ret, caller_esp = model._cur_call
    return model.stubs.start_callback_enum(ret, caller_esp, cb, items, S_OK,
                                           "IDirectPlayLobby3A::EnumAddress")


def compound_elements(a, read) -> list[tuple[bytes, bytes]]:
    """The DPCOMPOUNDADDRESSELEMENTs (GUID, data size, data pointer) as (GUID, data) pairs."""
    out, left = [], MAX_ADDRESS
    for k in range(min(a[1], MAX_ELEMENTS + 1)):
        e = read(a[0] + 0x18 * k, 0x18)
        n, p = struct.unpack_from("<2I", e, 16)
        left -= 20 + n
        if k == MAX_ELEMENTS or left < 0:
            raise Unsupported("compound address larger than the model's limit")
        out.append((e[:16], read(p, n) if n else b""))
    return out


def compound_input(a, read):
    """The elements' contents for the call log, without their pointers."""
    return "bytes", b"".join(_chunk(g, d) for g, d in compound_elements(a, read))


def create_compound_address(model, this, a, ok):
    if not ok:
        return None
    elements, count, address, size_ptr = a
    if not elements or not count or not size_ptr:
        return DPERR_INVALIDPARAM
    body = b"".join(_chunk(g, d) for g, d in compound_elements(a, model.read))
    total = 24 + len(body)
    if not address or struct.unpack("<I", model.read(size_ptr, 4))[0] < total:
        model.put(size_ptr, struct.pack("<I", total))
        return DPERR_BUFFERTOOSMALL
    model.put(address, _chunk(DPAID_TOTALSIZE, struct.pack("<I", total)) + body)
    return S_OK


DIRECTPLAY4A = IUNKNOWN + [
    _u("AddPlayerToGroup", 2), _u("Close", 0), _u("CreateGroup", 5),
    M("CreatePlayer", 6, eff=put_u32(0, lambda m, t, a: m.rng.choice((1, 2, 0x12345678))),
      fails=(DPERR_CANTCREATEPLAYER, DPERR_INVALIDPARAM)),
    _u("DeletePlayerFromGroup", 2), _u("DestroyGroup", 1), _u("DestroyPlayer", 1),
    _u("EnumGroupPlayers", 5), _u("EnumGroups", 4), _u("EnumPlayers", 4), _u("EnumSessions", 5),
    M("GetCaps", 2, eff=put_sized(0, play_caps, 0x28, 0x28)), _u("GetGroupData", 4), _u("GetGroupName", 3), _u("GetMessageCount", 2),
    M("GetPlayerAddress", 3, eff=get_player_address, fails=()),
    _u("GetPlayerCaps", 3), _u("GetPlayerData", 4), _u("GetPlayerName", 3), _u("GetSessionDesc", 2),
    _u("Initialize", 1), M("Open", 2, ins=((0, 0x50),), fails=(DPERR_CONNECTING, DPERR_CONNECTING, DPERR_NOSESSIONS), rate=2), _u("Receive", 5), _u("Send", 5), _u("SetGroupData", 4),
    _u("SetGroupName", 3), _u("SetPlayerData", 4), _u("SetPlayerName", 3), _u("SetSessionDesc", 2),
    _u("AddGroupToGroup", 2), _u("CreateGroupInGroup", 6), _u("DeleteGroupFromGroup", 2),
    M("EnumConnections", 4, ins=((0, 16),), eff=enum_connections, fails=(DPERR_INVALIDPARAM,)), _u("EnumGroupsInGroup", 5), _u("GetGroupConnectionSettings", 4),
    M("InitializeConnection", 2, eff=initialize_connection, fails=(DPERR_NOCONNECTION, DPERR_INVALIDPARAM)),
    _u("SecureOpen", 4), _u("SendChatMessage", 4), _u("SetGroupConnectionSettings", 3),
    _u("StartSession", 2), _u("GetGroupFlags", 2), _u("GetGroupParent", 2), _u("GetPlayerAccount", 4),
    _u("GetPlayerFlags", 2), _u("GetGroupOwner", 2), _u("SetGroupOwner", 2), _u("SendEx", 9),
    _u("GetMessageQueue", 5), _u("CancelMessage", 2), _u("CancelPriority", 3),
]

DIRECTPLAYLOBBY3A = IUNKNOWN + [
    _ul("Connect", 3), _ul("CreateAddress", 6),
    M("EnumAddress", 4, eff=enum_address, fails=()),
    _ul("EnumAddressTypes", 4), _ul("EnumLocalApplications", 3), _ul("GetConnectionSettings", 3),
    _ul("ReceiveLobbyMessage", 5), _ul("RunApplication", 4), _ul("SendLobbyMessage", 4),
    _ul("SetConnectionSettings", 3), _ul("SetLobbyMessageEvent", 3),
    M("CreateCompoundAddress", 4, ins=((0, compound_input),), eff=create_compound_address,
      fails=(DPERR_INVALIDPARAM,)),
    _ul("ConnectEx", 4), _ul("RegisterApplication", 2), _ul("UnregisterApplication", 2),
    _ul("WaitForConnectionSettings", 1),
]

EXTRA = {"IDirectPlay4A": DIRECTPLAY4A, "IDirectPlayLobby3A": DIRECTPLAYLOBBY3A}
SEEDED = {}
assert len(DIRECTPLAY4A) == 53 and len(DIRECTPLAYLOBBY3A) == 19
assert DIRECTPLAY4A[18].name == "GetPlayerAddress" and DIRECTPLAY4A[38].name == "InitializeConnection"
assert DIRECTPLAYLOBBY3A[5].name == "EnumAddress" and DIRECTPLAYLOBBY3A[14].name == "CreateCompoundAddress"
