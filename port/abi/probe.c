/*
 * FreeBSD/amd64 libc ABI used by Blood. On the target:
 *
 *     cc -o probe probe.c -lutil
 *     ./probe > freebsd.tsv
 *
 * Join to uses.tsv by the first two columns. uses.tsv records separate Blood
 * sites when a value is duplicated. Empty baselines mean no value was established;
 * field baselines are offset:size (or offset alone when only that is known).
 * Some size baselines are the capacity Blood passes, not the native sizeof.
 * Linux baselines use x86-64 when the code distinguishes architectures.
 * A Linux/Darwin-only layout or member with no native counterpart has no
 * size/field row in the probe. A missing constant is explicitly UNDEFINED.
 * An OS check can also be a target annotation or an OS-specific implementation.
 * New FreeBSD equivalents point at the corresponding Blood call site.
 * dlsym reports visibility in this process, not call-signature compatibility
 * or availability in a framework or library that was not loaded by this build.
 */

#include <sys/types.h>
#include <sys/cpuset.h>
#include <sys/event.h>
#include <sys/eventfd.h>
#include <sys/inotify.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/mount.h>
#include <sys/procctl.h>
#include <sys/resource.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/sysctl.h>
#include <sys/time.h>
#include <sys/uio.h>
#include <sys/umtx.h>
#include <sys/un.h>
#include <sys/utsname.h>
#include <sys/wait.h>

#include <dirent.h>
#include <dlfcn.h>
#include <elf.h>
#include <errno.h>
#include <fcntl.h>
#include <ifaddrs.h>
#include <limits.h>
#include <link.h>
#include <net/if.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <netinet/tcp_fsm.h>
#include <poll.h>
#include <pthread.h>
#include <setjmp.h>
#include <signal.h>
#include <spawn.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>

#define CONST(name, value) printf("const\t%s\t%lld\n", name, (long long)(value))
#define UCONST(name, value) printf("const\t%s\t%llu\n", name, (unsigned long long)(value))
#define UNDEFINED(name) printf("const\t%s\tUNDEFINED\n", name)
#define SIZE(type) printf("size\t%s\t%zu\n", #type, sizeof(type))
#define FIELD(type, member) \
    printf("field\t%s.%s\t%zu\t%zu\n", #type, #member, \
        offsetof(type, member), sizeof(((type *)0)->member))

