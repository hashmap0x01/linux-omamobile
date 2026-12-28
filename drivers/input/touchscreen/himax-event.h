/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef _HIMAX_EVENT_H
#define _HIMAX_EVENT_H
#include <linux/types.h>

/* Transport integrity check, not an authentication or cryptographic primitive. */
static inline bool himax_event_valid(const u8 *data, size_t length)
{
	unsigned int sum = 0;
	bool nonzero = false;
	size_t i;

	if (!data || (length != 56 && length != 80))
		return false;
	for (i = 0; i < length; i++) {
		sum += data[i];
		nonzero |= data[i] != 0;
	}
	return nonzero && !(sum & 0xff);
}
#endif
