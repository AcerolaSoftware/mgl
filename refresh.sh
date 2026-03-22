#!/usr/bin/env sh

find src -type f -name *.cc | sort > sources.txt
find include -type f -name *.h | sort >> sources.txt

