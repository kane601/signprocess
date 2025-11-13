#include "CallCpp.h"
#include "Sign.h"


bool CheckSign(int argc, char **argv)
{
    return checkSign(argc, argv);
}

char* GetSign(const char* data)
{
    auto sign = get_sign(std::string(data) + APP_SECRET);
    auto signCS = (char*)malloc(sign.length() + 1);
    memcpy(signCS, sign.c_str(), sign.length());
    signCS[sign.length()] = '\0';
    return signCS;
}
