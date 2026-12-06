# Theme contract (D5): Pixel Maze

Palette colours, state colours, font paths and the shared sizes live in the Theme struct. Screens and the background scene also define their own local layout constants (see `src/gui/screens/LevelScreen.cpp` and `src/gui/core/BackgroundScene.cpp`).

## Palette
| Role | Hex |
|---|---|
| Background | #050B2E |
| Panel fill | #0B1550 |
| Maze outline | #2A5BFF |
| Text | #E8ECFF |
| Dim text | #8FA0D8 |
| Edge dot (unused) | #C9A227 |
| Weight tag fill | #050B2E |

## Vertex states (brief 6.3). Colour is never the only cue.
| State | Colour | Sprite | Tag |
|---|---|---|---|
| Unvisited | #7C86A8 | spook, asleep (flat-line eyes) | none |
| Current | #FFD400 | chomper, mouth open, thick outline | C |
| Frontier | #2EC8FF | spook, wide eyes | F |
| Visited | #2A9D8F | spook, half-closed eyes | V |
| Accepted | #3DDC84 | spook, happy eyes | + |
| Rejected | #FF4D5E | spook, X eyes | X |
Vertex id is drawn in a small tag below the sprite, never on the pixel art.

## Edge states
| State | Look |
|---|---|
| Unused | small dots, 4 px, spacing 16 px, #C9A227 |
| Current | large bright dots, 8 px, spacing 16 px, #FFD400 |
| Candidate | medium dots, 6 px, spacing 32 px (dot, gap), #2EC8FF |
| Accepted | large dots, 8 px, spacing 16 px, #3DDC84, plus a + tag |
| Rejected | x marks, 8 px, spacing 20 px, #FF4D5E |
Weight: small tag (panel colour, blue outline) at the edge midpoint. Directed edge: stepped block arrowhead, 12 px. Parallel or antiparallel edges: two dot rows offset 10 px either side.

## Sprites
Original art drawn by our own code (no real game characters, no ripped assets, no real names anywhere). Each sprite is a 12x12 grid of characters plus a palette, stored as static constexpr data inside a struct (no globals, no enums). Scale 4 gives 48 px. Bevel: each block gets a 1 px lighter top-left edge and a 1 px darker bottom-right edge. Drawn as one batched vertex array.
The spook has 5 expressions (states 0, 2, 3, 4, 5) and state 1 (Current) is the chomper. Chomper: 4 mouth frames x 4 directions. Chomper directions are made by rotating or mirroring the right-facing grid.

## Typography: Silkscreen (SIL OFL), assets/fonts/Silkscreen-Regular.ttf and Silkscreen-Bold.ttf
Sizes (px, multiples of 8 only): tags 8, panel body 16, headings 24, screen titles 32, menu title 48. Minimum readable size is 16 (edge weights, vertex ids, panel text); size 8 is decorative only. Lowercase renders as small capitals. Only basic Latin letters, digits and + - : / . , ( ) > are allowed. No Unicode symbols (no arrows, ticks, stars). Flow text is written "2>5: 3/7".

## Layout
Window 1280x720. Fixed graph coordinates from the level files. No zoom, no pan.

## Menu scene (built last, after logic freeze)
A chomper eats a row of dots across the background while spooks chase it, looping on a timer. If time is short, it becomes a static menu with one chomper and one spook.

## Change rule
After sign-off this file changes only by Anas's explicit decision, never as part of a bug fix.

## Look v2 (Phase 2)

New Theme constants: PANEL2_FILL #14102E, CANVAS_FILL #070818, CANVAS_GRID #161335, ACCENT_MAGENTA #FF5CC8, ACCENT_TEAL #2A9D8F, ACCENT_ORANGE #FF9A3D, ACCENT_PURPLE #8F6BFF, ACCENT_GOLD #FFD400, SKY_TOP #050B2E, SKY_BOTTOM #2A1060, RAINBOW0 #FF4D5E, RAINBOW1 #FF9A3D, RAINBOW2 #FFD400, RAINBOW3 #3DDC84, RAINBOW4 #2EC8FF, RAINBOW5 #5B6CFF, RAINBOW6 #B66BFF, CLOUD_SHADOW #1A1040, FLOOR_BACK #1A1040, FLOOR_MID #24166A, FLOOR_FRONT #2F1F8F. Alpha constants: DIM_ALPHA 150, STRIP_ALPHA 200, RAINBOW_ALPHA 215.

BackgroundScene layers, back to front: 16-band sky gradient; 7-band stepped rainbow arch at alpha 215; three parallax cloud layers with shadow copies; three rows of bevelled floor blocks with front-row pellets; a 4x chomper and three spooks on the floor, with eaten pellets removed; a final Theme background overlay at alpha 150 when dim is 1.

Rule: the scene is full brightness on menus (dim 0) and dimmed on level screens (dim 1). LevelScreen draws it first, then the UI.

Vibrant pass additions: SKY_MID #3A1470, SKY_HORIZON #C2308A, SKYLINE_FAR #1B0F4A, SKYLINE_NEAR #120A33, WHITE #FFFFFF. Alpha constants: RAINBOW_ALPHA 215, SUN_GLOW_ALPHA0/1/2 60/40/24. The sky is now 16 stepped bands from SKY_TOP through SKY_MID at 60 percent height to SKY_HORIZON at the floor. The rainbow uses 28 px bands with a 2 px top edge mixed 30 percent toward WHITE.

Vibrant pass layer order, back to front: 16-band sky; 40 blinking 4x4 stars; pixel sun at (940,200) with three pulsing stepped glow rings; 7-band stepped rainbow; 24 plus-shaped sparkles; three parallax cloud layers; far and near skyline silhouettes with flickering 8x8 lit windows; eight bobbing 16x16 power pellets; three rows of bevelled floor blocks; a row of 8x8 gold dots on the chomper centre line with passed dots removed; three spooks and the chomper on the front floor row; the dim overlay.
