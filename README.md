# MGL - Game framework for C++

→[Japanese](README-ja.md)

> [!WARNING]
> MGL has not yet reached a stable release. Many features are likely to undergo frequent breaking changes.

> [!IMPORTANT]
> This repository is provided for mirror distribution.

## About MGL
MGL is a game development framework for C++ (C++17 or later).
It was developed with a focus on extensibility and ease of use, and is available free of charge under a permissive license.

MGL's API and core components rely solely on the C++ Standard Library.
Features that depend on the platform, such as input and output, are handled by registering their specific implementations during initialization.
If you can create the backend implementation, then porting to that platform will be very easy.
Of course, this process does not require any changes to the MGL source code.

Since the necessary implementations for the Windows and Apple platforms (macOS, iOS/iPadOS, and tvOS) are included, you can start developing for them right away.
It also supports building for the Null-platform, which has no input or output, as a standard feature.

## LICENSE
MGL is distributed under the zlib license. →[LICENSE.txt](LICENSE.txt)

## External links
[MGL Documentation (Japanese Only)](https://acerola-software.jp/mgl-docs/ja/)

