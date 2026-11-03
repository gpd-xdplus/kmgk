/*
 * Copyright (c) 2026 António Sarmento
 * SPDX-License-Identifier: Apache-2.0
 */
#ifndef BOOT_ROT_H
#define BOOT_ROT_H

#include <stdbool.h>
#include <stdint.h>

/* KeyMint VerifiedBootState values used here */
#define BOOT_ROT_SELF_SIGNED	1
#define BOOT_ROT_UNVERIFIED	2

/*
 * The boot verdict from the platform's xdvb pseudo-TA. Without it the
 * answer is Unverified, unlocked, zero key.
 */
void TA_get_boot_rot(uint8_t *state, bool *locked, uint8_t key[32]);

#endif /* BOOT_ROT_H */
