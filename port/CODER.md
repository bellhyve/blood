# Porting brief for coders

Goal: the Blood compiler itself (`blood.drive.main`) runs natively on FreeBSD 15.1 amd64. `hello` already does.
Read `port/DESIGN.md` for the decisions. You own a list of files and one git worktree; change nothing else.

## Facts
- `port/abi/probe.out`: constants, sizes, field offsets and symbols **measured on the jail**. Use these first.
- `port/abi/uses.tsv`: where Blood states each one (`kind name site linux macos os_checked`).
- [FreeBSD 15.1 source](https://cgit.freebsd.org/src/tree/?h=releng/15.1).
- `port/audit/out/sol/*.tsv` joined to `port/audit/sites.tsv` by id: a per-line audit. Line numbers are for the original tree.
- Never write a value from memory. If neither source has it, write a small C program and run it on the jail.

## Rules
- FreeBSD is its own OS. `std.os.linux()` and `std.os.macos()` are both false there.
- Replace ranges: `std.os.target_os() >= 2u8` becomes `!(std.os.target() is .Linux | .MacOs | .FreeBsd)`, `< 2u8` becomes
  `std.os.target() is .Linux | .MacOs | .FreeBsd` (parenthesised beside `&&`/`||`). Beware local copies such as `let os = std.os.target_os()`.
- `@target(os: "linux", os: "macos")` gains `os: "freebsd"` only if the C signature and struct layout match. Otherwise add a
  separate op bound with `@target(os: "freebsd")`.
- A branch that guards a `@target` op must test `std.os.target() is .FreeBsd` directly, or the pruner keeps it and the build
  refuses. Do not use the `std.os.freebsd()` helper there.
- A buffer a FreeBSD call writes must be at least FreeBSD's size. This matters more than anything else here.
- No Linux emulation, no raw `syscall(2)`, no `/proc`. Features listed OFF in the audit take their existing unsupported path.
- Smallest change that works. Match the surrounding style and comment density. Do not touch Linux, macOS or Windows behaviour.
- Update tests that encode what you changed (layout sizes, exhaustive lists). Do not weaken a test.
- Do not edit generated files by hand if a generator in the tree writes them; say so in your report instead.

## Checking
- Use a separate build database for each worktree.
- Run `blood check`, and build and run the affected code on FreeBSD 15.1 amd64.
- Run `tools/k2-stage2.sh STAGE1_BINARY WORK_DIR` for changes affecting the compiler self-build.

Report: what works on the jail (what you ran and saw), what is unported and why, and anything another owner must change.
