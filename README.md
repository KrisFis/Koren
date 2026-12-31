# Koren

**A header-only foundational C++ library** - my personal alternative to the STL, inspired by Unreal Engine's architecture but written in pure C++ from scratch.

Started as a learning exercise in implementing STL-like containers and types. It has since grown into a generic foundation library I use across my own projects.

> **Note:** Still a work in progress. Some types currently typedef from `std::` as placeholders - these are intended to be replaced with custom implementations over time.

---

## Requirements

Koren requires **C++20 or later**. Use `-std=c++20` with GCC or Clang, or `/std:c++20` with MSVC.

Add `include/` to your project's include path and define exactly one build mode, either `KOR_BUILD_DEBUG=1` or `KOR_BUILD_RELEASE=1`.

---

## Quick Start

Save this example as `main.cpp` alongside the `Koren/` directory. It adds a fourth element to a dynamic array and returns zero on success.

```cpp
#include "Kor/Kor.h"

int main()
{
    Kor::TArray<Kor::int32> values = { 1, 2, 3 };
    values.Add(4);

    return values.GetNum() == 4 ? 0 : 1;
}
```

For CMake, place this `CMakeLists.txt` next to `main.cpp`. This example uses Koren's Release mode for all configurations except Debug.

```cmake
cmake_minimum_required(VERSION 3.22)
project(KorenExample LANGUAGES CXX)

add_executable(example main.cpp)
target_compile_features(example PRIVATE cxx_std_20)
target_include_directories(example PRIVATE Koren/include)
target_compile_definitions(example PRIVATE
    $<IF:$<CONFIG:Debug>,KOR_BUILD_DEBUG=1,KOR_BUILD_RELEASE=1>
)
```

Build the example from that directory with `cmake -S . -B build` followed by `cmake --build build`.

---

## Configuration

Set these macros to `0` or `1` before including any Koren header. Use the same settings across all translation units in your program. See [Build.h](include/Kor/Core/Build.h) for the defaults.

| Macro | Default | Effect when enabled |
|:------|:--------|:--------------------|
| `KOR_USE_UNICODE` | `1` on Windows, `0` elsewhere | Use wide characters for `tchar` and `KOR_TEXT`. |
| `KOR_USE_ASSERT` | `1` | Enable runtime assertion diagnostics. |
| `KOR_ALLOW_STATIC_TESTS` | `1` | Include compile-time tests using `static_assert`. |
| `KOR_DEFAULT_WARNING_SUPPRESS` | `1` | Apply the platform's default warning suppressions. |
| `KOR_USE_NAMESPACE` | `1` | Place library declarations in the `Kor` namespace. |

---

## Namespace

By default, Koren declares its types in the `Kor` namespace. The name comes from *Koren* - Czech for *root*. If you set `KOR_USE_NAMESPACE=0`, the types live in the global namespace and you can omit `Kor::` from the examples.

```cpp
#include "Kor/Kor.h"

Kor::TArray<Kor::int32> myArray;
Kor::CString myStr = KOR_TEXT("Hello World!");
```

---

## Naming Conventions

| Prefix or suffix | Meaning | Example |
|:-----------------|:--------|:--------|
| `T` | Type template | `TArray` |
| `S` | Non-template struct or alias of a struct | `SMemoryOps`, `SStringOps` |
| `C` | Non-template class or alias of a class | `CArchive`, `CString` |
| `E` | Enumeration | `ESearchCase` |
| `KOR_` | Preprocessor macro | `KOR_ASSERT` |
| `_V` | Variable template | `IsTArray_V` |
| `_C` | C++20 concept | `IsAllocator_C` |

---

## Platform Support

| **Platform** | **Tested** | **Macro**              |
|:-------------|:----------:|:-----------------------|
| Windows      |    YES     | `KOR_PLATFORM_WINDOWS` |
| Linux        |    YES     | `KOR_PLATFORM_LINUX`   |
| Apple        |    YES     | `KOR_PLATFORM_APPLE`   |
| Unix         |    YES     | `KOR_PLATFORM_UNIX`    |

| **Architecture** | **Tested** | **Macro**             |
|:-----------------|:----------:|:----------------------|
| 64-bit           |    YES     | `KOR_ARCHITECTURE_64` |
| 32-bit           |     NO     | `KOR_ARCHITECTURE_32` |

