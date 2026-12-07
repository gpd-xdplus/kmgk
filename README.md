# kmgk for the GPD XD+

Linaro's KeyMaster and Gatekeeper trusted applications for OP-TEE ([`linaro-swg/kmgk`](https://github.com/linaro-swg/kmgk)), as built for the GPD XD+ (MT8176) LineageOS port. With [`gpd-xdplus/optee-os`](https://github.com/gpd-xdplus/optee-os) they hold Android's lock-screen and app keys in the secure world.

Branch `xd-km-09c9e40`: upstream commit `09c9e40` plus these changes:

- Define the RSA MD5 MGF1 algorithm IDs that OP-TEE OS 3.20 and older headers lack, so the TA builds against them.
- Report `USER_AUTH_TYPE` as hardware-enforced for any authenticator mask.
- Generate each root attestation certificate in one pass (the two-pass size probe crashed in provisioning).
- Take the attestation RootOfTrust from the platform's verified-boot verdict, so a boot that was not verified is reported as unverified.

Build the TAs with the OP-TEE TA development kit of the matching OP-TEE OS build, as upstream describes (`TA_DEV_KIT_DIR`, `CROSS_COMPILE`).

## Licence

Apache-2.0, as upstream; see `LICENSE`.
