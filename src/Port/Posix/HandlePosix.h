// Kernel-object HANDLEs of the POSIX Win32 layer.
#ifndef PORT_POSIX_HANDLEPOSIX_H
#define PORT_POSIX_HANDLEPOSIX_H

#include <atomic>
#include <time.h>

namespace port
{
    enum HandleType { kThread = 1, kEvent, kSemaphore, kMutex, kFile, kFind };

    struct Handle
    {
        int iType;
        std::atomic<int> iRefs;
        Handle() : iType(0), iRefs(1) {}
        virtual ~Handle() {}
        virtual void Close() { Release(); }
        void Release();
    };

    void SetErrorFromErrno(int aiErrno);
    BOOL GetDescriptorFileInformation(int fd, const char* path, BY_HANDLE_FILE_INFORMATION* info);
    void UnixToFileTime(time_t aiSec, long aiNsec, FILETIME* apOut);
    void FileTimeToUnix(const FILETIME* apIn, time_t& aiSec, long& aiNsec);
}

#endif
