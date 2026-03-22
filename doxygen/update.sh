#!/usr/bin/env bash
doxygen doxyfile_ios
doxygen doxyfile_macos
doxygen doxyfile_tvos
doxygen doxyfile_win32

warn_macos=`cat warning_macos.txt | wc -l`
warn_ios=`cat warning_ios.txt | wc -l`
warn_tvos=`cat warning_tvos.txt | wc -l`
warn_win32=`cat warning_win32.txt | wc -l`

echo Warning: macOS: ${warn_macos}
echo Warning: iOS: ${warn_ios}
echo Warning: tvOS: ${warn_tvos}
echo Warning: Win32: ${warn_win32}

exit 0

