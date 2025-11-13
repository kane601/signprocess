#ifndef CALLCPP_H
#define CALLCPP_H

#include <stdio.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

bool CheckSign(int argc, char **argv);

char* GetSign(const char* data);

#ifdef __cplusplus
}
#endif

#endif // CALLCPP_H
