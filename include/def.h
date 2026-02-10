#pragma once
#ifndef FSTDEF
#define FSTDEF

typedef unsigned long size_t;
typedef long ptrdiff_t;
typedef void ptr;
typedef const void cptr;

#define NULL ((void*)0)

#define offsetof(type, member) ((size_t)&(((type*)0)->member))

#endif
