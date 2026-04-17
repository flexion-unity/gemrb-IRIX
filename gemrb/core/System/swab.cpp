// SPDX-FileCopyrightText: Copyright (C) 1992, 1996, 1997 Free Software Foundation, Inc.
// SPDX-FileCopyrightText: 2010 Contributors to the GemRB project <https://gemrb.org>
//
// SPDX-License-Identifier: GPL-2.0-or-later

#include "swab.h"

#include <cstdint>

// Reverse all n bytes for endian conversion.
// Works correctly whether bfrom == bto (swabs) or they are separate (WriteScalar).
// The original POSIX swab() only swaps adjacent pairs, which is correct for
// 16-bit values but wrong for 32-bit and wider integers.
void swab_const(const void* bfrom, void* bto, long n)
{
	const char* from = (const char*) bfrom;
	char* to = (char*) bto;

	for (long lo = 0, hi = n - 1; lo < hi; lo++, hi--) {
		const char tmp = from[lo];
		to[lo] = from[hi];
		to[hi] = tmp;
	}
}

void swabs(void* buf, long n)
{
	swab_const(buf, buf, n);
}

bool IsBigEndian()
{
	const static uint16_t endiantest = 1;
	const static bool isBigEndian = ((char*) &endiantest)[1] == 1;

	return isBigEndian;
}
