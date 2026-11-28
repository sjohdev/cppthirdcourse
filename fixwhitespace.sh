#!/bin/bash
# How to fix "incompatible whitespace" bug when copying text from 
# Courseras lab environment to a text editor: 
ls *.cpp
# Get filename
echo "Which .cpp file should be fixed (include extension)?:"
read cppfile
grep -o '[a-zA-Z#{}/].*$' $cppfile > temp.cpp
rm $cppfile
mv temp.cpp $cppfile