| **Compiler** | **Tested** | **Macro**            |
|:-------------|:----------:|:--------------------|
| MSVC         |    YES     | `KOR_COMPILER_MSVC`  |
| Clang        |    YES     | `KOR_COMPILER_CLANG` |
| GCC          |    YES     | `KOR_COMPILER_GCC`   |

---

## Libraries

| Module         | Description                                                                                                                                                                            |
|----------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| **Archive**    | Polymorphic serialization streams (`CArchive` etc.) unifying binary/string I/O behind a common read/write interface, with `<<`/`>>` operators for streaming primitives and containers. |
| **Container**  | Core data structures (`TArray`, `TQueue`, etc.) with allocator-aware storage and STL-like mutation/iteration APIs.                                                                     |
| **IO**         | Low-level input/output primitives. Currently minimal; may eventually merge with Archive under a unified serialization/streaming module.                                                |
| **Math**       | Scalar and vector math operations (`SMathOps`, etc.).                                                                                                                                  |
| **Memory**     | Memory management primitives, smart pointers (`TSharedPtr`, `TSharedClass`), typed memory operations (`SMemoryOps`), and platform allocation.                                          |
| **String**     | Unicode-aware string types and operations (`TString`, `TStringView`, `SStringOps`, `SCharOps`).                                                                                        |
| **TypeTrait**  | Compile-time type introspection and metaprogramming traits.                                                                                                                            |
| **Utility**    | General-purpose helpers, forwarding (`Forward`/`Move`), invocation (`Kor::Invoke`), assertions, and dispatch utilities like `IsValid`.                                                 |

---

## Features

| **Description**                | **Example**                                                                          |
|:-------------------------------|:-------------------------------------------------------------------------------------|
| STL-like containers            | `TArray`, `TSharedPtr`                                                               |
| Lightweight math library       | `SMathOps::Abs`, `SMathOps::Lerp`                                                    |
| Human-readable build macros    | `KOR_BUILD_RELEASE`, `KOR_PLATFORM_WINDOWS`                                          |
| Extra utility types            | `TSharedClass`, `IsValid`                                                            |
| Object-oriented string helpers | `CString::Split`                                                                     |
| Character encoding             | `KOR_TEXT("myText")`, `KTEXT("myText")`                                              |
| Runtime assertions             | `KOR_ASSERT`, `KOR_EXPECT`, `KOR_ASSERT_DEBUG`, `KOR_EXPECT_DEBUG`                 |
| Type Traits Generators         | `KOR_DEFINE_HAS_GLOBAL_METHOD_TRAIT(THasGetNum, GetNum); THasGetNum<SMyType>::Value` |

---

## Text Literals

`KOR_TEXT` and its alias `KTEXT` produce wide string literals when `KOR_USE_UNICODE` is enabled and narrow string literals otherwise. By default, Koren enables this setting on Windows only.

```cpp
const Kor::tchar* a = KOR_TEXT("Hello");
const Kor::tchar* b = KTEXT("Hello");
```
 
---

## Assertions

Koren enables runtime assertion diagnostics by default in both Debug and Release. Set `KOR_USE_ASSERT=0` to disable diagnostics for all four macros.

| Macro | Diagnostics when enabled | Use for |
|:------|:-------------------------|:--------|
| `KOR_ASSERT` | Fatal in Debug and Release | Cheap preconditions that must hold, such as a valid index or a non-null allocation result before use. |
| `KOR_ASSERT_DEBUG` | Fatal in Debug only | Expensive validation, redundant internal invariants, or hot paths with preconditions established by the caller. |
| `KOR_EXPECT` | Breaks on the first failure at the call site in Debug and Release | Unexpected failures with a recovery path and a reason to diagnose them in Release. |
| `KOR_EXPECT_DEBUG` | Breaks on the first failure at the call site in Debug only | The same recovery in every build with diagnostics limited to Debug. |

Both `ASSERT` forms skip their expressions when their diagnostics are disabled. Keep required work outside their predicates. Both `EXPECT` forms always evaluate their expressions and return a Boolean result for the caller’s recovery path. Use ordinary control flow for routine failures. Branch hints favor success, and enabled checks still evaluate their predicates.