static void
constants(void)
{
#ifdef AF_INET
    CONST("AF_INET", AF_INET);
#else
    UNDEFINED("AF_INET");
#endif
#ifdef AF_INET6
    CONST("AF_INET6", AF_INET6);
#else
    UNDEFINED("AF_INET6");
#endif
#ifdef AF_UNIX
    CONST("AF_UNIX", AF_UNIX);
#else
    UNDEFINED("AF_UNIX");
#endif
#ifdef AF_UNSPEC
    CONST("AF_UNSPEC", AF_UNSPEC);
#else
    UNDEFINED("AF_UNSPEC");
#endif
#ifdef AT_EACCESS
    CONST("AT_EACCESS", AT_EACCESS);
#else
    UNDEFINED("AT_EACCESS");
#endif
#ifdef AT_EMPTY_PATH
    CONST("AT_EMPTY_PATH", AT_EMPTY_PATH);
#else
    UNDEFINED("AT_EMPTY_PATH");
#endif
#ifdef AT_FDCWD
    CONST("AT_FDCWD", AT_FDCWD);
#else
    UNDEFINED("AT_FDCWD");
#endif
#ifdef AT_REALDEV
    CONST("AT_REALDEV", AT_REALDEV);
#else
    UNDEFINED("AT_REALDEV");
#endif
#ifdef AT_REMOVEDIR
    CONST("AT_REMOVEDIR", AT_REMOVEDIR);
#else
    UNDEFINED("AT_REMOVEDIR");
#endif
#ifdef AT_SECURE
    CONST("AT_SECURE", AT_SECURE);
#else
    UNDEFINED("AT_SECURE");
#endif
#ifdef AT_STATX_DONT_SYNC
    CONST("AT_STATX_DONT_SYNC", AT_STATX_DONT_SYNC);
#else
    UNDEFINED("AT_STATX_DONT_SYNC");
#endif
#ifdef AT_SYMLINK_NOFOLLOW
    CONST("AT_SYMLINK_NOFOLLOW", AT_SYMLINK_NOFOLLOW);
#else
    UNDEFINED("AT_SYMLINK_NOFOLLOW");
#endif
#ifdef BINFMTFS_MAGIC
    CONST("BINFMTFS_MAGIC", BINFMTFS_MAGIC);
#else
    UNDEFINED("BINFMTFS_MAGIC");
#endif
#ifdef BPF_FS_MAGIC
    CONST("BPF_FS_MAGIC", BPF_FS_MAGIC);
#else
    UNDEFINED("BPF_FS_MAGIC");
#endif
#ifdef BRKINT
    CONST("BRKINT", BRKINT);
#else
    UNDEFINED("BRKINT");
#endif
#ifdef CGROUP2_SUPER_MAGIC
    CONST("CGROUP2_SUPER_MAGIC", CGROUP2_SUPER_MAGIC);
#else
    UNDEFINED("CGROUP2_SUPER_MAGIC");
#endif
#ifdef CGROUP_SUPER_MAGIC
    CONST("CGROUP_SUPER_MAGIC", CGROUP_SUPER_MAGIC);
#else
    UNDEFINED("CGROUP_SUPER_MAGIC");
#endif
#ifdef CLD_DUMPED
    CONST("CLD_DUMPED", CLD_DUMPED);
#else
    UNDEFINED("CLD_DUMPED");
#endif
#ifdef CLD_EXITED
    CONST("CLD_EXITED", CLD_EXITED);
#else
    UNDEFINED("CLD_EXITED");
#endif
#ifdef CLD_KILLED
    CONST("CLD_KILLED", CLD_KILLED);
#else
    UNDEFINED("CLD_KILLED");
#endif
#ifdef CLOCK_MONOTONIC
    CONST("CLOCK_MONOTONIC", CLOCK_MONOTONIC);
#else
    UNDEFINED("CLOCK_MONOTONIC");
#endif
#ifdef CLOCK_PROCESS_CPUTIME_ID
    CONST("CLOCK_PROCESS_CPUTIME_ID", CLOCK_PROCESS_CPUTIME_ID);
#else
    UNDEFINED("CLOCK_PROCESS_CPUTIME_ID");
#endif
#ifdef CLOCK_REALTIME
    CONST("CLOCK_REALTIME", CLOCK_REALTIME);
#else
    UNDEFINED("CLOCK_REALTIME");
#endif
#ifdef CLOCK_UPTIME_RAW
    CONST("CLOCK_UPTIME_RAW", CLOCK_UPTIME_RAW);
#else
    UNDEFINED("CLOCK_UPTIME_RAW");
#endif
#ifdef CMSG_LEN
    CONST("CMSG_LEN(1)", CMSG_LEN(1));
#else
    UNDEFINED("CMSG_LEN(1)");
#endif
#ifdef CMSG_LEN
    CONST("CMSG_LEN(3 * sizeof(int))", CMSG_LEN(3 * sizeof(int)));
#else
    UNDEFINED("CMSG_LEN(3 * sizeof(int))");
#endif
#ifdef CMSG_SPACE
    CONST("CMSG_SPACE(1)", CMSG_SPACE(1));
#else
    UNDEFINED("CMSG_SPACE(1)");
#endif
#ifdef CMSG_SPACE
    CONST("CMSG_SPACE(3 * sizeof(int))", CMSG_SPACE(3 * sizeof(int)));
#else
    UNDEFINED("CMSG_SPACE(3 * sizeof(int))");
#endif
#ifdef CONFIGFS_MAGIC
    CONST("CONFIGFS_MAGIC", CONFIGFS_MAGIC);
#else
    UNDEFINED("CONFIGFS_MAGIC");
#endif
#ifdef CS8
    CONST("CS8", CS8);
#else
    UNDEFINED("CS8");
#endif
#ifdef CSIZE
    CONST("CSIZE", CSIZE);
#else
    UNDEFINED("CSIZE");
#endif
#ifdef CTL_KERN
    CONST("CTL_KERN", CTL_KERN);
#else
    UNDEFINED("CTL_KERN");
#endif
#ifdef DEBUGFS_MAGIC
    CONST("DEBUGFS_MAGIC", DEBUGFS_MAGIC);
#else
    UNDEFINED("DEBUGFS_MAGIC");
#endif
#ifdef DEVFS_SUPER_MAGIC
    CONST("DEVFS_SUPER_MAGIC", DEVFS_SUPER_MAGIC);
#else
    UNDEFINED("DEVFS_SUPER_MAGIC");
#endif
#ifdef DEVPTS_SUPER_MAGIC
    CONST("DEVPTS_SUPER_MAGIC", DEVPTS_SUPER_MAGIC);
#else
    UNDEFINED("DEVPTS_SUPER_MAGIC");
#endif
#ifdef DF_1_NOW
    CONST("DF_1_NOW", DF_1_NOW);
#else
    UNDEFINED("DF_1_NOW");
#endif
#ifdef DF_1_PIE
    CONST("DF_1_PIE", DF_1_PIE);
#else
    UNDEFINED("DF_1_PIE");
#endif
#ifdef DF_BIND_NOW
    CONST("DF_BIND_NOW", DF_BIND_NOW);
#else
    UNDEFINED("DF_BIND_NOW");
#endif
#ifdef DT_DIR
    CONST("DT_DIR", DT_DIR);
#else
    UNDEFINED("DT_DIR");
#endif
#ifdef DT_FLAGS
    CONST("DT_FLAGS", DT_FLAGS);
#else
    UNDEFINED("DT_FLAGS");
#endif
#ifdef DT_FLAGS_1
    CONST("DT_FLAGS_1", DT_FLAGS_1);
#else
    UNDEFINED("DT_FLAGS_1");
#endif
#ifdef DT_HASH
    CONST("DT_HASH", DT_HASH);
#else
    UNDEFINED("DT_HASH");
#endif
#ifdef DT_LNK
    CONST("DT_LNK", DT_LNK);
#else
    UNDEFINED("DT_LNK");
#endif
#ifdef DT_NULL
    CONST("DT_NULL", DT_NULL);
#else
    UNDEFINED("DT_NULL");
#endif
#ifdef DT_REG
    CONST("DT_REG", DT_REG);
#else
    UNDEFINED("DT_REG");
#endif
#ifdef DT_RELA
    CONST("DT_RELA", DT_RELA);
#else
    UNDEFINED("DT_RELA");
#endif
#ifdef DT_RELACOUNT
    CONST("DT_RELACOUNT", DT_RELACOUNT);
#else
    UNDEFINED("DT_RELACOUNT");
#endif
#ifdef DT_RELAENT
    CONST("DT_RELAENT", DT_RELAENT);
#else
    UNDEFINED("DT_RELAENT");
#endif
#ifdef DT_RELASZ
    CONST("DT_RELASZ", DT_RELASZ);
#else
    UNDEFINED("DT_RELASZ");
#endif
#ifdef DT_RUNPATH
    CONST("DT_RUNPATH", DT_RUNPATH);
#else
    UNDEFINED("DT_RUNPATH");
#endif
#ifdef DT_STRSZ
    CONST("DT_STRSZ", DT_STRSZ);
#else
    UNDEFINED("DT_STRSZ");
#endif
#ifdef DT_SYMENT
    CONST("DT_SYMENT", DT_SYMENT);
#else
    UNDEFINED("DT_SYMENT");
#endif
#ifdef DT_SYMTAB
    CONST("DT_SYMTAB", DT_SYMTAB);
#else
    UNDEFINED("DT_SYMTAB");
#endif
#ifdef DT_UNKNOWN
    CONST("DT_UNKNOWN", DT_UNKNOWN);
#else
    UNDEFINED("DT_UNKNOWN");
#endif
#ifdef EACCES
    CONST("EACCES", EACCES);
#else
    UNDEFINED("EACCES");
#endif
#ifdef EADDRINUSE
    CONST("EADDRINUSE", EADDRINUSE);
#else
    UNDEFINED("EADDRINUSE");
#endif
#ifdef EADDRNOTAVAIL
    CONST("EADDRNOTAVAIL", EADDRNOTAVAIL);
#else
    UNDEFINED("EADDRNOTAVAIL");
#endif
#ifdef EAFNOSUPPORT
    CONST("EAFNOSUPPORT", EAFNOSUPPORT);
#else
    UNDEFINED("EAFNOSUPPORT");
#endif
#ifdef EAGAIN
    CONST("EAGAIN", EAGAIN);
#else
    UNDEFINED("EAGAIN");
#endif
#ifdef EAI_AGAIN
    CONST("EAI_AGAIN", EAI_AGAIN);
#else
    UNDEFINED("EAI_AGAIN");
#endif
#ifdef EAI_BADFLAGS
    CONST("EAI_BADFLAGS", EAI_BADFLAGS);
#else
    UNDEFINED("EAI_BADFLAGS");
#endif
#ifdef EAI_FAIL
    CONST("EAI_FAIL", EAI_FAIL);
#else
    UNDEFINED("EAI_FAIL");
#endif
#ifdef EAI_FAMILY
    CONST("EAI_FAMILY", EAI_FAMILY);
#else
    UNDEFINED("EAI_FAMILY");
#endif
#ifdef EAI_MEMORY
    CONST("EAI_MEMORY", EAI_MEMORY);
#else
    UNDEFINED("EAI_MEMORY");
#endif
#ifdef EAI_NODATA
    CONST("EAI_NODATA", EAI_NODATA);
#else
    UNDEFINED("EAI_NODATA");
#endif
#ifdef EAI_NONAME
    CONST("EAI_NONAME", EAI_NONAME);
#else
    UNDEFINED("EAI_NONAME");
#endif
#ifdef EAI_OVERFLOW
    CONST("EAI_OVERFLOW", EAI_OVERFLOW);
#else
    UNDEFINED("EAI_OVERFLOW");
#endif
#ifdef EAI_SERVICE
    CONST("EAI_SERVICE", EAI_SERVICE);
#else
    UNDEFINED("EAI_SERVICE");
#endif
#ifdef EAI_SOCKTYPE
    CONST("EAI_SOCKTYPE", EAI_SOCKTYPE);
#else
    UNDEFINED("EAI_SOCKTYPE");
#endif
#ifdef EAI_SYSTEM
    CONST("EAI_SYSTEM", EAI_SYSTEM);
#else
    UNDEFINED("EAI_SYSTEM");
#endif
#ifdef EALREADY
    CONST("EALREADY", EALREADY);
#else
    UNDEFINED("EALREADY");
#endif
#ifdef EBADF
    CONST("EBADF", EBADF);
#else
    UNDEFINED("EBADF");
#endif
#ifdef EBUSY
    CONST("EBUSY", EBUSY);
#else
    UNDEFINED("EBUSY");
#endif
#ifdef ECANCELED
    CONST("ECANCELED", ECANCELED);
#else
    UNDEFINED("ECANCELED");
#endif
#ifdef ECHILD
    CONST("ECHILD", ECHILD);
#else
    UNDEFINED("ECHILD");
#endif
#ifdef ECHO
    CONST("ECHO", ECHO);
#else
    UNDEFINED("ECHO");
#endif
#ifdef ECHONL
    CONST("ECHONL", ECHONL);
#else
    UNDEFINED("ECHONL");
#endif
#ifdef ECONNABORTED
    CONST("ECONNABORTED", ECONNABORTED);
#else
    UNDEFINED("ECONNABORTED");
#endif
#ifdef ECONNREFUSED
    CONST("ECONNREFUSED", ECONNREFUSED);
#else
    UNDEFINED("ECONNREFUSED");
#endif
#ifdef ECONNRESET
    CONST("ECONNRESET", ECONNRESET);
#else
    UNDEFINED("ECONNRESET");
#endif
#ifdef EEXIST
    CONST("EEXIST", EEXIST);
#else
    UNDEFINED("EEXIST");
#endif
#ifdef EFBIG
    CONST("EFBIG", EFBIG);
#else
    UNDEFINED("EFBIG");
#endif
#ifdef EFD_CLOEXEC
    CONST("EFD_CLOEXEC", EFD_CLOEXEC);
#else
    UNDEFINED("EFD_CLOEXEC");
#endif
#ifdef EFD_NONBLOCK
    CONST("EFD_NONBLOCK", EFD_NONBLOCK);
#else
    UNDEFINED("EFD_NONBLOCK");
#endif
#ifdef EFIVARFS_MAGIC
    CONST("EFIVARFS_MAGIC", EFIVARFS_MAGIC);
#else
    UNDEFINED("EFIVARFS_MAGIC");
#endif
#ifdef EHOSTUNREACH
    CONST("EHOSTUNREACH", EHOSTUNREACH);
#else
    UNDEFINED("EHOSTUNREACH");
#endif
#ifdef EINPROGRESS
    CONST("EINPROGRESS", EINPROGRESS);
#else
    UNDEFINED("EINPROGRESS");
#endif
#ifdef EINTR
    CONST("EINTR", EINTR);
#else
    UNDEFINED("EINTR");
#endif
#ifdef EINVAL
    CONST("EINVAL", EINVAL);
#else
    UNDEFINED("EINVAL");
#endif
#ifdef EIO
    CONST("EIO", EIO);
#else
    UNDEFINED("EIO");
#endif
#ifdef EISCONN
    CONST("EISCONN", EISCONN);
#else
    UNDEFINED("EISCONN");
#endif
#ifdef EISDIR
    CONST("EISDIR", EISDIR);
#else
    UNDEFINED("EISDIR");
#endif
#ifdef EKEYEXPIRED
    CONST("EKEYEXPIRED", EKEYEXPIRED);
#else
    UNDEFINED("EKEYEXPIRED");
#endif
#ifdef ELOOP
    CONST("ELOOP", ELOOP);
#else
    UNDEFINED("ELOOP");
#endif
#ifdef EMFILE
    CONST("EMFILE", EMFILE);
#else
    UNDEFINED("EMFILE");
#endif
#ifdef EMSGSIZE
    CONST("EMSGSIZE", EMSGSIZE);
#else
    UNDEFINED("EMSGSIZE");
#endif
#ifdef ENAMETOOLONG
    CONST("ENAMETOOLONG", ENAMETOOLONG);
#else
    UNDEFINED("ENAMETOOLONG");
#endif
#ifdef ENETUNREACH
    CONST("ENETUNREACH", ENETUNREACH);
#else
    UNDEFINED("ENETUNREACH");
#endif
#ifdef ENFILE
    CONST("ENFILE", ENFILE);
#else
    UNDEFINED("ENFILE");
#endif
#ifdef ENOBUFS
    CONST("ENOBUFS", ENOBUFS);
#else
    UNDEFINED("ENOBUFS");
#endif
#ifdef ENODEV
    CONST("ENODEV", ENODEV);
#else
    UNDEFINED("ENODEV");
#endif
#ifdef ENOENT
    CONST("ENOENT", ENOENT);
#else
    UNDEFINED("ENOENT");
#endif
#ifdef ENOMEM
    CONST("ENOMEM", ENOMEM);
#else
    UNDEFINED("ENOMEM");
#endif
#ifdef ENOPROTOOPT
    CONST("ENOPROTOOPT", ENOPROTOOPT);
#else
    UNDEFINED("ENOPROTOOPT");
#endif
#ifdef ENOSPC
    CONST("ENOSPC", ENOSPC);
#else
    UNDEFINED("ENOSPC");
#endif
#ifdef ENOSYS
    CONST("ENOSYS", ENOSYS);
#else
    UNDEFINED("ENOSYS");
#endif
#ifdef ENOTCONN
    CONST("ENOTCONN", ENOTCONN);
#else
    UNDEFINED("ENOTCONN");
#endif
#ifdef ENOTDIR
    CONST("ENOTDIR", ENOTDIR);
#else
    UNDEFINED("ENOTDIR");
#endif
#ifdef ENOTEMPTY
    CONST("ENOTEMPTY", ENOTEMPTY);
#else
    UNDEFINED("ENOTEMPTY");
#endif
#ifdef ENOTSOCK
    CONST("ENOTSOCK", ENOTSOCK);
#else
    UNDEFINED("ENOTSOCK");
#endif
#ifdef ENOTSUP
    CONST("ENOTSUP", ENOTSUP);
#else
    UNDEFINED("ENOTSUP");
#endif
#ifdef ENOTTY
    CONST("ENOTTY", ENOTTY);
#else
    UNDEFINED("ENOTTY");
#endif
#ifdef EOPNOTSUPP
    CONST("EOPNOTSUPP", EOPNOTSUPP);
#else
    UNDEFINED("EOPNOTSUPP");
#endif
#ifdef EPERM
    CONST("EPERM", EPERM);
#else
    UNDEFINED("EPERM");
#endif
#ifdef EPIPE
    CONST("EPIPE", EPIPE);
#else
    UNDEFINED("EPIPE");
#endif
#ifdef EPOLLERR
    CONST("EPOLLERR", EPOLLERR);
#else
    UNDEFINED("EPOLLERR");
#endif
#ifdef EPOLLET
    CONST("EPOLLET", EPOLLET);
#else
    UNDEFINED("EPOLLET");
#endif
#ifdef EPOLLHUP
    CONST("EPOLLHUP", EPOLLHUP);
#else
    UNDEFINED("EPOLLHUP");
#endif
#ifdef EPOLLIN
    CONST("EPOLLIN", EPOLLIN);
#else
    UNDEFINED("EPOLLIN");
#endif
#ifdef EPOLLONESHOT
    CONST("EPOLLONESHOT", EPOLLONESHOT);
#else
    UNDEFINED("EPOLLONESHOT");
#endif
#ifdef EPOLLOUT
    CONST("EPOLLOUT", EPOLLOUT);
#else
    UNDEFINED("EPOLLOUT");
#endif
#ifdef EPOLLRDHUP
    CONST("EPOLLRDHUP", EPOLLRDHUP);
#else
    UNDEFINED("EPOLLRDHUP");
#endif
#ifdef EPOLL_CLOEXEC
    CONST("EPOLL_CLOEXEC", EPOLL_CLOEXEC);
#else
    UNDEFINED("EPOLL_CLOEXEC");
#endif
#ifdef EPOLL_CTL_ADD
    CONST("EPOLL_CTL_ADD", EPOLL_CTL_ADD);
#else
    UNDEFINED("EPOLL_CTL_ADD");
#endif
#ifdef EPOLL_CTL_DEL
    CONST("EPOLL_CTL_DEL", EPOLL_CTL_DEL);
#else
    UNDEFINED("EPOLL_CTL_DEL");
#endif
#ifdef EPOLL_CTL_MOD
    CONST("EPOLL_CTL_MOD", EPOLL_CTL_MOD);
#else
    UNDEFINED("EPOLL_CTL_MOD");
#endif
#ifdef EPROTO
    CONST("EPROTO", EPROTO);
#else
    UNDEFINED("EPROTO");
#endif
#ifdef EPROTONOSUPPORT
    CONST("EPROTONOSUPPORT", EPROTONOSUPPORT);
#else
    UNDEFINED("EPROTONOSUPPORT");
#endif
#ifdef EPROTOTYPE
    CONST("EPROTOTYPE", EPROTOTYPE);
#else
    UNDEFINED("EPROTOTYPE");
#endif
#ifdef ERANGE
    CONST("ERANGE", ERANGE);
#else
    UNDEFINED("ERANGE");
#endif
#ifdef EROFS
    CONST("EROFS", EROFS);
#else
    UNDEFINED("EROFS");
#endif
#ifdef ESPIPE
    CONST("ESPIPE", ESPIPE);
#else
    UNDEFINED("ESPIPE");
#endif
#ifdef ESRCH
    CONST("ESRCH", ESRCH);
#else
    UNDEFINED("ESRCH");
#endif
#ifdef ETIME
    CONST("ETIME", ETIME);
#else
    UNDEFINED("ETIME");
#endif
#ifdef ETIMEDOUT
    CONST("ETIMEDOUT", ETIMEDOUT);
#else
    UNDEFINED("ETIMEDOUT");
#endif
#ifdef EVFILT_READ
    CONST("EVFILT_READ", EVFILT_READ);
#else
    UNDEFINED("EVFILT_READ");
#endif
#ifdef EVFILT_SIGNAL
    CONST("EVFILT_SIGNAL", EVFILT_SIGNAL);
#else
    UNDEFINED("EVFILT_SIGNAL");
#endif
#ifdef EVFILT_TIMER
    CONST("EVFILT_TIMER", EVFILT_TIMER);
#else
    UNDEFINED("EVFILT_TIMER");
#endif
#ifdef EVFILT_USER
    CONST("EVFILT_USER", EVFILT_USER);
#else
    UNDEFINED("EVFILT_USER");
#endif
#ifdef EVFILT_WRITE
    CONST("EVFILT_WRITE", EVFILT_WRITE);
#else
    UNDEFINED("EVFILT_WRITE");
#endif
#ifdef EV_ADD
    CONST("EV_ADD", EV_ADD);
#else
    UNDEFINED("EV_ADD");
#endif
#ifdef EV_CLEAR
    CONST("EV_CLEAR", EV_CLEAR);
#else
    UNDEFINED("EV_CLEAR");
#endif
#ifdef EV_DELETE
    CONST("EV_DELETE", EV_DELETE);
#else
    UNDEFINED("EV_DELETE");
#endif
#ifdef EV_DISABLE
    CONST("EV_DISABLE", EV_DISABLE);
#else
    UNDEFINED("EV_DISABLE");
#endif
#ifdef EV_ENABLE
    CONST("EV_ENABLE", EV_ENABLE);
#else
    UNDEFINED("EV_ENABLE");
#endif
#ifdef EV_EOF
    CONST("EV_EOF", EV_EOF);
#else
    UNDEFINED("EV_EOF");
#endif
#ifdef EV_ERROR
    CONST("EV_ERROR", EV_ERROR);
#else
    UNDEFINED("EV_ERROR");
#endif
#ifdef EV_ONESHOT
    CONST("EV_ONESHOT", EV_ONESHOT);
#else
    UNDEFINED("EV_ONESHOT");
#endif
#ifdef EXDEV
    CONST("EXDEV", EXDEV);
#else
    UNDEFINED("EXDEV");
#endif
#ifdef FD_CLOEXEC
    CONST("FD_CLOEXEC", FD_CLOEXEC);
#else
    UNDEFINED("FD_CLOEXEC");
#endif
#ifdef FIONBIO
    CONST("FIONBIO", FIONBIO);
#else
    UNDEFINED("FIONBIO");
#endif
#ifdef FIONREAD
    CONST("FIONREAD", FIONREAD);
#else
    UNDEFINED("FIONREAD");
#endif
#ifdef FUSE_CTL_SUPER_MAGIC
    CONST("FUSE_CTL_SUPER_MAGIC", FUSE_CTL_SUPER_MAGIC);
#else
    UNDEFINED("FUSE_CTL_SUPER_MAGIC");
#endif
#ifdef FUTEX_WAIT_PRIVATE
    CONST("FUTEX_WAIT_PRIVATE", FUTEX_WAIT_PRIVATE);
#else
    UNDEFINED("FUTEX_WAIT_PRIVATE");
#endif
#ifdef F_ALLOCATEALL
    CONST("F_ALLOCATEALL", F_ALLOCATEALL);
#else
    UNDEFINED("F_ALLOCATEALL");
#endif
#ifdef F_ALLOCATECONTIG
    CONST("F_ALLOCATECONTIG", F_ALLOCATECONTIG);
#else
    UNDEFINED("F_ALLOCATECONTIG");
#endif
#ifdef F_BARRIERFSYNC
    CONST("F_BARRIERFSYNC", F_BARRIERFSYNC);
#else
    UNDEFINED("F_BARRIERFSYNC");
#endif
#ifdef F_DUPFD_CLOEXEC
    CONST("F_DUPFD_CLOEXEC", F_DUPFD_CLOEXEC);
#else
    UNDEFINED("F_DUPFD_CLOEXEC");
#endif
#ifdef F_FULLFSYNC
    CONST("F_FULLFSYNC", F_FULLFSYNC);
#else
    UNDEFINED("F_FULLFSYNC");
#endif
#ifdef F_GETFD
    CONST("F_GETFD", F_GETFD);
#else
    UNDEFINED("F_GETFD");
#endif
#ifdef F_GETFL
    CONST("F_GETFL", F_GETFL);
#else
    UNDEFINED("F_GETFL");
#endif
#ifdef F_GETNOSIGPIPE
    CONST("F_GETNOSIGPIPE", F_GETNOSIGPIPE);
#else
    UNDEFINED("F_GETNOSIGPIPE");
#endif
#ifdef F_GETPATH
    CONST("F_GETPATH", F_GETPATH);
#else
    UNDEFINED("F_GETPATH");
#endif
#ifdef F_NOCACHE
    CONST("F_NOCACHE", F_NOCACHE);
#else
    UNDEFINED("F_NOCACHE");
#endif
#ifdef F_OFD_GETLK
    CONST("F_OFD_GETLK", F_OFD_GETLK);
#else
    UNDEFINED("F_OFD_GETLK");
#endif
#ifdef F_OFD_SETLK
    CONST("F_OFD_SETLK", F_OFD_SETLK);
#else
    UNDEFINED("F_OFD_SETLK");
#endif
#ifdef F_PEOFPOSMODE
    CONST("F_PEOFPOSMODE", F_PEOFPOSMODE);
#else
    UNDEFINED("F_PEOFPOSMODE");
#endif
#ifdef F_PREALLOCATE
    CONST("F_PREALLOCATE", F_PREALLOCATE);
#else
    UNDEFINED("F_PREALLOCATE");
#endif
#ifdef F_RDAHEAD
    CONST("F_RDAHEAD", F_RDAHEAD);
#else
    UNDEFINED("F_RDAHEAD");
#endif
#ifdef F_RDLCK
    CONST("F_RDLCK", F_RDLCK);
#else
    UNDEFINED("F_RDLCK");
#endif
#ifdef F_SETFD
    CONST("F_SETFD", F_SETFD);
#else
    UNDEFINED("F_SETFD");
#endif
#ifdef F_SETFL
    CONST("F_SETFL", F_SETFL);
#else
    UNDEFINED("F_SETFL");
#endif
#ifdef F_SETNOSIGPIPE
    CONST("F_SETNOSIGPIPE", F_SETNOSIGPIPE);
#else
    UNDEFINED("F_SETNOSIGPIPE");
#endif
#ifdef F_UNLCK
    CONST("F_UNLCK", F_UNLCK);
#else
    UNDEFINED("F_UNLCK");
#endif
#ifdef F_WRLCK
    CONST("F_WRLCK", F_WRLCK);
#else
    UNDEFINED("F_WRLCK");
#endif
#ifdef ICANON
    CONST("ICANON", ICANON);
#else
    UNDEFINED("ICANON");
#endif
#ifdef ICRNL
    CONST("ICRNL", ICRNL);
#else
    UNDEFINED("ICRNL");
#endif
#ifdef IEXTEN
    CONST("IEXTEN", IEXTEN);
#else
    UNDEFINED("IEXTEN");
#endif
#ifdef IFF_UP
    CONST("IFF_UP", IFF_UP);
#else
    UNDEFINED("IFF_UP");
#endif
#ifdef IGNBRK
    CONST("IGNBRK", IGNBRK);
#else
    UNDEFINED("IGNBRK");
#endif
#ifdef IGNCR
    CONST("IGNCR", IGNCR);
#else
    UNDEFINED("IGNCR");
#endif
#ifdef INLCR
    CONST("INLCR", INLCR);
#else
    UNDEFINED("INLCR");
#endif
#ifdef INT32_MAX
    CONST("INT32_MAX", INT32_MAX);
#else
    UNDEFINED("INT32_MAX");
#endif
#ifdef INT64_MAX
    CONST("INT64_MAX", INT64_MAX);
#else
    UNDEFINED("INT64_MAX");
#endif
#ifdef INT_MAX
    CONST("INT_MAX", INT_MAX);
#else
    UNDEFINED("INT_MAX");
#endif
#ifdef IN_CLOEXEC
    CONST("IN_CLOEXEC", IN_CLOEXEC);
#else
    UNDEFINED("IN_CLOEXEC");
#endif
#ifdef IN_DONT_FOLLOW
    CONST("IN_DONT_FOLLOW", IN_DONT_FOLLOW);
#else
    UNDEFINED("IN_DONT_FOLLOW");
#endif
#ifdef IN_MASK_CREATE
    CONST("IN_MASK_CREATE", IN_MASK_CREATE);
#else
    UNDEFINED("IN_MASK_CREATE");
#endif
#ifdef IN_NONBLOCK
    CONST("IN_NONBLOCK", IN_NONBLOCK);
#else
    UNDEFINED("IN_NONBLOCK");
#endif
#ifdef IORING_REGISTER_PBUF_RING
    CONST("IORING_REGISTER_PBUF_RING", IORING_REGISTER_PBUF_RING);
#else
    UNDEFINED("IORING_REGISTER_PBUF_RING");
#endif
#ifdef IORING_REGISTER_SYNC_CANCEL
    CONST("IORING_REGISTER_SYNC_CANCEL", IORING_REGISTER_SYNC_CANCEL);
#else
    UNDEFINED("IORING_REGISTER_SYNC_CANCEL");
#endif
#ifdef IORING_SETUP_NO_SQARRAY
    CONST("IORING_SETUP_NO_SQARRAY", IORING_SETUP_NO_SQARRAY);
#else
    UNDEFINED("IORING_SETUP_NO_SQARRAY");
#endif
#ifdef IORING_UNREGISTER_PBUF_RING
    CONST("IORING_UNREGISTER_PBUF_RING", IORING_UNREGISTER_PBUF_RING);
#else
    UNDEFINED("IORING_UNREGISTER_PBUF_RING");
#endif
#ifdef IOSQE_BUFFER_SELECT
    CONST("IOSQE_BUFFER_SELECT", IOSQE_BUFFER_SELECT);
#else
    UNDEFINED("IOSQE_BUFFER_SELECT");
#endif
#ifdef IPPROTO_IP
    CONST("IPPROTO_IP", IPPROTO_IP);
#else
    UNDEFINED("IPPROTO_IP");
#endif
#ifdef IPPROTO_TCP
    CONST("IPPROTO_TCP", IPPROTO_TCP);
#else
    UNDEFINED("IPPROTO_TCP");
#endif
#ifdef IPPROTO_UDP
    CONST("IPPROTO_UDP", IPPROTO_UDP);
#else
    UNDEFINED("IPPROTO_UDP");
#endif
#ifdef IP_ADD_MEMBERSHIP
    CONST("IP_ADD_MEMBERSHIP", IP_ADD_MEMBERSHIP);
#else
    UNDEFINED("IP_ADD_MEMBERSHIP");
#endif
#ifdef ISIG
    CONST("ISIG", ISIG);
#else
    UNDEFINED("ISIG");
#endif
#ifdef ISTRIP
    CONST("ISTRIP", ISTRIP);
#else
    UNDEFINED("ISTRIP");
#endif
#ifdef IXON
    CONST("IXON", IXON);
#else
    UNDEFINED("IXON");
#endif
#ifdef KERN_PROC
    CONST("KERN_PROC", KERN_PROC);
#else
    UNDEFINED("KERN_PROC");
#endif
#ifdef KERN_PROCARGS2
    CONST("KERN_PROCARGS2", KERN_PROCARGS2);
#else
    UNDEFINED("KERN_PROCARGS2");
#endif
#ifdef KERN_PROC_PATHNAME
    CONST("KERN_PROC_PATHNAME", KERN_PROC_PATHNAME);
#else
    UNDEFINED("KERN_PROC_PATHNAME");
#endif
#ifdef KEVENT_FLAG_ERROR_EVENTS
    CONST("KEVENT_FLAG_ERROR_EVENTS", KEVENT_FLAG_ERROR_EVENTS);
#else
    UNDEFINED("KEVENT_FLAG_ERROR_EVENTS");
#endif
#ifdef LOCK_EX
    CONST("LOCK_EX", LOCK_EX);
#else
    UNDEFINED("LOCK_EX");
#endif
#ifdef LOCK_NB
    CONST("LOCK_NB", LOCK_NB);
#else
    UNDEFINED("LOCK_NB");
#endif
#ifdef LOCK_SH
    CONST("LOCK_SH", LOCK_SH);
#else
    UNDEFINED("LOCK_SH");
#endif
#ifdef LOCK_UN
    CONST("LOCK_UN", LOCK_UN);
#else
    UNDEFINED("LOCK_UN");
#endif
#ifdef MADV_DONTFORK
    CONST("MADV_DONTFORK", MADV_DONTFORK);
#else
    UNDEFINED("MADV_DONTFORK");
#endif
#ifdef MADV_DONTNEED
    CONST("MADV_DONTNEED", MADV_DONTNEED);
#else
    UNDEFINED("MADV_DONTNEED");
#endif
#ifdef MADV_FREE
    CONST("MADV_FREE", MADV_FREE);
#else
    UNDEFINED("MADV_FREE");
#endif
#ifdef MAP_ANON
    CONST("MAP_ANON", MAP_ANON);
#else
    UNDEFINED("MAP_ANON");
#endif
#if defined(MAP_ANON) && defined(MAP_JIT) && defined(MAP_PRIVATE)
    CONST("MAP_ANON | MAP_JIT | MAP_PRIVATE", MAP_ANON | MAP_JIT | MAP_PRIVATE);
#else
    UNDEFINED("MAP_ANON | MAP_JIT | MAP_PRIVATE");
#endif
#ifdef MAP_ANONYMOUS
    CONST("MAP_ANONYMOUS", MAP_ANONYMOUS);
#else
    UNDEFINED("MAP_ANONYMOUS");
#endif
#ifdef MAP_FAILED
    CONST("MAP_FAILED", (intptr_t)(MAP_FAILED));
#else
    UNDEFINED("MAP_FAILED");
#endif
#ifdef MAP_FIXED
    CONST("MAP_FIXED", MAP_FIXED);
#else
    UNDEFINED("MAP_FIXED");
#endif
#ifdef MAP_NORESERVE
    CONST("MAP_NORESERVE", MAP_NORESERVE);
#else
    UNDEFINED("MAP_NORESERVE");
#endif
#ifdef MAP_PRIVATE
    CONST("MAP_PRIVATE", MAP_PRIVATE);
#else
    UNDEFINED("MAP_PRIVATE");
#endif
#ifdef MAP_SHARED
    CONST("MAP_SHARED", MAP_SHARED);
#else
    UNDEFINED("MAP_SHARED");
#endif
#ifdef MFD_CLOEXEC
    CONST("MFD_CLOEXEC", MFD_CLOEXEC);
#else
    UNDEFINED("MFD_CLOEXEC");
#endif
#ifdef MFD_EXEC
    CONST("MFD_EXEC", MFD_EXEC);
#else
    UNDEFINED("MFD_EXEC");
#endif
#ifdef MSG_CMSG_CLOEXEC
    CONST("MSG_CMSG_CLOEXEC", MSG_CMSG_CLOEXEC);
#else
    UNDEFINED("MSG_CMSG_CLOEXEC");
#endif
#ifdef MSG_CTRUNC
    CONST("MSG_CTRUNC", MSG_CTRUNC);
#else
    UNDEFINED("MSG_CTRUNC");
#endif
#ifdef MSG_DONTWAIT
    CONST("MSG_DONTWAIT", MSG_DONTWAIT);
#else
    UNDEFINED("MSG_DONTWAIT");
#endif
#ifdef MSG_MORE
    CONST("MSG_MORE", MSG_MORE);
#else
    UNDEFINED("MSG_MORE");
#endif
#ifdef MSG_NOSIGNAL
    CONST("MSG_NOSIGNAL", MSG_NOSIGNAL);
#else
    UNDEFINED("MSG_NOSIGNAL");
#endif
#ifdef M_MMAP_THRESHOLD
    CONST("M_MMAP_THRESHOLD", M_MMAP_THRESHOLD);
#else
    UNDEFINED("M_MMAP_THRESHOLD");
#endif
#ifdef M_TRIM_THRESHOLD
    CONST("M_TRIM_THRESHOLD", M_TRIM_THRESHOLD);
#else
    UNDEFINED("M_TRIM_THRESHOLD");
#endif
#ifdef NCCS
    CONST("NCCS", NCCS);
#else
    UNDEFINED("NCCS");
#endif
#ifdef NOTE_ABSOLUTE
    CONST("NOTE_ABSOLUTE", NOTE_ABSOLUTE);
#else
    UNDEFINED("NOTE_ABSOLUTE");
#endif
#ifdef NOTE_ABSTIME
    CONST("NOTE_ABSTIME", NOTE_ABSTIME);
#else
    UNDEFINED("NOTE_ABSTIME");
#endif
#ifdef NOTE_BACKGROUND
    CONST("NOTE_BACKGROUND", NOTE_BACKGROUND);
#else
    UNDEFINED("NOTE_BACKGROUND");
#endif
#ifdef NOTE_CRITICAL
    CONST("NOTE_CRITICAL", NOTE_CRITICAL);
#else
    UNDEFINED("NOTE_CRITICAL");
#endif
#ifdef NOTE_FFNOP
    CONST("NOTE_FFNOP", NOTE_FFNOP);
#else
    UNDEFINED("NOTE_FFNOP");
#endif
#ifdef NOTE_LEEWAY
    CONST("NOTE_LEEWAY", NOTE_LEEWAY);
#else
    UNDEFINED("NOTE_LEEWAY");
#endif
#ifdef NOTE_MACHTIME
    CONST("NOTE_MACHTIME", NOTE_MACHTIME);
#else
    UNDEFINED("NOTE_MACHTIME");
#endif
#ifdef NOTE_MACH_CONTINUOUS_TIME
    CONST("NOTE_MACH_CONTINUOUS_TIME", NOTE_MACH_CONTINUOUS_TIME);
#else
    UNDEFINED("NOTE_MACH_CONTINUOUS_TIME");
#endif
#ifdef NOTE_NSECONDS
    CONST("NOTE_NSECONDS", NOTE_NSECONDS);
#else
    UNDEFINED("NOTE_NSECONDS");
#endif
#ifdef NOTE_SECONDS
    CONST("NOTE_SECONDS", NOTE_SECONDS);
#else
    UNDEFINED("NOTE_SECONDS");
#endif
#ifdef NOTE_TRIGGER
    CONST("NOTE_TRIGGER", NOTE_TRIGGER);
#else
    UNDEFINED("NOTE_TRIGGER");
#endif
#ifdef NOTE_USECONDS
    CONST("NOTE_USECONDS", NOTE_USECONDS);
#else
    UNDEFINED("NOTE_USECONDS");
#endif
#ifdef NSFS_MAGIC
    CONST("NSFS_MAGIC", NSFS_MAGIC);
#else
    UNDEFINED("NSFS_MAGIC");
#endif
#ifdef OPOST
    CONST("OPOST", OPOST);
#else
    UNDEFINED("OPOST");
#endif
#ifdef O_APPEND
    CONST("O_APPEND", O_APPEND);
#else
    UNDEFINED("O_APPEND");
#endif
#ifdef O_CLOEXEC
    CONST("O_CLOEXEC", O_CLOEXEC);
#else
    UNDEFINED("O_CLOEXEC");
#endif
#ifdef O_CREAT
    CONST("O_CREAT", O_CREAT);
#else
    UNDEFINED("O_CREAT");
#endif
#ifdef O_DIRECTORY
    CONST("O_DIRECTORY", O_DIRECTORY);
#else
    UNDEFINED("O_DIRECTORY");
#endif
#ifdef O_EXCL
    CONST("O_EXCL", O_EXCL);
#else
    UNDEFINED("O_EXCL");
#endif
#ifdef O_EXLOCK
    CONST("O_EXLOCK", O_EXLOCK);
#else
    UNDEFINED("O_EXLOCK");
#endif
#ifdef O_NOFOLLOW
    CONST("O_NOFOLLOW", O_NOFOLLOW);
#else
    UNDEFINED("O_NOFOLLOW");
#endif
#ifdef O_NONBLOCK
    CONST("O_NONBLOCK", O_NONBLOCK);
#else
    UNDEFINED("O_NONBLOCK");
#endif
#ifdef O_PATH
    CONST("O_PATH", O_PATH);
#else
    UNDEFINED("O_PATH");
#endif
#ifdef O_RDONLY
    CONST("O_RDONLY", O_RDONLY);
#else
    UNDEFINED("O_RDONLY");
#endif
#ifdef O_RDWR
    CONST("O_RDWR", O_RDWR);
#else
    UNDEFINED("O_RDWR");
#endif
#ifdef O_TRUNC
    CONST("O_TRUNC", O_TRUNC);
#else
    UNDEFINED("O_TRUNC");
#endif
#ifdef O_WRONLY
    CONST("O_WRONLY", O_WRONLY);
#else
    UNDEFINED("O_WRONLY");
#endif
#ifdef PARENB
    CONST("PARENB", PARENB);
#else
    UNDEFINED("PARENB");
#endif
#ifdef PARMRK
    CONST("PARMRK", PARMRK);
#else
    UNDEFINED("PARMRK");
#endif
#ifdef PENDIN
    CONST("PENDIN", PENDIN);
#else
    UNDEFINED("PENDIN");
#endif
#ifdef PERF_ATTR_SIZE_VER0
    CONST("PERF_ATTR_SIZE_VER0", PERF_ATTR_SIZE_VER0);
#else
    UNDEFINED("PERF_ATTR_SIZE_VER0");
#endif
#ifdef PERF_COUNT_HW_BRANCH_MISSES
    CONST("PERF_COUNT_HW_BRANCH_MISSES", PERF_COUNT_HW_BRANCH_MISSES);
#else
    UNDEFINED("PERF_COUNT_HW_BRANCH_MISSES");
#endif
#ifdef PERF_COUNT_HW_CACHE_MISSES
    CONST("PERF_COUNT_HW_CACHE_MISSES", PERF_COUNT_HW_CACHE_MISSES);
#else
    UNDEFINED("PERF_COUNT_HW_CACHE_MISSES");
#endif
#ifdef PERF_COUNT_HW_CPU_CYCLES
    CONST("PERF_COUNT_HW_CPU_CYCLES", PERF_COUNT_HW_CPU_CYCLES);
#else
    UNDEFINED("PERF_COUNT_HW_CPU_CYCLES");
#endif
#ifdef PERF_COUNT_HW_INSTRUCTIONS
    CONST("PERF_COUNT_HW_INSTRUCTIONS", PERF_COUNT_HW_INSTRUCTIONS);
#else
    UNDEFINED("PERF_COUNT_HW_INSTRUCTIONS");
#endif
#ifdef PERF_COUNT_HW_STALLED_CYCLES_FRONTEND
    CONST("PERF_COUNT_HW_STALLED_CYCLES_FRONTEND", PERF_COUNT_HW_STALLED_CYCLES_FRONTEND);
#else
    UNDEFINED("PERF_COUNT_HW_STALLED_CYCLES_FRONTEND");
#endif
#ifdef PERF_FLAG_FD_CLOEXEC
    CONST("PERF_FLAG_FD_CLOEXEC", PERF_FLAG_FD_CLOEXEC);
#else
    UNDEFINED("PERF_FLAG_FD_CLOEXEC");
#endif
#ifdef PERF_FORMAT_GROUP
    CONST("PERF_FORMAT_GROUP", PERF_FORMAT_GROUP);
#else
    UNDEFINED("PERF_FORMAT_GROUP");
#endif
#ifdef PERF_FORMAT_TOTAL_TIME_ENABLED
    CONST("PERF_FORMAT_TOTAL_TIME_ENABLED", PERF_FORMAT_TOTAL_TIME_ENABLED);
#else
    UNDEFINED("PERF_FORMAT_TOTAL_TIME_ENABLED");
#endif
#if defined(PERF_FORMAT_TOTAL_TIME_ENABLED) && defined(PERF_FORMAT_TOTAL_TIME_RUNNING)
    CONST("PERF_FORMAT_TOTAL_TIME_ENABLED | PERF_FORMAT_TOTAL_TIME_RUNNING", PERF_FORMAT_TOTAL_TIME_ENABLED | PERF_FORMAT_TOTAL_TIME_RUNNING);
#else
    UNDEFINED("PERF_FORMAT_TOTAL_TIME_ENABLED | PERF_FORMAT_TOTAL_TIME_RUNNING");
#endif
#ifdef PERF_FORMAT_TOTAL_TIME_RUNNING
    CONST("PERF_FORMAT_TOTAL_TIME_RUNNING", PERF_FORMAT_TOTAL_TIME_RUNNING);
#else
    UNDEFINED("PERF_FORMAT_TOTAL_TIME_RUNNING");
#endif
#ifdef PERF_RECORD_LOST
    CONST("PERF_RECORD_LOST", PERF_RECORD_LOST);
#else
    UNDEFINED("PERF_RECORD_LOST");
#endif
#ifdef PERF_RECORD_MMAP
    CONST("PERF_RECORD_MMAP", PERF_RECORD_MMAP);
#else
    UNDEFINED("PERF_RECORD_MMAP");
#endif
#ifdef PERF_RECORD_MMAP2
    CONST("PERF_RECORD_MMAP2", PERF_RECORD_MMAP2);
#else
    UNDEFINED("PERF_RECORD_MMAP2");
#endif
#ifdef PERF_RECORD_SAMPLE
    CONST("PERF_RECORD_SAMPLE", PERF_RECORD_SAMPLE);
#else
    UNDEFINED("PERF_RECORD_SAMPLE");
#endif
#ifdef PERF_RECORD_THROTTLE
    CONST("PERF_RECORD_THROTTLE", PERF_RECORD_THROTTLE);
#else
    UNDEFINED("PERF_RECORD_THROTTLE");
#endif
#ifdef PERF_RECORD_UNTHROTTLE
    CONST("PERF_RECORD_UNTHROTTLE", PERF_RECORD_UNTHROTTLE);
#else
    UNDEFINED("PERF_RECORD_UNTHROTTLE");
#endif
#ifdef PERF_SAMPLE_CALLCHAIN
    CONST("PERF_SAMPLE_CALLCHAIN", PERF_SAMPLE_CALLCHAIN);
#else
    UNDEFINED("PERF_SAMPLE_CALLCHAIN");
#endif
#ifdef PERF_SAMPLE_IP
    CONST("PERF_SAMPLE_IP", PERF_SAMPLE_IP);
#else
    UNDEFINED("PERF_SAMPLE_IP");
#endif
#ifdef PERF_TYPE_HARDWARE
    CONST("PERF_TYPE_HARDWARE", PERF_TYPE_HARDWARE);
#else
    UNDEFINED("PERF_TYPE_HARDWARE");
#endif
#ifdef PERF_TYPE_HW_CACHE
    CONST("PERF_TYPE_HW_CACHE", PERF_TYPE_HW_CACHE);
#else
    UNDEFINED("PERF_TYPE_HW_CACHE");
#endif
#ifdef PERF_TYPE_RAW
    CONST("PERF_TYPE_RAW", PERF_TYPE_RAW);
#else
    UNDEFINED("PERF_TYPE_RAW");
#endif
#ifdef PF_R
    CONST("PF_R", PF_R);
#else
    UNDEFINED("PF_R");
#endif
#ifdef PF_W
    CONST("PF_W", PF_W);
#else
    UNDEFINED("PF_W");
#endif
#ifdef PF_X
    CONST("PF_X", PF_X);
#else
    UNDEFINED("PF_X");
#endif
#ifdef POLLERR
    CONST("POLLERR", POLLERR);
#else
    UNDEFINED("POLLERR");
#endif
#ifdef POLLHUP
    CONST("POLLHUP", POLLHUP);
#else
    UNDEFINED("POLLHUP");
#endif
#ifdef POLLIN
    CONST("POLLIN", POLLIN);
#else
    UNDEFINED("POLLIN");
#endif
#ifdef POLLNVAL
    CONST("POLLNVAL", POLLNVAL);
#else
    UNDEFINED("POLLNVAL");
#endif
#ifdef POLLOUT
    CONST("POLLOUT", POLLOUT);
#else
    UNDEFINED("POLLOUT");
#endif
#ifdef POSIX_SPAWN_CLOEXEC_DEFAULT
    CONST("POSIX_SPAWN_CLOEXEC_DEFAULT", POSIX_SPAWN_CLOEXEC_DEFAULT);
#else
    UNDEFINED("POSIX_SPAWN_CLOEXEC_DEFAULT");
#endif
#ifdef POSIX_SPAWN_SETPGROUP
    CONST("POSIX_SPAWN_SETPGROUP", POSIX_SPAWN_SETPGROUP);
#else
    UNDEFINED("POSIX_SPAWN_SETPGROUP");
#endif
#ifdef POSIX_SPAWN_SETSID
    CONST("POSIX_SPAWN_SETSID", POSIX_SPAWN_SETSID);
#else
    UNDEFINED("POSIX_SPAWN_SETSID");
#endif
#ifdef POSIX_SPAWN_SETSIGDEF
    CONST("POSIX_SPAWN_SETSIGDEF", POSIX_SPAWN_SETSIGDEF);
#else
    UNDEFINED("POSIX_SPAWN_SETSIGDEF");
#endif
#ifdef POSIX_SPAWN_SETSIGMASK
    CONST("POSIX_SPAWN_SETSIGMASK", POSIX_SPAWN_SETSIGMASK);
#else
    UNDEFINED("POSIX_SPAWN_SETSIGMASK");
#endif
#ifdef PROC_SUPER_MAGIC
    CONST("PROC_SUPER_MAGIC", PROC_SUPER_MAGIC);
#else
    UNDEFINED("PROC_SUPER_MAGIC");
#endif
#ifdef PROT_EXEC
    CONST("PROT_EXEC", PROT_EXEC);
#else
    UNDEFINED("PROT_EXEC");
#endif
#ifdef PROT_NONE
    CONST("PROT_NONE", PROT_NONE);
#else
    UNDEFINED("PROT_NONE");
#endif
#ifdef PROT_READ
    CONST("PROT_READ", PROT_READ);
#else
    UNDEFINED("PROT_READ");
#endif
#if defined(PROT_READ) && defined(PROT_WRITE)
    CONST("PROT_READ | PROT_WRITE", PROT_READ | PROT_WRITE);
#else
    UNDEFINED("PROT_READ | PROT_WRITE");
#endif
#if defined(PROT_READ) && defined(PROT_WRITE) && defined(PROT_EXEC)
    CONST("PROT_READ | PROT_WRITE | PROT_EXEC", PROT_READ | PROT_WRITE | PROT_EXEC);
#else
    UNDEFINED("PROT_READ | PROT_WRITE | PROT_EXEC");
#endif
#ifdef PROT_WRITE
    CONST("PROT_WRITE", PROT_WRITE);
#else
    UNDEFINED("PROT_WRITE");
#endif
#ifdef PR_SET_PDEATHSIG
    CONST("PR_SET_PDEATHSIG", PR_SET_PDEATHSIG);
#else
    UNDEFINED("PR_SET_PDEATHSIG");
#endif
#ifdef PSTOREFS_MAGIC
    CONST("PSTOREFS_MAGIC", PSTOREFS_MAGIC);
#else
    UNDEFINED("PSTOREFS_MAGIC");
#endif
#ifdef PT_GNU_RELRO
    CONST("PT_GNU_RELRO", PT_GNU_RELRO);
#else
    UNDEFINED("PT_GNU_RELRO");
#endif
#ifdef PT_GNU_STACK
    CONST("PT_GNU_STACK", PT_GNU_STACK);
#else
    UNDEFINED("PT_GNU_STACK");
#endif
#ifdef PT_PHDR
    CONST("PT_PHDR", PT_PHDR);
#else
    UNDEFINED("PT_PHDR");
#endif
/* FreeBSD's P_* selectors are enum members in <sys/wait.h>. */
#if defined(__FreeBSD__)
    CONST("P_ALL", P_ALL);
#else
    UNDEFINED("P_ALL");
#endif
#if defined(__FreeBSD__)
    CONST("P_PGID", P_PGID);
#else
    UNDEFINED("P_PGID");
#endif
#if defined(__FreeBSD__)
    CONST("P_PID", P_PID);
#else
    UNDEFINED("P_PID");
#endif
#ifdef QOS_CLASS_USER_INITIATED
    CONST("QOS_CLASS_USER_INITIATED", QOS_CLASS_USER_INITIATED);
#else
    UNDEFINED("QOS_CLASS_USER_INITIATED");
#endif
#ifdef RENAME_EXCHANGE
    CONST("RENAME_EXCHANGE", RENAME_EXCHANGE);
#else
    UNDEFINED("RENAME_EXCHANGE");
#endif
#ifdef RENAME_SWAP
    CONST("RENAME_SWAP", RENAME_SWAP);
#else
    UNDEFINED("RENAME_SWAP");
#endif
#ifdef RLIMIT_NOFILE
    CONST("RLIMIT_NOFILE", RLIMIT_NOFILE);
#else
    UNDEFINED("RLIMIT_NOFILE");
#endif
#ifdef RLIMIT_NPROC
    CONST("RLIMIT_NPROC", RLIMIT_NPROC);
#else
    UNDEFINED("RLIMIT_NPROC");
#endif
#ifdef RLIMIT_STACK
    CONST("RLIMIT_STACK", RLIMIT_STACK);
#else
    UNDEFINED("RLIMIT_STACK");
#endif
#ifdef RTLD_DEFAULT
    CONST("RTLD_DEFAULT", (intptr_t)(RTLD_DEFAULT));
#else
    UNDEFINED("RTLD_DEFAULT");
#endif
#ifdef RTLD_DI_LINKMAP
    CONST("RTLD_DI_LINKMAP", RTLD_DI_LINKMAP);
#else
    UNDEFINED("RTLD_DI_LINKMAP");
#endif
#ifdef RTLD_GLOBAL
    CONST("RTLD_GLOBAL", RTLD_GLOBAL);
#else
    UNDEFINED("RTLD_GLOBAL");
#endif
#ifdef RTLD_LAZY
    CONST("RTLD_LAZY", RTLD_LAZY);
#else
    UNDEFINED("RTLD_LAZY");
#endif
#ifdef RTLD_LOCAL
    CONST("RTLD_LOCAL", RTLD_LOCAL);
#else
    UNDEFINED("RTLD_LOCAL");
#endif
#ifdef RTLD_MAIN_ONLY
    CONST("RTLD_MAIN_ONLY", (intptr_t)(RTLD_MAIN_ONLY));
#else
    UNDEFINED("RTLD_MAIN_ONLY");
#endif
#ifdef RTLD_NEXT
    CONST("RTLD_NEXT", (intptr_t)(RTLD_NEXT));
#else
    UNDEFINED("RTLD_NEXT");
#endif
#ifdef RTLD_NOLOAD
    CONST("RTLD_NOLOAD", RTLD_NOLOAD);
#else
    UNDEFINED("RTLD_NOLOAD");
#endif
#ifdef RTLD_NOW
    CONST("RTLD_NOW", RTLD_NOW);
#else
    UNDEFINED("RTLD_NOW");
#endif
#if defined(RTLD_NOW) && defined(RTLD_LOCAL)
    CONST("RTLD_NOW | RTLD_LOCAL", RTLD_NOW | RTLD_LOCAL);
#else
    UNDEFINED("RTLD_NOW | RTLD_LOCAL");
#endif
#ifdef RTLD_SELF
    CONST("RTLD_SELF", (intptr_t)(RTLD_SELF));
#else
    UNDEFINED("RTLD_SELF");
#endif
#ifdef RUSAGE_INFO_V4
    CONST("RUSAGE_INFO_V4", RUSAGE_INFO_V4);
#else
    UNDEFINED("RUSAGE_INFO_V4");
#endif
#ifdef RUSAGE_SELF
    CONST("RUSAGE_SELF", RUSAGE_SELF);
#else
    UNDEFINED("RUSAGE_SELF");
#endif
#ifdef R_X86_64_64
    CONST("R_X86_64_64", R_X86_64_64);
#else
    UNDEFINED("R_X86_64_64");
#endif
#ifdef R_X86_64_GLOB_DAT
    CONST("R_X86_64_GLOB_DAT", R_X86_64_GLOB_DAT);
#else
    UNDEFINED("R_X86_64_GLOB_DAT");
#endif
#ifdef R_X86_64_GOTPCREL
    CONST("R_X86_64_GOTPCREL", R_X86_64_GOTPCREL);
#else
    UNDEFINED("R_X86_64_GOTPCREL");
#endif
#ifdef R_X86_64_PC32
    CONST("R_X86_64_PC32", R_X86_64_PC32);
#else
    UNDEFINED("R_X86_64_PC32");
#endif
#ifdef R_X86_64_PLT32
    CONST("R_X86_64_PLT32", R_X86_64_PLT32);
#else
    UNDEFINED("R_X86_64_PLT32");
#endif
#ifdef R_X86_64_RELATIVE
    CONST("R_X86_64_RELATIVE", R_X86_64_RELATIVE);
#else
    UNDEFINED("R_X86_64_RELATIVE");
#endif
#ifdef SA_ONSTACK
    CONST("SA_ONSTACK", SA_ONSTACK);
#else
    UNDEFINED("SA_ONSTACK");
#endif
#if defined(SA_ONSTACK) && defined(SA_SIGINFO) && defined(SA_RESETHAND)
    CONST("SA_ONSTACK | SA_SIGINFO | SA_RESETHAND", (int)(SA_ONSTACK | SA_SIGINFO | SA_RESETHAND));
#else
    UNDEFINED("SA_ONSTACK | SA_SIGINFO | SA_RESETHAND");
#endif
#ifdef SA_RESETHAND
    CONST("SA_RESETHAND", SA_RESETHAND);
#else
    UNDEFINED("SA_RESETHAND");
#endif
#ifdef SA_RESTART
    CONST("SA_RESTART", SA_RESTART);
#else
    UNDEFINED("SA_RESTART");
#endif
#ifdef SA_SIGINFO
    CONST("SA_SIGINFO", SA_SIGINFO);
#else
    UNDEFINED("SA_SIGINFO");
#endif
#ifdef SCM_RIGHTS
    CONST("SCM_RIGHTS", SCM_RIGHTS);
#else
    UNDEFINED("SCM_RIGHTS");
#endif
#ifdef SECURITYFS_MAGIC
    CONST("SECURITYFS_MAGIC", SECURITYFS_MAGIC);
#else
    UNDEFINED("SECURITYFS_MAGIC");
#endif
#ifdef SEEK_CUR
    CONST("SEEK_CUR", SEEK_CUR);
#else
    UNDEFINED("SEEK_CUR");
#endif
#ifdef SEEK_END
    CONST("SEEK_END", SEEK_END);
#else
    UNDEFINED("SEEK_END");
#endif
#ifdef SEEK_SET
    CONST("SEEK_SET", SEEK_SET);
#else
    UNDEFINED("SEEK_SET");
#endif
#ifdef SELINUX_MAGIC
    CONST("SELINUX_MAGIC", SELINUX_MAGIC);
#else
    UNDEFINED("SELINUX_MAGIC");
#endif
#ifdef SFD_CLOEXEC
    CONST("SFD_CLOEXEC", SFD_CLOEXEC);
#else
    UNDEFINED("SFD_CLOEXEC");
#endif
#ifdef SFD_NONBLOCK
    CONST("SFD_NONBLOCK", SFD_NONBLOCK);
#else
    UNDEFINED("SFD_NONBLOCK");
#endif
#ifdef SHF_ALLOC
    CONST("SHF_ALLOC", SHF_ALLOC);
#else
    UNDEFINED("SHF_ALLOC");
#endif
#ifdef SHF_EXECINSTR
    CONST("SHF_EXECINSTR", SHF_EXECINSTR);
#else
    UNDEFINED("SHF_EXECINSTR");
#endif
#ifdef SHF_WRITE
    CONST("SHF_WRITE", SHF_WRITE);
#else
    UNDEFINED("SHF_WRITE");
#endif
#ifdef SHT_DYNAMIC
    CONST("SHT_DYNAMIC", SHT_DYNAMIC);
#else
    UNDEFINED("SHT_DYNAMIC");
#endif
#ifdef SHT_DYNSYM
    CONST("SHT_DYNSYM", SHT_DYNSYM);
#else
    UNDEFINED("SHT_DYNSYM");
#endif
#ifdef SHT_HASH
    CONST("SHT_HASH", SHT_HASH);
#else
    UNDEFINED("SHT_HASH");
#endif
#ifdef SHT_PROGBITS
    CONST("SHT_PROGBITS", SHT_PROGBITS);
#else
    UNDEFINED("SHT_PROGBITS");
#endif
#ifdef SHT_RELA
    CONST("SHT_RELA", SHT_RELA);
#else
    UNDEFINED("SHT_RELA");
#endif
#ifdef SHT_STRTAB
    CONST("SHT_STRTAB", SHT_STRTAB);
#else
    UNDEFINED("SHT_STRTAB");
#endif
#ifdef SHT_SYMTAB
    CONST("SHT_SYMTAB", SHT_SYMTAB);
#else
    UNDEFINED("SHT_SYMTAB");
#endif
#ifdef SHUT_RD
    CONST("SHUT_RD", SHUT_RD);
#else
    UNDEFINED("SHUT_RD");
#endif
#ifdef SHUT_RDWR
    CONST("SHUT_RDWR", SHUT_RDWR);
#else
    UNDEFINED("SHUT_RDWR");
#endif
#ifdef SHUT_WR
    CONST("SHUT_WR", SHUT_WR);
#else
    UNDEFINED("SHUT_WR");
#endif
#ifdef SIGABRT
    CONST("SIGABRT", SIGABRT);
#else
    UNDEFINED("SIGABRT");
#endif
#ifdef SIGBUS
    CONST("SIGBUS", SIGBUS);
#else
    UNDEFINED("SIGBUS");
#endif
#ifdef SIGCHLD
    CONST("SIGCHLD", SIGCHLD);
#else
    UNDEFINED("SIGCHLD");
#endif
#ifdef SIGCONT
    CONST("SIGCONT", SIGCONT);
#else
    UNDEFINED("SIGCONT");
#endif
#ifdef SIGFPE
    CONST("SIGFPE", SIGFPE);
#else
    UNDEFINED("SIGFPE");
#endif
#ifdef SIGHUP
    CONST("SIGHUP", SIGHUP);
#else
    UNDEFINED("SIGHUP");
#endif
#ifdef SIGILL
    CONST("SIGILL", SIGILL);
#else
    UNDEFINED("SIGILL");
#endif
#ifdef SIGINT
    CONST("SIGINT", SIGINT);
#else
    UNDEFINED("SIGINT");
#endif
#ifdef SIGKILL
    CONST("SIGKILL", SIGKILL);
#else
    UNDEFINED("SIGKILL");
#endif
#ifdef SIGPIPE
    CONST("SIGPIPE", SIGPIPE);
#else
    UNDEFINED("SIGPIPE");
#endif
#ifdef SIGQUIT
    CONST("SIGQUIT", SIGQUIT);
#else
    UNDEFINED("SIGQUIT");
#endif
#ifdef SIGSEGV
    CONST("SIGSEGV", SIGSEGV);
#else
    UNDEFINED("SIGSEGV");
#endif
#ifdef SIGSTOP
    CONST("SIGSTOP", SIGSTOP);
#else
    UNDEFINED("SIGSTOP");
#endif
#ifdef SIGTERM
    CONST("SIGTERM", SIGTERM);
#else
    UNDEFINED("SIGTERM");
#endif
#ifdef SIGTRAP
    CONST("SIGTRAP", SIGTRAP);
#else
    UNDEFINED("SIGTRAP");
#endif
#ifdef SIGTSTP
    CONST("SIGTSTP", SIGTSTP);
#else
    UNDEFINED("SIGTSTP");
#endif
#ifdef SIGUSR1
    CONST("SIGUSR1", SIGUSR1);
#else
    UNDEFINED("SIGUSR1");
#endif
#ifdef SIGUSR2
    CONST("SIGUSR2", SIGUSR2);
#else
    UNDEFINED("SIGUSR2");
#endif
#ifdef SIGWINCH
    CONST("SIGWINCH", SIGWINCH);
#else
    UNDEFINED("SIGWINCH");
#endif
#ifdef SIG_BLOCK
    CONST("SIG_BLOCK", SIG_BLOCK);
#else
    UNDEFINED("SIG_BLOCK");
#endif
#ifdef SIG_DFL
    CONST("SIG_DFL", (intptr_t)(SIG_DFL));
#else
    UNDEFINED("SIG_DFL");
#endif
#ifdef SIG_IGN
    CONST("SIG_IGN", (intptr_t)(SIG_IGN));
#else
    UNDEFINED("SIG_IGN");
#endif
#ifdef SIG_SETMASK
    CONST("SIG_SETMASK", SIG_SETMASK);
#else
    UNDEFINED("SIG_SETMASK");
#endif
#ifdef SIG_UNBLOCK
    CONST("SIG_UNBLOCK", SIG_UNBLOCK);
#else
    UNDEFINED("SIG_UNBLOCK");
#endif
#ifdef SIZE_MAX
    UCONST("SIZE_MAX", SIZE_MAX);
#else
    UNDEFINED("SIZE_MAX");
#endif
#ifdef SMACK_MAGIC
    CONST("SMACK_MAGIC", SMACK_MAGIC);
#else
    UNDEFINED("SMACK_MAGIC");
#endif
#ifdef SOCK_CLOEXEC
    CONST("SOCK_CLOEXEC", SOCK_CLOEXEC);
#else
    UNDEFINED("SOCK_CLOEXEC");
#endif
#ifdef SOCK_DGRAM
    CONST("SOCK_DGRAM", SOCK_DGRAM);
#else
    UNDEFINED("SOCK_DGRAM");
#endif
#ifdef SOCK_NONBLOCK
    CONST("SOCK_NONBLOCK", SOCK_NONBLOCK);
#else
    UNDEFINED("SOCK_NONBLOCK");
#endif
#ifdef SOCK_STREAM
    CONST("SOCK_STREAM", SOCK_STREAM);
#else
    UNDEFINED("SOCK_STREAM");
#endif
#ifdef SOL_SOCKET
    CONST("SOL_SOCKET", SOL_SOCKET);
#else
    UNDEFINED("SOL_SOCKET");
#endif
#ifdef SOL_TLS
    CONST("SOL_TLS", SOL_TLS);
#else
    UNDEFINED("SOL_TLS");
#endif
#ifdef SO_ACCEPTCONN
    CONST("SO_ACCEPTCONN", SO_ACCEPTCONN);
#else
    UNDEFINED("SO_ACCEPTCONN");
#endif
#ifdef SO_ERROR
    CONST("SO_ERROR", SO_ERROR);
#else
    UNDEFINED("SO_ERROR");
#endif
#ifdef SO_MARK
    CONST("SO_MARK", SO_MARK);
#else
    UNDEFINED("SO_MARK");
#endif
#ifdef SO_NOSIGPIPE
    CONST("SO_NOSIGPIPE", SO_NOSIGPIPE);
#else
    UNDEFINED("SO_NOSIGPIPE");
#endif
#ifdef SO_NWRITE
    CONST("SO_NWRITE", SO_NWRITE);
#else
    UNDEFINED("SO_NWRITE");
#endif
#ifdef SO_PEERCRED
    CONST("SO_PEERCRED", SO_PEERCRED);
#else
    UNDEFINED("SO_PEERCRED");
#endif
#ifdef SO_RCVBUF
    CONST("SO_RCVBUF", SO_RCVBUF);
#else
    UNDEFINED("SO_RCVBUF");
#endif
#ifdef SO_RCVTIMEO
    CONST("SO_RCVTIMEO", SO_RCVTIMEO);
#else
    UNDEFINED("SO_RCVTIMEO");
#endif
#ifdef SO_REUSEADDR
    CONST("SO_REUSEADDR", SO_REUSEADDR);
#else
    UNDEFINED("SO_REUSEADDR");
#endif
#ifdef SO_REUSEPORT
    CONST("SO_REUSEPORT", SO_REUSEPORT);
#else
    UNDEFINED("SO_REUSEPORT");
#endif
#ifdef SO_SNDBUF
    CONST("SO_SNDBUF", SO_SNDBUF);
#else
    UNDEFINED("SO_SNDBUF");
#endif
#ifdef SO_SNDTIMEO
    CONST("SO_SNDTIMEO", SO_SNDTIMEO);
#else
    UNDEFINED("SO_SNDTIMEO");
#endif
#ifdef SO_TYPE
    CONST("SO_TYPE", SO_TYPE);
#else
    UNDEFINED("SO_TYPE");
#endif
#ifdef SS_DISABLE
    CONST("SS_DISABLE", SS_DISABLE);
#else
    UNDEFINED("SS_DISABLE");
#endif
#ifdef STATX_BLOCKS
    CONST("STATX_BLOCKS", STATX_BLOCKS);
#else
    UNDEFINED("STATX_BLOCKS");
#endif
#ifdef STATX_INO
    CONST("STATX_INO", STATX_INO);
#else
    UNDEFINED("STATX_INO");
#endif
#ifdef STATX_MTIME
    CONST("STATX_MTIME", STATX_MTIME);
#else
    UNDEFINED("STATX_MTIME");
#endif
#ifdef STATX_NLINK
    CONST("STATX_NLINK", STATX_NLINK);
#else
    UNDEFINED("STATX_NLINK");
#endif
#ifdef STATX_SIZE
    CONST("STATX_SIZE", STATX_SIZE);
#else
    UNDEFINED("STATX_SIZE");
#endif
#ifdef STATX_TYPE
    CONST("STATX_TYPE", STATX_TYPE);
#else
    UNDEFINED("STATX_TYPE");
#endif
#ifdef STB_GLOBAL
    CONST("STB_GLOBAL", STB_GLOBAL);
#else
    UNDEFINED("STB_GLOBAL");
#endif
#ifdef STB_LOCAL
    CONST("STB_LOCAL", STB_LOCAL);
#else
    UNDEFINED("STB_LOCAL");
#endif
#ifdef STT_NOTYPE
    CONST("STT_NOTYPE", STT_NOTYPE);
#else
    UNDEFINED("STT_NOTYPE");
#endif
#ifdef SYSFS_MAGIC
    CONST("SYSFS_MAGIC", SYSFS_MAGIC);
#else
    UNDEFINED("SYSFS_MAGIC");
#endif
#ifdef SYS_accept4
    CONST("SYS_accept4", SYS_accept4);
#else
    UNDEFINED("SYS_accept4");
#endif
#ifdef SYS_epoll_pwait2
    CONST("SYS_epoll_pwait2", SYS_epoll_pwait2);
#else
    UNDEFINED("SYS_epoll_pwait2");
#endif
#ifdef SYS_fstatfs
    CONST("SYS_fstatfs", SYS_fstatfs);
#else
    UNDEFINED("SYS_fstatfs");
#endif
#ifdef SYS_futex
    CONST("SYS_futex", SYS_futex);
#else
    UNDEFINED("SYS_futex");
#endif
#ifdef SYS_getdents64
    CONST("SYS_getdents64", SYS_getdents64);
#else
    UNDEFINED("SYS_getdents64");
#endif
#ifdef SYS_io_uring_enter
    CONST("SYS_io_uring_enter", SYS_io_uring_enter);
#else
    UNDEFINED("SYS_io_uring_enter");
#endif
#ifdef SYS_io_uring_register
    CONST("SYS_io_uring_register", SYS_io_uring_register);
#else
    UNDEFINED("SYS_io_uring_register");
#endif
#ifdef SYS_io_uring_setup
    CONST("SYS_io_uring_setup", SYS_io_uring_setup);
#else
    UNDEFINED("SYS_io_uring_setup");
#endif
#ifdef SYS_perf_event_open
    CONST("SYS_perf_event_open", SYS_perf_event_open);
#else
    UNDEFINED("SYS_perf_event_open");
#endif
#ifdef SYS_pidfd_open
    CONST("SYS_pidfd_open", SYS_pidfd_open);
#else
    UNDEFINED("SYS_pidfd_open");
#endif
#ifdef SYS_pidfd_send_signal
    CONST("SYS_pidfd_send_signal", SYS_pidfd_send_signal);
#else
    UNDEFINED("SYS_pidfd_send_signal");
#endif
#ifdef SYS_renameat2
    CONST("SYS_renameat2", SYS_renameat2);
#else
    UNDEFINED("SYS_renameat2");
#endif
#ifdef SYS_statx
    CONST("SYS_statx", SYS_statx);
#else
    UNDEFINED("SYS_statx");
#endif
#ifdef S_IFCHR
    CONST("S_IFCHR", S_IFCHR);
#else
    UNDEFINED("S_IFCHR");
#endif
#ifdef S_IFDIR
    CONST("S_IFDIR", S_IFDIR);
#else
    UNDEFINED("S_IFDIR");
#endif
#ifdef S_IFLNK
    CONST("S_IFLNK", S_IFLNK);
#else
    UNDEFINED("S_IFLNK");
#endif
#ifdef S_IFMT
    CONST("S_IFMT", S_IFMT);
#else
    UNDEFINED("S_IFMT");
#endif
#ifdef S_IFREG
    CONST("S_IFREG", S_IFREG);
#else
    UNDEFINED("S_IFREG");
#endif
#if defined(S_IRUSR) && defined(S_IWUSR) && defined(S_IRGRP) && defined(S_IROTH)
    CONST("S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH", S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
#else
    UNDEFINED("S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH");
#endif
#ifdef TCGETS
    CONST("TCGETS", TCGETS);
#else
    UNDEFINED("TCGETS");
#endif
#ifdef TCIFLUSH
    CONST("TCIFLUSH", TCIFLUSH);
#else
    UNDEFINED("TCIFLUSH");
#endif
#ifdef TCPS_LISTEN
    CONST("TCPS_LISTEN", TCPS_LISTEN);
#else
    UNDEFINED("TCPS_LISTEN");
#endif
#ifdef TCP_CONNECTION_INFO
    CONST("TCP_CONNECTION_INFO", TCP_CONNECTION_INFO);
#else
    UNDEFINED("TCP_CONNECTION_INFO");
#endif
#ifdef TCP_CORK
    CONST("TCP_CORK", TCP_CORK);
#else
    UNDEFINED("TCP_CORK");
#endif
#ifdef TCP_DEFER_ACCEPT
    CONST("TCP_DEFER_ACCEPT", TCP_DEFER_ACCEPT);
#else
    UNDEFINED("TCP_DEFER_ACCEPT");
#endif
#ifdef TCP_FASTOPEN
    CONST("TCP_FASTOPEN", TCP_FASTOPEN);
#else
    UNDEFINED("TCP_FASTOPEN");
#endif
#ifdef TCP_INFO
    CONST("TCP_INFO", TCP_INFO);
#else
    UNDEFINED("TCP_INFO");
#endif
#ifdef TCP_NODELAY
    CONST("TCP_NODELAY", TCP_NODELAY);
#else
    UNDEFINED("TCP_NODELAY");
#endif
#ifdef TCP_NOPUSH
    CONST("TCP_NOPUSH", TCP_NOPUSH);
#else
    UNDEFINED("TCP_NOPUSH");
#endif
#ifdef TCP_NOTSENT_LOWAT
    CONST("TCP_NOTSENT_LOWAT", TCP_NOTSENT_LOWAT);
#else
    UNDEFINED("TCP_NOTSENT_LOWAT");
#endif
#ifdef TCP_QUICKACK
    CONST("TCP_QUICKACK", TCP_QUICKACK);
#else
    UNDEFINED("TCP_QUICKACK");
#endif
#ifdef TCP_ULP
    CONST("TCP_ULP", TCP_ULP);
#else
    UNDEFINED("TCP_ULP");
#endif
#ifdef TCSADRAIN
    CONST("TCSADRAIN", TCSADRAIN);
#else
    UNDEFINED("TCSADRAIN");
#endif
#ifdef TCSAFLUSH
    CONST("TCSAFLUSH", TCSAFLUSH);
#else
    UNDEFINED("TCSAFLUSH");
#endif
#ifdef TCSANOW
    CONST("TCSANOW", TCSANOW);
#else
    UNDEFINED("TCSANOW");
#endif
#ifdef TCSETSF
    CONST("TCSETSF", TCSETSF);
#else
    UNDEFINED("TCSETSF");
#endif
#ifdef TIOCGPTN
    CONST("TIOCGPTN", TIOCGPTN);
#else
    UNDEFINED("TIOCGPTN");
#endif
#ifdef TIOCGWINSZ
    CONST("TIOCGWINSZ", TIOCGWINSZ);
#else
    UNDEFINED("TIOCGWINSZ");
#endif
#ifdef TIOCOUTQ
    CONST("TIOCOUTQ", TIOCOUTQ);
#else
    UNDEFINED("TIOCOUTQ");
#endif
#ifdef TLS_1_3_VERSION
    CONST("TLS_1_3_VERSION", TLS_1_3_VERSION);
#else
    UNDEFINED("TLS_1_3_VERSION");
#endif
#ifdef TLS_GET_RECORD_TYPE
    CONST("TLS_GET_RECORD_TYPE", TLS_GET_RECORD_TYPE);
#else
    UNDEFINED("TLS_GET_RECORD_TYPE");
#endif
#ifdef TLS_RX
    CONST("TLS_RX", TLS_RX);
#else
    UNDEFINED("TLS_RX");
#endif
#ifdef TLS_SET_RECORD_TYPE
    CONST("TLS_SET_RECORD_TYPE", TLS_SET_RECORD_TYPE);
#else
    UNDEFINED("TLS_SET_RECORD_TYPE");
#endif
#ifdef TLS_TX
    CONST("TLS_TX", TLS_TX);
#else
    UNDEFINED("TLS_TX");
#endif
#ifdef TRACEFS_MAGIC
    CONST("TRACEFS_MAGIC", TRACEFS_MAGIC);
#else
    UNDEFINED("TRACEFS_MAGIC");
#endif
#ifdef UDP_GRO
    CONST("UDP_GRO", UDP_GRO);
#else
    UNDEFINED("UDP_GRO");
#endif
#ifdef UDP_SEGMENT
    CONST("UDP_SEGMENT", UDP_SEGMENT);
#else
    UNDEFINED("UDP_SEGMENT");
#endif
#if defined(UL_COMPARE_AND_WAIT) && defined(ULF_NO_ERRNO)
    CONST("UL_COMPARE_AND_WAIT | ULF_NO_ERRNO", UL_COMPARE_AND_WAIT | ULF_NO_ERRNO);
#else
    UNDEFINED("UL_COMPARE_AND_WAIT | ULF_NO_ERRNO");
#endif
#ifdef UMTX_OP_WAIT_UINT_PRIVATE
    CONST("UMTX_OP_WAIT_UINT_PRIVATE", UMTX_OP_WAIT_UINT_PRIVATE);
#else
    UNDEFINED("UMTX_OP_WAIT_UINT_PRIVATE");
#endif
#ifdef UMTX_OP_WAKE_PRIVATE
    CONST("UMTX_OP_WAKE_PRIVATE", UMTX_OP_WAKE_PRIVATE);
#else
    UNDEFINED("UMTX_OP_WAKE_PRIVATE");
#endif
#ifdef UTIME_NOW
    CONST("UTIME_NOW", UTIME_NOW);
#else
    UNDEFINED("UTIME_NOW");
#endif
#ifdef UTIME_OMIT
    CONST("UTIME_OMIT", UTIME_OMIT);
#else
    UNDEFINED("UTIME_OMIT");
#endif
#ifdef VMIN
    CONST("VMIN", VMIN);
#else
    UNDEFINED("VMIN");
#endif
#ifdef VTIME
    CONST("VTIME", VTIME);
#else
    UNDEFINED("VTIME");
#endif
#ifdef WEXITED
    CONST("WEXITED", WEXITED);
#else
    UNDEFINED("WEXITED");
#endif
#ifdef WEXITSTATUS
    CONST("WEXITSTATUS(0x5a00)", WEXITSTATUS(0x5a00));
#else
    UNDEFINED("WEXITSTATUS(0x5a00)");
#endif
#ifdef WIFSTOPPED
    CONST("WIFSTOPPED(0x137f)", WIFSTOPPED(0x137f));
#else
    UNDEFINED("WIFSTOPPED(0x137f)");
#endif
#ifdef WNOHANG
    CONST("WNOHANG", WNOHANG);
#else
    UNDEFINED("WNOHANG");
#endif
#ifdef WNOWAIT
    CONST("WNOWAIT", WNOWAIT);
#else
    UNDEFINED("WNOWAIT");
#endif
#ifdef WTERMSIG
    CONST("WTERMSIG(0x89)", WTERMSIG(0x89));
#else
    UNDEFINED("WTERMSIG(0x89)");
#endif
#ifdef X_OK
    CONST("X_OK", X_OK);
#else
    UNDEFINED("X_OK");
#endif
#ifdef _SC_NPROCESSORS_ONLN
    CONST("_SC_NPROCESSORS_ONLN", _SC_NPROCESSORS_ONLN);
#else
    UNDEFINED("_SC_NPROCESSORS_ONLN");
#endif
#ifdef _SC_PAGESIZE
    CONST("_SC_PAGESIZE", _SC_PAGESIZE);
#else
    UNDEFINED("_SC_PAGESIZE");
#endif
#ifdef _SC_PHYS_PAGES
    CONST("_SC_PHYS_PAGES", _SC_PHYS_PAGES);
#else
    UNDEFINED("_SC_PHYS_PAGES");
#endif
#ifdef __FreeBSD__
    CONST("sizeof(sun_path)-1", sizeof(((struct sockaddr_un *)0)->sun_path) - 1);
#else
    UNDEFINED("sizeof(sun_path)-1");
#endif
}

static void
layouts(void)
{
    SIZE(Dl_info);
    FIELD(Dl_info, dli_fbase);
    FIELD(Dl_info, dli_fname);
    FIELD(Dl_info, dli_saddr);
    FIELD(Dl_info, dli_sname);

    SIZE(Elf64_Dyn);

    SIZE(Elf64_Phdr);

    SIZE(cpu_set_t);

    SIZE(eventfd_t);

    SIZE(int);

    SIZE(jmp_buf);

    SIZE(mcontext_t);
    FIELD(mcontext_t, mc_rbp);
    FIELD(mcontext_t, mc_rip);
    FIELD(mcontext_t, mc_rsp);

    SIZE(mode_t);

    SIZE(nfds_t);

    SIZE(off_t);

    SIZE(pid_t);

    SIZE(posix_spawn_file_actions_t);

    SIZE(posix_spawnattr_t);

    SIZE(pthread_attr_t);

    SIZE(pthread_key_t);

    SIZE(pthread_t);

    SIZE(siginfo_t);
    FIELD(siginfo_t, si_addr);
    FIELD(siginfo_t, si_code);
    FIELD(siginfo_t, si_errno);
    FIELD(siginfo_t, si_pid);
    FIELD(siginfo_t, si_signo);
    FIELD(siginfo_t, si_status);

    SIZE(sigset_t);

    SIZE(socklen_t);

    SIZE(stack_t);
    FIELD(stack_t, ss_flags);
    FIELD(stack_t, ss_size);
    FIELD(stack_t, ss_sp);

    SIZE(struct addrinfo);
    FIELD(struct addrinfo, ai_addr);
    FIELD(struct addrinfo, ai_addrlen);
    FIELD(struct addrinfo, ai_canonname);
    FIELD(struct addrinfo, ai_family);
    FIELD(struct addrinfo, ai_flags);
    FIELD(struct addrinfo, ai_next);
    FIELD(struct addrinfo, ai_protocol);
    FIELD(struct addrinfo, ai_socktype);

    SIZE(struct cmsghdr);
    FIELD(struct cmsghdr, cmsg_len);
    FIELD(struct cmsghdr, cmsg_level);
    FIELD(struct cmsghdr, cmsg_type);

    SIZE(struct dirent);
    FIELD(struct dirent, d_fileno);
    FIELD(struct dirent, d_name);
    FIELD(struct dirent, d_namlen);
    FIELD(struct dirent, d_off);
    FIELD(struct dirent, d_reclen);
    FIELD(struct dirent, d_type);

    SIZE(struct flock);
    FIELD(struct flock, l_len);
    FIELD(struct flock, l_pid);
    FIELD(struct flock, l_start);
    FIELD(struct flock, l_sysid);
    FIELD(struct flock, l_type);
    FIELD(struct flock, l_whence);

    SIZE(struct ifaddrs);
    FIELD(struct ifaddrs, ifa_addr);
    FIELD(struct ifaddrs, ifa_flags);
    FIELD(struct ifaddrs, ifa_next);

    SIZE(struct iovec);
    FIELD(struct iovec, iov_base);
    FIELD(struct iovec, iov_len);

    SIZE(struct ip_mreq);
    FIELD(struct ip_mreq, imr_interface);
    FIELD(struct ip_mreq, imr_multiaddr);

    SIZE(struct kevent);
    FIELD(struct kevent, data);
    FIELD(struct kevent, ext);
    FIELD(struct kevent, fflags);
    FIELD(struct kevent, filter);
    FIELD(struct kevent, flags);
    FIELD(struct kevent, ident);
    FIELD(struct kevent, udata);

    SIZE(struct link_map);
    FIELD(struct link_map, l_addr);
    FIELD(struct link_map, l_base);
    FIELD(struct link_map, l_ld);
    FIELD(struct link_map, l_name);
    FIELD(struct link_map, l_next);
    FIELD(struct link_map, l_prev);

    SIZE(struct msghdr);
    FIELD(struct msghdr, msg_control);
    FIELD(struct msghdr, msg_controllen);
    FIELD(struct msghdr, msg_flags);
    FIELD(struct msghdr, msg_iov);
    FIELD(struct msghdr, msg_iovlen);
    FIELD(struct msghdr, msg_name);
    FIELD(struct msghdr, msg_namelen);

    SIZE(struct pollfd);
    FIELD(struct pollfd, events);
    FIELD(struct pollfd, fd);
    FIELD(struct pollfd, revents);

    SIZE(struct rlimit);
    FIELD(struct rlimit, rlim_cur);
    FIELD(struct rlimit, rlim_max);

    SIZE(struct rusage);
    FIELD(struct rusage, ru_majflt);
    FIELD(struct rusage, ru_nivcsw);
    FIELD(struct rusage, ru_nvcsw);
    FIELD(struct rusage, ru_stime);
    FIELD(struct rusage, ru_utime);

    SIZE(struct sigaction);
    FIELD(struct sigaction, sa_flags);
    FIELD(struct sigaction, sa_handler);
    FIELD(struct sigaction, sa_mask);
    FIELD(struct sigaction, sa_sigaction);

    SIZE(struct sockaddr);
    FIELD(struct sockaddr, sa_data);
    FIELD(struct sockaddr, sa_family);
    FIELD(struct sockaddr, sa_len);

    SIZE(struct sockaddr_in);
    FIELD(struct sockaddr_in, sin_addr);
    FIELD(struct sockaddr_in, sin_family);
    FIELD(struct sockaddr_in, sin_len);
    FIELD(struct sockaddr_in, sin_port);
    FIELD(struct sockaddr_in, sin_zero);

    SIZE(struct sockaddr_in6);
    FIELD(struct sockaddr_in6, sin6_addr);
    FIELD(struct sockaddr_in6, sin6_family);
    FIELD(struct sockaddr_in6, sin6_flowinfo);
    FIELD(struct sockaddr_in6, sin6_len);
    FIELD(struct sockaddr_in6, sin6_port);
    FIELD(struct sockaddr_in6, sin6_scope_id);

    SIZE(struct sockaddr_storage);
    FIELD(struct sockaddr_storage, ss_family);
    FIELD(struct sockaddr_storage, ss_len);

    SIZE(struct sockaddr_un);
    FIELD(struct sockaddr_un, sun_family);
    FIELD(struct sockaddr_un, sun_len);
    FIELD(struct sockaddr_un, sun_path);

    SIZE(struct stat);
    FIELD(struct stat, st_atim);
    FIELD(struct stat, st_birthtim);
    FIELD(struct stat, st_blocks);
    FIELD(struct stat, st_ctim);
    FIELD(struct stat, st_dev);
    FIELD(struct stat, st_flags);
    FIELD(struct stat, st_gid);
    FIELD(struct stat, st_ino);
    FIELD(struct stat, st_mode);
    FIELD(struct stat, st_mtim);
    FIELD(struct stat, st_nlink);
    FIELD(struct stat, st_rdev);
    FIELD(struct stat, st_size);
    FIELD(struct stat, st_uid);

    SIZE(struct statfs);
    FIELD(struct statfs, f_type);

    SIZE(struct tcp_info);
    FIELD(struct tcp_info, tcpi_state);

    SIZE(struct termios);
    FIELD(struct termios, c_cc);
    FIELD(struct termios, c_cflag);
    FIELD(struct termios, c_iflag);
    FIELD(struct termios, c_ispeed);
    FIELD(struct termios, c_lflag);
    FIELD(struct termios, c_oflag);
    FIELD(struct termios, c_ospeed);

    SIZE(struct timespec);
    FIELD(struct timespec, tv_nsec);
    FIELD(struct timespec, tv_sec);

    SIZE(struct timeval);
    FIELD(struct timeval, tv_sec);
    FIELD(struct timeval, tv_usec);

    SIZE(struct tm);
    FIELD(struct tm, tm_gmtoff);
    FIELD(struct tm, tm_zone);

    SIZE(struct utsname);
    FIELD(struct utsname, machine);
    FIELD(struct utsname, nodename);
    FIELD(struct utsname, release);
    FIELD(struct utsname, sysname);
    FIELD(struct utsname, version);

    SIZE(struct winsize);
    FIELD(struct winsize, ws_col);
    FIELD(struct winsize, ws_row);
    FIELD(struct winsize, ws_xpixel);
    FIELD(struct winsize, ws_ypixel);

    SIZE(ucontext_t);
    FIELD(ucontext_t, uc_mcontext);

}

static const char *const symbols[] = {
    "_Block_copy",
    "_Block_release",
    "_NSGetEnviron",
    "_NSGetExecutablePath",
    "__errno",
    "__errno_location",
    "__error",
    "__getdirentries64",
    "__libc_single_threaded",
    "__libc_start_main",
    "__objc_personality_v0",
    "__p__environ",
    "__ulock_wait",
    "__ulock_wake",
    "_aligned_free",
    "_aligned_malloc",
    "_dup2",
    "_errno",
    "_exit",
    "_longjmp",
    "_setjmp",
    "_setjmpex",
    "_setmode",
    "_umtx_op",
    "accept",
    "accept4",
    "alarm",
    "atexit",
    "backtrace",
    "bind",
    "calloc",
    "cfgetispeed",
    "cfgetospeed",
    "cfmakeraw",
    "chdir",
    "clearenv",
    "clock_gettime",
    "clock_gettime_nsec_np",
    "close",
    "connect",
    "copy_file_range",
    "dispatch_queue_create",
    "dispatch_release",
    "dispatch_sync_f",
    "dladdr",
    "dlclose",
    "dlinfo",
    "dlopen",
    "dlsym",
    "dprintf",
    "dup2",
    "dup3",
    "elf_aux_info",
    "environ",
    "epoll_create1",
    "epoll_ctl",
    "epoll_wait",
    "eventfd",
    "execv",
    "execve",
    "faccessat",
    "fchmod",
    "fclonefileat",
    "fclose",
    "fcntl",
    "fdatasync",
    "fdlopen",
    "fexecve",
    "fflush",
    "flock",
    "fopen",
    "fork",
    "fprintf",
    "free",
    "freeaddrinfo",
    "freeifaddrs",
    "fstat",
    "fstatat",
    "fstatfs",
    "fsync",
    "ftruncate",
    "futimens",
    "getaddrinfo",
    "getauxval",
    "getcwd",
    "getdents",
    "getdents64",
    "getdirentries",
    "getegid",
    "getentropy",
    "getenv",
    "geteuid",
    "getifaddrs",
    "getloadavg",
    "getpagesize",
    "getpeereid",
    "getpeername",
    "getpgid",
    "getpid",
    "getppid",
    "getrlimit",
    "getrusage",
    "getsid",
    "getsockname",
    "getsockopt",
    "inotify_add_watch",
    "inotify_init1",
    "inotify_rm_watch",
    "ioctl",
    "isatty",
    "issetugid",
    "kevent",
    "kevent64",
    "kill",
    "kqueue",
    "link",
    "linkat",
    "listen",
    "localtime_r",
    "longjmp",
    "lseek",
    "lstat",
    "madvise",
    "main",
    "malloc",
    "malloc_trim",
    "malloc_zone_pressure_relief",
    "mallopt",
    "memchr",
    "memcmp",
    "memcpy",
    "memfd_create",
    "memmove",
    "memset",
    "mkdir",
    "mkdirat",
    "mmap",
    "mprotect",
    "munmap",
    "nanosleep",
    "objc_autoreleasePoolPop",
    "objc_autoreleasePoolPush",
    "objc_begin_catch",
    "objc_end_catch",
    "objc_msgSend",
    "objc_release",
    "objc_retain",
    "open",
    "openat",
    "os_sync_wait_on_address",
    "pipe",
    "pipe2",
    "poll",
    "posix_fadvise",
    "posix_fallocate",
    "posix_memalign",
    "posix_spawn_file_actions_addchdir_np",
    "posix_spawn_file_actions_adddup2",
    "posix_spawn_file_actions_addopen",
    "posix_spawn_file_actions_destroy",
    "posix_spawn_file_actions_init",
    "posix_spawnattr_destroy",
    "posix_spawnattr_init",
    "posix_spawnattr_setflags",
    "posix_spawnattr_setpgroup",
    "posix_spawnattr_setsigdefault",
    "posix_spawnattr_setsigmask",
    "posix_spawnp",
    "ppoll",
    "prctl",
    "pread",
    "printf",
    "proc_pid_rusage",
    "pthread_atfork",
    "pthread_attr_destroy",
    "pthread_attr_init",
    "pthread_attr_set_qos_class_np",
    "pthread_attr_setguardsize",
    "pthread_attr_setstacksize",
    "pthread_create",
    "pthread_detach",
    "pthread_getspecific",
    "pthread_is_threaded_np",
    "pthread_jit_write_protect_np",
    "pthread_join",
    "pthread_key_create",
    "pthread_mutex_destroy",
    "pthread_mutex_init",
    "pthread_mutex_lock",
    "pthread_mutex_unlock",
    "pthread_self",
    "pthread_setspecific",
    "pthread_sigmask",
    "putchar",
    "pwrite",
    "raise",
    "read",
    "readlink",
    "readlinkat",
    "realloc",
    "recv",
    "recvfrom",
    "recvmsg",
    "rename",
    "renameat",
    "renamex_np",
    "rmdir",
    "sched_getaffinity",
    "sched_yield",
    "select",
    "send",
    "sendfile",
    "sendmsg",
    "sendto",
    "setenv",
    "setpgid",
    "setrlimit",
    "setsockopt",
    "shutdown",
    "sigaction",
    "sigaltstack",
    "signal",
    "signalfd",
    "sigpending",
    "sigprocmask",
    "sigtimedwait",
    "sigwait",
    "snprintf",
    "socket",
    "socketpair",
    "stat",
    "strcmp",
    "strlen",
    "strtod",
    "strtoll",
    "strtoull",
    "symlinkat",
    "sys_icache_invalidate",
    "syscall",
    "sysconf",
    "sysctl",
    "sysctlbyname",
    "tcflush",
    "tcgetattr",
    "tcsetattr",
    "uname",
    "unlink",
    "unlinkat",
    "unsetenv",
    "usleep",
    "utimensat",
    "wait4",
    "waitid",
    "waitpid",
    "write",
    "writev",
};

int
main(void)
{
    constants();
    layouts();
    for (size_t i = 0; i < sizeof(symbols) / sizeof(symbols[0]); ++i) {
        dlerror();
        (void)dlsym(RTLD_DEFAULT, symbols[i]);
        printf("sym\t%s\t%s\n", symbols[i],
            dlerror() == NULL ? "present" : "missing");
    }
    return ferror(stdout) ? 1 : 0;
}
