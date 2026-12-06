#include "gui/core/SpriteArt.h"

struct ChomperArtFix {

    static constexpr const char* const frame2[12] = {
        "...BBBBBB...", "..BBBBBBBB..", ".BBBBBKBBBB.", "BBBBBBBBB...",
        "BBBBBBB.....", "BBBBB.......", "BBBBB.......", "BBBBBBB.....",
        "BBBBBBBBB...", ".BBBBBBBBBB.", "..BBBBBBBB..", "...BBBBBB..."
    };
    static constexpr const char* const frame3[12] = {
        "...BBBBBB...", "..BBBBBBBB..", ".BBBBBK.....", "BBBBBBB.....",
        "BBBBBB......", "BBBB........", "BBBB........", "BBBBBB......",
        "BBBBBBB.....", ".BBBBBBBB...", "..BBBBBBBB..", "...BBBBBB..."
    };
};

const char* const* SpriteArt::spookRows(int state) {
    if (state == 0) {
        return spookAsleep;
    }
    if (state == 2) {
        return spookWide;
    }
    if (state == 3) {
        return spookHalf;
    }
    if (state == 4) {
        return spookHappy;
    }
    if (state == 5) {
        return spookCross;
    }
    return spookWide;
}

const char* const* SpriteArt::frameRows(int frame) {
    if (frame <= 0) {
        return chomper0;
    }
    if (frame == 1) {
        return chomper1;
    }
    if (frame == 2) {
        return ChomperArtFix::frame2;
    }
    return ChomperArtFix::frame3;
}

const char* const* SpriteArt::chomperRows(int frame, int dir, ChomperBuf& buf) {
    const char* const* old = frameRows(frame);
    const int n = Theme::SPRITE_GRID;
    char base[12][13];
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            const char ch = old[r][c];
            base[r][c] = (r == 2 && ch == 'K') ? 'B' : ch;
        }
    }
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            int oldRow = r;
            int oldCol = c;
            if (dir == DOWN) {
                oldRow = n - 1 - c;
                oldCol = r;
            } else if (dir == LEFT) {
                oldCol = n - 1 - c;
            } else if (dir == UP) {
                oldRow = c;
                oldCol = n - 1 - r;
            }
            buf.cells[r][c] = base[oldRow][oldCol];
        }
        buf.cells[r][n] = '\0';
        buf.rows[r] = buf.cells[r];
    }
    int eyeRow = 2;
    int eyeCol = 6;
    if (dir == LEFT) {
        eyeCol = 5;
    } else if (dir == DOWN) {
        eyeRow = 6;
        eyeCol = 9;
    } else if (dir == UP) {
        eyeRow = 6;
        eyeCol = 2;
    }
    if (buf.cells[eyeRow][eyeCol] == 'B') {
        buf.cells[eyeRow][eyeCol] = 'K';
    }
    return buf.rows;
}

SpritePalette SpriteArt::palette(sf::Color body) {
    SpritePalette pal;
    pal.set('B', body);
    pal.set('W', Theme::color(Theme::TEXT));
    pal.set('K', Theme::color(Theme::BACKGROUND));
    return pal;
}

void SpriteArt::appendSpook(sf::VertexArray& va, int state, sf::Color bodyColor,
                            float x, float y, int scale) {
    const SpritePalette pal = palette(bodyColor);
    PixelSprite::append(va, spookRows(state), Theme::SPRITE_GRID, pal, x, y, scale);
}

void SpriteArt::appendChomper(sf::VertexArray& va, int frame, int dir,
                              sf::Color bodyColor, float x, float y, int scale) {
    ChomperBuf buf;
    const char* const* rows = chomperRows(frame, dir, buf);
    const SpritePalette pal = palette(bodyColor);
    PixelSprite::append(va, rows, Theme::SPRITE_GRID, pal, x, y, scale);
}

void SpriteArt::appendVertex(sf::VertexArray& va, int state,
                             float x, float y, int scale, int frame, int dir) {
    if (state == 1) {
        appendChomper(va, frame, dir, Theme::stateColor(1), x, y, scale);
    } else {
        appendSpook(va, state, Theme::stateColor(state), x, y, scale);
    }
}
