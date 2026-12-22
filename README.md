# C++20 Function Multi-Versioning

A C++20 library and framework for selecting among multiple implementations of a
function at runtime using user-defined predicates.

## Overview

Function multi-versioning lets a program provide several implementations of the
same operation and choose the best one for the current environment. A predicate
can represent any selection criterion the application needs, such as available
CPU features, operating-system capabilities, hardware characteristics, or
application-specific state.

The framework is intended to evaluate selection predicates once, select an
implementation, and reuse that selection for subsequent calls. This keeps
predicate evaluation out of the hot path.

## Design goals

- **C++20:** use standard C++20 facilities for the portable interface.
- **User-defined predicates:** allow applications to define the conditions
  under which an implementation is eligible.
- **Multiple implementations:** associate alternate implementations with a
  common operation.
- **Resolve once:** choose an implementation at runtime and reuse the result.
- **Portable foundation:** keep the core design usable across C++20 platforms,
  with platform-specific optimizations where available.

## Runtime cost

Predicates need to be evaluated at least once to make a runtime choice. This
framework aims to avoid evaluating them again on every call by resolving the
choice once and reusing it.

The exact cost of invoking the selected implementation depends on the dispatch
mechanism and platform. For example, a portable implementation that stores a
function pointer may still incur an indirect call. Consequently, “no runtime
cost” refers to avoiding repeated predicate checks; it does not promise that
every backend has zero dispatch overhead.

## Status

The project is under development. API details, build instructions, supported
platforms, and usage examples will be documented as the implementation is
added.
