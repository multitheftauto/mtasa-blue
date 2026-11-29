# Vice City Client — Development Status

This fork is an in-progress customization of Multi Theft Auto: San Andreas.

## Current development branch

`custom/vice-city-client`

## Connection target

The client-side connection guard currently accepts only:

- Address: `123.45.67.89`
- Port: `22003`

This guard is an initial client-side restriction in `Client/core/CConnectManager.cpp`. It is not a substitute for server-side authentication or validation of every possible connection path.

## Release status

This is not yet a distributable release. The following work remains before a release can be described as complete:

- Build and test the Windows x64 target.
- Review and enforce the endpoint restriction across all connection entry points.
- Implement server-side authentication and authorization.
- Build the custom launcher, CEF menu, loading screen, and HUD.
- Package and test the installer or portable distribution.

## Licensing and assets

This fork must retain the upstream GPL-3.0 licensing and notices. Visual direction may be inspired by neon-soaked 1980s Miami/Vice City aesthetics, but must use original or properly licensed assets rather than Rockstar/GTA VI assets.
