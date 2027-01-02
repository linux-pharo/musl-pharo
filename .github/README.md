# musl-pharo

The C library [musl](https://musl.libc.org/), ported so that programs
linked with it run as [Pharo](https://pharo.org/) methods, on
[Linux with the Pharo VM as its architecture](https://github.com/linux-pharo/linux-pharo).

This is not a new C library. The history is musl's own, from
[git.musl-libc.org](https://git.musl-libc.org/cgit/musl/) (musl has no
official repository on GitHub, so GitHub does not mark this one as a fork).

| Branch | What it is |
|---|---|
| `pharo` | upstream `master` plus the port |
| `master` | upstream, unchanged |

## What the port adds

New files, one line in `configure`, and one hook in `src/env/__init_tls.c`
for a program without program headers. Most of it is `arch/pharo`. There is no assembly: a system call and
the thread pointer are calls that the Pharo image answers.

Static programs run under the kernel: `printf`, signal handlers, `setjmp`
and `longjmp` (also out of a signal handler), `vfork` with `execve`, and
`posix_spawn`, `fork`, `float` and `double`, and POSIX threads with
thread-local variables and cancellation. The state is kept in the
[design page for user space](https://github.com/linux-pharo/linux-pharo/blob/main/docs/design/user-space.md).

## Building

musl is compiled to LLVM bitcode by an unpatched clang, and
[llvm2pharo](https://github.com/linux-pharo/llvm2pharo) turns the bitcode
of a program into methods. The scripts are in the
[entry repository](https://github.com/linux-pharo/linux-pharo) under
`tools/user`.

## License

MIT, like musl. See [COPYRIGHT](../COPYRIGHT).

Upstream's own readme is [README](../README). This project is not
affiliated with musl or with Pharo.