```cpp
KOR_ASSERT(ptr != nullptr);
KOR_ASSERT_DEBUG(ValidateTree(root)); // Optional, expensive invariant check.

if (KOR_EXPECT_DEBUG(index < size))
{
    arr[index] = value;
}
```

---

## Allocators

The `IsAllocator_C` concept requires `Allocate` to take an integral count and return a pointer, and `Deallocate` to accept that pointer type. Both calls take an alignment argument if `Allocate` declares one. The `IsAllocatorFamily_C` concept requires a non-void `SizeType` and at least one non-void allocator type, `Untyped` or `Typed<Kor::uint8>`.

```cpp
#include "Kor/Memory/AllocatorTraits.h"

struct MyFamily
{
    using SizeType = Kor::int32;
 
    template<typename T>
    struct Typed
    {
        T*   Allocate(SizeType num, Kor::uint32 alignment) noexcept;    // required, nullptr on failure
        void Deallocate(T* ptr, Kor::uint32 alignment) noexcept;        // required
 
        T*       Reallocate(T* ptr, SizeType newNum, Kor::uint32 alignment) noexcept;                // optional
        SizeType CalculateGrow(SizeType newNum, SizeType oldNum, Kor::uint32 alignment) const noexcept;   // optional
        SizeType CalculateShrink(SizeType newNum, SizeType oldNum, Kor::uint32 alignment) const noexcept; // optional
    };
 
    using Untyped = Typed<void>;
};
 
static_assert(Kor::IsAllocatorFamily_C<MyFamily>);
static_assert(Kor::IsAllocator_C<MyFamily::Typed<int>>);
```

Containers use `TAllocatorOps` to handle alignment, growth policy, reallocation fallbacks, and element lifetime. The optional methods and the `alignment` parameter can be omitted. See [Allocator.h](include/Kor/Memory/Allocator.h) for the full contract.

---

## Iterators

The `IsIterator_C` concept checks the operations used by a range-for loop with a same-type end iterator. Dereferencing must produce a non-void result, prefix increment must be valid, and `it != end` must work as a condition.

```cpp
#include "Kor/Memory/IteratorTraits.h"

template<typename T>
struct TMyIterator
{
    T* Ptr;

    T& operator*() const noexcept { return *Ptr; }

    TMyIterator& operator++() noexcept
    {
        ++Ptr;
        return *this;
    }

    bool operator!=(const TMyIterator& other) const noexcept
    {
        return Ptr != other.Ptr;
    }
};

static_assert(Kor::IsIterator_C<TMyIterator<int>>);
static_assert(Kor::IsSame_V<Kor::TIteratorTraits<TMyIterator<int>>::ReferenceType, int&>);
```

`TIteratorTraits` exposes the exact dereference result, which can be a reference or a proxy value. It takes `SizeType` from the iterator's alias if present, otherwise from the type of the difference between two iterators. It defaults to `void` when neither is available, as in this example. See [IteratorTraits.h](include/Kor/Memory/IteratorTraits.h) for the full contract.

---

## Containers

The `IsContainer_C` concept requires a non-void `ElementType`, an integral `SizeType`, and `begin()` and `end()` on both mutable and const instances. Each pair must return the same iterator type after removing references and top-level qualifiers. The mutable and const pairs may use different iterator types.

An unqualified `NumOf(const T&)` call must return exactly `SizeType` and report the number of logical elements. Containers that opt into `IsContiguous` must yield lvalue references to their logical element type from both iterator types. For each of the mutable and const forms, `DataOf` must return a raw pointer to the contiguous sequence visited by iteration. Its pointee must exactly match the corresponding iterator's referent, including cv-qualifiers. A const view can therefore expose a mutable pointer when its const iterator also yields mutable references.

Generic code should bring `Kor::NumOf` and `Kor::DataOf` into scope with using-declarations and call them unqualified. Custom containers can provide overloads in their own namespace for argument-dependent lookup, as the hidden friends below do.

This fixed-size container uses `TMyIterator` from the previous example.

