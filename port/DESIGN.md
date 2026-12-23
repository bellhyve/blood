# Blood on FreeBSD: port design

Base: `v0.0.19` (`2d107f13`), branch `freebsd`. Never pushed. Target: `x86_64-unknown-freebsd`,
FreeBSD 15.1, amd64 only.

## Decisions

1. **FreeBSD is its own OS**, not a flavour of Linux or macOS. `std.os.Os.FreeBsd`, raw tag `4`,
   `@target(os: "freebsd")`, mask bit `16`.
2. On FreeBSD `std.os.linux()` and `std.os.macos()` are both **false**. So an untouched
   `if std.os.linux() { L } else { D }` takes the **Darwin** arm, which is wrong as often as right.
3. An untouched `target_os() >= 2`, `> 1` or `>= 3` treats FreeBSD (`4`) as Windows/WebAssembly, and
   `< 2`, `<= 1`, `< 3` excludes it from POSIX. All 237 of these need changing.
4. An untouched `@target(os: "linux", os: "macos")` op **does not exist** on FreeBSD. A call that
   survives pruning is a compile error, which is the good kind of failure.
5. libc calls only. No raw `syscall(2)`: FreeBSD has the function, but with different numbers.
6. Native primitives: `kqueue`/`kevent` (not Darwin's `kevent64`), `_umtx_op` for parking,
   `sysctl` for the executable path. No dependence on `/proc`, `epoll-shim` or Linux emulation.

## Bootstrap stages

The 0.0.19 seed does not know the word `freebsd`, and its compile-time evaluator rejects an `Os`
enum that does not have exactly four variants. So:

- **Stage A:** change `compiler/` only (new `LlvmTarget`, triple, mask word, tag, five-variant
  tolerance). `std` keeps four variants. Build on the Mac with the seed.
- **Stage B:** change `std/` (fifth variant, FreeBSD arms) and use of `@target(os: "freebsd")`.
  Build on the Mac with stage A.
- **Stage C:** stage B emits IR for `x86_64-unknown-freebsd`; the jail compiles and links it.
- **Stage D:** that compiler rebuilds itself in the jail.

## Milestones

1. Hello world runs on FreeBSD (stop and talk at 100k Opus output tokens).
2. The compiler runs on FreeBSD.
3. It rebuilds itself on FreeBSD.
4. Test suites, under a new budget.
