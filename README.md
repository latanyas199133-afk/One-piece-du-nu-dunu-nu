# ONE PIECE: GRAND ADVENTURE

An offline-first Geometry Dash Geode adventure mod.

## Vision
Explore a pirate ship, sail between islands, meet characters, complete quests, and build a crew. The project will be developed as small, playable vertical slices rather than a large collection of unfinished systems.

## Offline-first promise
Core gameplay must not require an internet connection:
- Ship exploration and local movement
- Sailing and island exploration
- Combat, quests, progression, and local saves
- Music playback from audio files the player supplies

Internet access is optional and reserved for future extras such as updates or community features. No online service is required to load a save or play the core adventure.

## First playable milestone
1. Enter a dedicated ship-deck area.
2. Walk around the deck.
3. Collide with deck boundaries.
4. Interact with one clearly marked object.

Sailing comes after the deck slice is stable.

## Development status
See [docs/PROGRESS.md](docs/PROGRESS.md) for verified status and next steps.

## Building
This is a Geode C++ project. Install the Geode SDK and CLI for your target Geometry Dash platform, then run `geode build` from the project root. See the official [Geode getting-started guide](https://docs.geode-sdk.org/getting-started/create-mod/) for setup.

**Important:** A source scaffold is not an installable mod. The project must be built, packaged, installed, and playtested on the target device before a release is called ready.

## Music and asset rights
The mod will provide a local music-player/catalog system. It will not redistribute copyrighted One Piece soundtrack recordings, art, logos, or voice lines without permission. Players can add audio they have rights to use.