```cpp
#include "Kor/Container/ContainerTraits.h"

struct SMyContainer
{
    using ElementType = int;
    using SizeType = Kor::int32;
    enum { IsContiguous = true };

    ElementType Values[3] = { 1, 2, 3 };

    TMyIterator<ElementType> begin() noexcept { return { Values }; }
    TMyIterator<ElementType> end() noexcept { return { Values + 3 }; }

    TMyIterator<const ElementType> begin() const noexcept { return { Values }; }
    TMyIterator<const ElementType> end() const noexcept { return { Values + 3 }; }

    friend SizeType NumOf(const SMyContainer&) noexcept { return 3; }
    friend ElementType* DataOf(SMyContainer& container) noexcept { return container.Values; }
    friend const ElementType* DataOf(const SMyContainer& container) noexcept { return container.Values; }
};

static_assert(Kor::IsContainer_C<SMyContainer>);
static_assert(Kor::TContainerTraits<SMyContainer>::IsContiguous);
static_assert(Kor::IsSame_V<Kor::TContainerTraits<SMyContainer>::ConstReferenceType, const int&>);
```

`TContainerTraits` exposes the element and size types along with the mutable and const iterator and dereference types. The optional `AllocatorFamilyType` and `AllocatorType` aliases default to `void`. See [ContainerTraits.h](include/Kor/Container/ContainerTraits.h) for the full contract.

---

## STL Equivalents

| **Description** |                **Koren**                 |      **STL equivalent**       |
|:----------------|:----------------------------------------:|:-----------------------------:|
| Smart pointers  |          `TSharedPtr, TWeakPtr`          |    `shared_ptr, weak_ptr`     |
| Dynamic array   |                 `TArray`                 |           `vector`            |
| Dynamic string  |     `TString<wchar>, TString<char8>`     |     `wstring, u8string`       |
| Dynamic bitset   |                 `TBitArray`                 |           `vector<bool>`            |
| FIFO container  |                 `TQueue`                 |            `queue`            |
| Optional value  |               `TOptional`                |          `optional`           |
| String view     | `TStringView<wchar>, TStringView<char8>` | `wstring_view, u8string_view` |

---

## Includes

### `Kor/KorMinimal.h`
Minimal include - macros, templates, forward declarations, and core platform code.

### `Kor/Kor.h`
Full PCH-like include - all features, declarations, and implementations.

---

## Platform Code

Each platform has its own folder under `Kor/Platform`. The macros in `Kor/Core/Platform.h` select the active platform. This keeps platform-specific code isolated without scattering `#ifdef` everywhere.

**Example -** on Linux, `KOR_PLATFORM_HEADER_FROM(Kor/Platform, Memory)` resolves to `Kor/Platform/Linux/LinuxMemory.h`.

```cpp
#include "Kor/KorMinimal.h"
 
// Relative to current include root
#include KOR_PLATFORM_HEADER(MyHeader)
 
// Relative to explicit root (use when including from a different module)
#include KOR_PLATFORM_HEADER_FROM(MyModule, MyHeader)
```

### Header Resolution

| Macro                                  | Expands to                         |
|----------------------------------------|------------------------------------|
| `KOR_PLATFORM_HEADER(Name)`            | `<Platform>/<Platform>Name.h`      |
| `KOR_PLATFORM_HEADER_FROM(Root, Name)` | `Root/<Platform>/<Platform>Name.h` |

### Type Name Construction

| Macro                                    | Expands to             | Use when                 |
|------------------------------------------|------------------------|--------------------------|
| `KOR_PLATFORM_TYPE(Name)`                | `<Platform>Name`       | No prefix needed         |
| `KOR_PLATFORM_TYPE_CUSTOM(Prefix, Name)` | `Prefix<Platform>Name` | Custom prefix convention |
| `KOR_PLATFORM_STRUCT(Name)`              | `S<Platform>Name`      | Structs                  |
| `KOR_PLATFORM_CLASS(Name)`               | `C<Platform>Name`      | Classes                  |
| `KOR_PLATFORM_TEMPLATE(Name)`            | `T<Platform>Name`      | Templates                |

---

## FAQ

### Why not just use the STL?
Personal reasons mostly - I wanted to understand how these things work at the implementation level, and I prefer UE-style naming and architecture. This library reflects my own taste and needs.

### Can I use it in my own project?
Yes, feel free. Keep in mind it's opinionated and shaped around my workflows.

---

## License

Koren is distributed under the [MIT License](LICENSE).
