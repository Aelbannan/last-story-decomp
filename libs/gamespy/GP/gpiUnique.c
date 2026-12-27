/*
gpiUnique.c
GameSpy Presence SDK
Dan "Mr. Pants" Schoenblum

Copyright 1999-2007 GameSpy Industries, Inc

devsupport@gamespy.com

***********************************************************************
Please see the GameSpy Presence SDK documentation for more information
**********************************************************************/

// INCLUDES
//////////
#include "gpi.h"
#include <string.h>

// FUNCTIONS
///////////
GPResult gpiProcessRegisterUniqueNick(GPConnection* connection,
                     GPIOperation* operation, const char* input) {
  GPICallback callback;

  // Check for an error.
  //////////////////////
  if (gpiCheckForError(connection, input, GPITrue))
    return GP_SERVER_ERROR;

  // This should be \rn\.
  ////////////////////////
  if (strncmp(input, "\\rn\\", 4) != 0)
    CallbackFatalError(connection, GP_NETWORK_ERROR, GP_PARSE,
                       "Unexpected data was received from the server.");

  // Call the callback.
  /////////////////////
  callback = operation->callback;
  if (callback.callback != NULL) {
    GPRegisterUniqueNickResponseArg* arg;
    arg = (GPRegisterUniqueNickResponseArg*)gsimalloc(
        sizeof(GPRegisterUniqueNickResponseArg));
    if (arg == NULL)
      Error(connection, GP_MEMORY_ERROR, "Out of memory.");

    arg->result = GP_NO_ERROR;

    CHECK_RESULT(gpiAddCallback(connection, callback, arg, operation, 0));
  }

  // Remove the operation.
  ////////////////////////
  gpiRemoveOperation(connection, operation);

  return GP_NO_ERROR;
}

GPResult gpiProcessRegisterCdKey(GPConnection* connection,
                     GPIOperation* operation, const char* input) {
  GPICallback callback;

  // Check for an error.
  //////////////////////
  if (gpiCheckForError(connection, input, GPITrue))
    return GP_SERVER_ERROR;

  // This should be \rc\.
  ////////////////////////
  if (strncmp(input, "\\rc\\", 4) != 0)
    CallbackFatalError(connection, GP_NETWORK_ERROR, GP_PARSE,
                       "Unexpected data was received from the server.");

  // Call the callback.
  /////////////////////
  callback = operation->callback;
  if (callback.callback != NULL) {
    GPRegisterCdKeyResponseArg* arg;
    arg = (GPRegisterCdKeyResponseArg*)gsimalloc(
        sizeof(GPRegisterCdKeyResponseArg));
    if (arg == NULL)
      Error(connection, GP_MEMORY_ERROR, "Out of memory.");

    arg->result = GP_NO_ERROR;

    CHECK_RESULT(gpiAddCallback(connection, callback, arg, operation, 0));
  }

  // Remove the operation.
  ////////////////////////
  gpiRemoveOperation(connection, operation);

  return GP_NO_ERROR;
}
