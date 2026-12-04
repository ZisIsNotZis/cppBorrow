# Completion record

Accepted on 2026-12-04: a public, single-header C++ experiment with a runnable example that demonstrates non-owning borrowing, copying the sample resource into a separate object, transferring ownership, and leaving the source empty. This is not a general-purpose borrow checker.

## Reproduce the accepted result

Get the source from the [pinned public checkout](https://github.com/ZisIsNotZis/cppBorrow/tree/3ccc9f1f0a87695790b481d14cc1c98f7f4c7f5a) (or its [source ZIP](https://github.com/ZisIsNotZis/cppBorrow/archive/3ccc9f1f0a87695790b481d14cc1c98f7f4c7f5a.zip)). Save the C++ block from the [pinned README](https://github.com/ZisIsNotZis/cppBorrow/blob/3ccc9f1f0a87695790b481d14cc1c98f7f4c7f5a/README.md#usage) as `example.cpp` next to `borrow.hpp`. The example and the header are unchanged in this documentation update.

From a fresh anonymous checkout, the example was accepted with this result:

```console
$ g++ -std=c++17 example.cpp -o example
$ ./example
42 7
```

On the same accepted revision, `sh check.sh` and `STD=c++11 sh check.sh` passed with GCC 15.3.0. The [focused checks](https://github.com/ZisIsNotZis/cppBorrow/blob/3ccc9f1f0a87695790b481d14cc1c98f7f4c7f5a/check.sh) verify that `.move()` on a non-owning view is rejected at compile time. The examples that outlive their pointee were only compiled, never executed. Other compilers and arbitrary `T` types were not verified.

## Caller responsibilities

A view does not keep the pointee alive. The caller must keep an owner alive for as long as any view or reference is used; after an ownership transfer, that responsibility rests with the receiving owner. Empty owners are safe to destroy, but dereferencing, borrowing, or copying from one requires a live pointee and is not checked. See [Contract and limits](README.md#contract-and-limits).
