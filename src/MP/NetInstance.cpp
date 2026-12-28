// The instances of the network classes. The name of the file is descriptive, those of the variables are unknown.
#include "MP/ManagerMP.h"
#include "MP/PacketPackMP.h"
#include "std/ios_base/Init.h"

atn::net::Manager* gNetManager;
atn::net::PacketPack* gPacketPack;
int gLanPlayerNum;  // number of players of a LAN match
