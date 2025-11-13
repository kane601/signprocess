#ifndef SIGN_H
#define SIGN_H

#include <time.h>
#ifdef WIN32
#include "getopt.h"
#else
#include <getopt.h>
#endif
#include <string>
#include <unordered_set>
#include "md5.h"


#define APP_SECRET "TATASOFT_APP_SECRET"

#ifdef WIN32
#include <wtypes.h>

inline std::string AnsiToUtf8(const char *src_str)
{
	int len = MultiByteToWideChar(CP_ACP, 0, src_str, -1, NULL, 0);
	wchar_t* wstr = new wchar_t[len + 1];
	memset(wstr, 0, len + 1);
	MultiByteToWideChar(CP_ACP, 0, src_str, -1, wstr, len);
	len = WideCharToMultiByte(CP_UTF8, 0, wstr, -1, NULL, 0, NULL, NULL);
	char* str = new char[len + 1];
	memset(str, 0, len + 1);
	WideCharToMultiByte(CP_UTF8, 0, wstr, -1, str, len, NULL, NULL);
	std::string strTemp = str;
	if (wstr) delete[] wstr;
	if (str) delete[] str;
	return strTemp;
}
inline std::string Utf8ToAnsi(const char *src_str)
{
	int len = MultiByteToWideChar(CP_UTF8, 0, src_str, -1, NULL, 0);
	wchar_t* wszGBK = new wchar_t[len + 1];
	memset(wszGBK, 0, len * 2 + 2);
	MultiByteToWideChar(CP_UTF8, 0, src_str, -1, wszGBK, len);
	len = WideCharToMultiByte(CP_ACP, 0, wszGBK, -1, NULL, 0, NULL, NULL);
	char* szGBK = new char[len + 1];
	memset(szGBK, 0, len + 1);
	WideCharToMultiByte(CP_ACP, 0, wszGBK, -1, szGBK, len, NULL, NULL);
	std::string strTemp(szGBK);
	if (wszGBK) delete[] wszGBK;
	if (szGBK) delete[] szGBK;
	return strTemp;
}
#endif

inline std::string get_sign(const std::string& data)
{
#ifdef DEBUG
    printf("sign source data: %s\n", data.c_str());
#endif
    MD5 md5(data);
    auto md5Str = md5.toString();
    printf("md5: %s\n", md5Str.c_str());
	fflush(stdout);
    return md5Str;
}



static bool checkSign(const std::string& data, const std::string& sign)
{
    auto gs = get_sign(data);
    if(gs == sign)
    {
        return true;
    }
    printf("check sign fail, sign is wrong, get:%s,need:%s\n", sign.c_str(), gs.c_str());
	fflush(stdout);
    return false;
}

static bool checkSign(int &argc, char **argv)
{
    std::unordered_set<int> ignoreArgList;
    std::string timestamp;
    std::string sign;
    int opt;
	int val;
    int option_index = 0;
    static char option_string[] = "-:t:s:"; //':' or use opterr=0 to close error print
    static option long_options[] =
    {
        {"timestamp", required_argument, &val, 1},
        {"sign",      required_argument, &val, 2},
        {NULL,        0,                 NULL, 0},
    };
    while((opt = getopt_long_only(argc, argv, option_string, long_options, &option_index)) != -1)
    {
        switch(opt)
        {
			case 0:
				switch (val)
				{
					case 1:
						timestamp = optarg;
						ignoreArgList.insert(optind - 2);
						ignoreArgList.insert(optind - 1);
						break;
					case 2:
						sign = optarg;
						ignoreArgList.insert(optind - 2);
						ignoreArgList.insert(optind - 1);
						break;
				}
				break;
			case 't':
			case 's':
				break;
            case '?':
                break;
        }
    }
    optind = 0; //restore the optind for next getopt caller
    printf("timestamp:%s, sign:%s\n", timestamp.c_str(), sign.c_str());
	fflush(stdout);
    
    time_t curTime = time(NULL);
    time_t readTime = atoi(timestamp.c_str());
    if(abs(readTime - curTime) > 180)
    {
        printf("check sign fail, timestamp is invalid, get:%ld,cur:%ld\n", readTime, curTime);
		fflush(stdout);
        return false;
    }
    
    std::string data;
    //index 0 is executable path
    for(int i = 1; i < argc; i++)
    {
        if(ignoreArgList.count(i) == 0)
        {
            data.append(argv[i]);
        }
    }
    data.append(APP_SECRET);
#ifdef WIN32
	data = AnsiToUtf8(data.c_str());
#endif
    
    return checkSign(data, sign);
}


#define CHECK_SIGN_FAIL_RETURN(ARGC, ARGV, RET) \
if(!checkSign(ARGC, ARGV)) \
    return RET;


#endif // SIGN_H
