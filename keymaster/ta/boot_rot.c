/*
 * Copyright (c) 2026 António Sarmento
 * SPDX-License-Identifier: Apache-2.0
 *
 * Asks the platform's xdvb pseudo-TA whether this boot was verified against
 * the device owner's key. The pseudo-TA evaluates once per boot; so do we.
 */

#include <string.h>
#include <tee_internal_api.h>

#include "boot_rot.h"

#define PTA_XDVB_UUID { 0x57572e4f, 0x3c69, 0x4f55, \
		{ 0xbc, 0x78, 0xbf, 0x5b, 0xd6, 0x25, 0x61, 0xe9 } }
#define PTA_XDVB_CMD_GET_ROT	1
#define XDVB_ROT_SIZE		40

static bool rot_known;
static uint8_t rot_state = BOOT_ROT_UNVERIFIED;
static uint8_t rot_key[32];

static void query(void)
{
	const TEE_UUID uuid = PTA_XDVB_UUID;
	TEE_TASessionHandle s = TEE_HANDLE_NULL;
	TEE_Param p[TEE_NUM_PARAMS];
	uint8_t out[XDVB_ROT_SIZE] = { 0 };
	uint32_t origin = 0, state = 0;

	if (TEE_OpenTASession(&uuid, TEE_TIMEOUT_INFINITE, 0, NULL, &s,
			      &origin) != TEE_SUCCESS)
		return;
	memset(p, 0, sizeof(p));
	p[0].memref.buffer = out;
	p[0].memref.size = sizeof(out);
	if (TEE_InvokeTACommand(s, TEE_TIMEOUT_INFINITE, PTA_XDVB_CMD_GET_ROT,
				TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_OUTPUT,
						TEE_PARAM_TYPE_NONE,
						TEE_PARAM_TYPE_NONE,
						TEE_PARAM_TYPE_NONE),
				p, &origin) == TEE_SUCCESS &&
	    p[0].memref.size == sizeof(out)) {
		memcpy(&state, out, sizeof(state));
		if (state == BOOT_ROT_SELF_SIGNED) {
			rot_state = BOOT_ROT_SELF_SIGNED;
			memcpy(rot_key, out + 8, sizeof(rot_key));
		}
		rot_known = true;
	}
	TEE_CloseTASession(s);
}

void TA_get_boot_rot(uint8_t *state, bool *locked, uint8_t key[32])
{
	if (!rot_known)
		query();
	*state = rot_state;
	/* Development phase: verified means locked; true lock comes later */
	*locked = rot_state == BOOT_ROT_SELF_SIGNED;
	memcpy(key, rot_key, sizeof(rot_key));
}
