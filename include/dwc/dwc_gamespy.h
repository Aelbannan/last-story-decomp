// Functions of the GameSpy SDK that still have their address as their name.
#ifndef DWC_GAMESPY_H
#define DWC_GAMESPY_H

#include "gp.h"
#include "gt2.h"
#include "natneg.h"
#include "qr2.h"
#include "sb_serverbrowsing.h"

#ifdef __cplusplus
extern "C" {
#endif

// Names that the application passes to the SDK
extern char gcd_gamename[256];
extern char gcd_secret_key[256];

// Check whether the servers for a game are available
enum DWCGameSpyAvailable {
    DWC_GAMESPY_AVAILABLE_WAITING = 0,
    DWC_GAMESPY_AVAILABLE = 1,
    DWC_GAMESPY_UNAVAILABLE = 2,
    DWC_GAMESPY_TEMPORARILY_UNAVAILABLE = 3
};

void fn_806D76E0(const char* gameName); // start
int fn_806D7860(void);                  // think

GPResult gpInitialize(GPConnection* connection, int productId, int namespaceId, int partnerId); // initialise

int gt2GetSocketSOCKET(GT2Socket socket);           // the system's socket
void* gt2GetConnectionData(GT2Connection connection); // user data of the connection
void gt2SetConnectionData(GT2Connection connection, void* data);

// Server browsing: create, free, clear, access and sort
ServerBrowser fn_806FF920(const char* queryGame, const char* queryFromGame, const char* queryFromKey,
                          int queryFromVersion, int maxConcurrentUpdates, int queryVersion, SBBool lanBrowse,
                          ServerBrowserCallback callback, void* param);
void fn_806FFA10(ServerBrowser browser);
void fn_806FFE10(ServerBrowser browser);
SBServer fn_806FFEA0(ServerBrowser browser, int index);
int fn_806FFEB0(ServerBrowser browser);
void fn_806FFD80(ServerBrowser browser, SBServer server); // removes the server
SBError fn_806FFDD0(ServerBrowser browser);               // think
SBError fn_806FFBE0(ServerBrowser browser, SBBool async, unsigned short startPort, unsigned short endPort); // LAN
SBState fn_806FFE50(ServerBrowser browser);
void NNThink(void); // think of the NAT negotiation
void fn_806FFEC0(ServerBrowser browser, SBBool ascending, const char* key, SBCompareMode mode);
unsigned int fn_806FFF50(ServerBrowser browser); // public address of this console
SBError fn_806FFD10(ServerBrowser browser, const char* ip, unsigned short port, int cookie);
SBError fn_806FFCA0(ServerBrowser browser, const char* ip, unsigned short port, const char* data, int size);

// NAT negotiation: begin, handle data, cancel and free
NegotiateError NNBeginNegotiationWithSocket(SOCKET socket, int cookie, int clientIndex, NegotiateProgressFunc progress,
                           NegotiateCompletedFunc completed, void* param);
void NNProcessData(char* data, int size, struct sockaddr_in* address);
void fn_806FC900(int cookie);
void NNFreeNegotiateList(void);

// Query and reporting: start, and handle data
qr2_error_t qr2_init_socketA(qr2_t* qr2, SOCKET socket, int port, const char* gameName, const char* secretKey,
                        int isPublic, int useNatNegotiation, qr2_serverkeycallback_t serverKeyCallback,
                        qr2_playerteamkeycallback_t playerKeyCallback, qr2_playerteamkeycallback_t teamKeyCallback,
                        qr2_keylistcallback_t keyListCallback, qr2_countcallback_t countCallback,
                        qr2_adderrorcallback_t errorCallback, void* param);
void qr2_parse_queryA(qr2_t qr2, char* data, int size, struct sockaddr* address);

void CloseStatsConnection(void);

#ifdef __cplusplus
}
#endif

#endif
