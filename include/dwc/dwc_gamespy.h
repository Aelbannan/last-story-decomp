// Functions of the GameSpy SDK that still have their address as their name.
#ifndef DWC_GAMESPY_H
#define DWC_GAMESPY_H

#include "gp.h"
#include "gsAvailable.h"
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

GPResult gpInitialize(GPConnection* connection, int productId, int namespaceId, int partnerId); // initialise

int gt2GetSocketSOCKET(GT2Socket socket);           // the system's socket
void* gt2GetConnectionData(GT2Connection connection); // user data of the connection
void gt2SetConnectionData(GT2Connection connection, void* data);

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
