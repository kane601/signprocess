package tatasoft_sign

/*
#cgo CXXFLAGS: -std=c++11
#include <stdlib.h>
#include "CallCpp.h"
*/
import "C"
import (
	"fmt"
	"runtime"
	"strings"
	"time"
	"unsafe"

	"golang.org/x/text/unicode/norm"
)

func CheckSign(argc int, args []string) bool {
	var argv []*C.char
	for _, arg := range args {
		//make sure UTF-8 use NFC model on darwin, while args from QT, or the sign will fail
		if runtime.GOOS == "darwin" {
			arg = norm.NFC.String(arg)
		}
		argCS := C.CString(arg)
		argv = append(argv, argCS)
	}
	defer func() {
		for _, argCS := range argv {
			C.free(unsafe.Pointer(argCS))
		}
	}()

	var argvPtr **C.char
	if len(argv) > 0 {
		argvPtr = (**C.char)(unsafe.Pointer(&argv[0]))
	}
	return bool(C.CheckSign(C.int(argc), argvPtr))
}

func GetSign(args []string) string {
	if runtime.GOOS == "darwin" {
		for i, v := range args {
			args[i] = norm.NFC.String(v)
		}
	}
	signData := strings.Join(args, "")
	signDataCS := C.CString(signData)
	defer C.free(unsafe.Pointer(signDataCS))
	signCS := C.GetSign(signDataCS)
	defer C.free(unsafe.Pointer(signCS))
	return C.GoString(signCS)
}

func AddSignToArgs(args []string) []string {
	var newArgs []string = []string{"-timestamp", fmt.Sprint(time.Now().Unix()), "-sign", GetSign(args)}
	return append(newArgs, args...)
}
