# 
# Makefile for Proj 2
# Elizabeth Kenneally
# Comp 15
# 11/12/19

CXX      = clang++
CXXFLAGS = -g3 -O2 -std=c++11 -Wall -Wextra  -Wpedantic -Wshadow
LDFLAGS  = -g3


INCLUDES = $(shell echo *.h)
EXECS    = gerp

gerp: Main.o Hash.o LinkedList.o FSTree.o DirNode.o
	${CXX} ${LDFLAGS} -o gerp Main.o Hash.o LinkedList.o FSTree.o DirNode.o

Main.o:  Main.cpp Hash.h LinkedList.h FSTree.h DirNode.h

Hash.o:  Hash.cpp Hash.h LinkedList.h FSTree.h DirNode.h

LinkedList.o:  LinkedList.cpp LinkedList.h

FSTree.o:  FSTree.h DirNode.h
