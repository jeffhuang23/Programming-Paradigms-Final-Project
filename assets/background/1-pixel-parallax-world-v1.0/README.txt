PIXEL PARALLAX WORLD ESSENTIALS v1.0 (CC0)
==============================================

A cohesive 16-bit SNES-style 2D platformer parallax background pack designed for
seamless horizontal scrolling and world-biome progression.

INCLUDED BIOMES (8 Parallax Layers + 2 Composites)
--------------------------------------------------
1. cozy_forest/    - Golden-hour lush forest clearing
2. ancient_ruins/  - Dusk overgrown stone aqueducts & gothic ruins

Each biome includes 4 horizontally tileable PNG layers:
- *_01_sky.png  : Full-bleed dithered sky & clouds (suggested scroll: 0.05x - 0.1x)
- *_02_far.png  : Distant horizon silhouettes (transparent, suggested scroll: 0.25x - 0.35x)
- *_03_mid.png  : Midground trees/ruins (transparent, suggested scroll: 0.55x - 0.65x)
- *_04_near.png : Low foreground rim (24px / ~13% height, won't hide the player; optional, suggested scroll: 1.1x)
- *_composite.png : Preview with all 4 layers combined

RESOLUTIONS
-----------
- 1x_320x180/ : Native pixel-perfect 16:9 (scales cleanly 4x to 720p, 6x to 1080p)
- 4x_1280x720/: Pre-upscaled crisp nearest-neighbor 720p PNGs

ENGINE IMPORT TIPS
------------------
- Use Nearest-Neighbor (Point) texture filtering and disable mipmaps.
- Enable horizontal repeat/mirroring on your Parallax2D / SpriteRenderer.
- Place 04_near on a foreground layer (or behind the player if you prefer zero overlap).
