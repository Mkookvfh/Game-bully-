#include <gsKit.h>
#include <dmaKit.h>
#include <libpad.h>

static unsigned char pad_buffer[256] __attribute__((aligned(64)));
static struct padButtonStatus pad_status;

static float clampf(float value, float minimum, float maximum)
{
    if (value < minimum) return minimum;
    if (value > maximum) return maximum;
    return value;
}

static void rect(GSGLOBAL *gs, float x, float y, float w, float h, int z, u64 color)
{
    if (w < 1.0f || h < 1.0f) return;
    gsKit_prim_sprite(gs, x, y, x + w, y + h, z, color);
}

/* Simple perspective projection for a lightweight PS2 2.5D scene.
   Objects become smaller and move toward the horizon as their depth increases. */
static float perspective_scale(float depth)
{
    if (depth < 1.0f) depth = 1.0f;
    return 1.0f / (1.0f + depth * 0.0025f);
}

static void draw_tree(GSGLOBAL *gs, float world_x, float world_z,
                      float player_x, float player_z, u64 trunk, u64 leaves)
{
    float depth = world_z - player_z;
    float scale;
    float x, y, size;

    if (depth < 8.0f || depth > 650.0f) return;

    scale = perspective_scale(depth);
    x = 320.0f + (world_x - player_x) * scale;
    y = 118.0f + 255.0f / (1.0f + depth * 0.006f);
    size = 52.0f * scale;

    rect(gs, x - size * 0.10f, y, size * 0.20f, size * 0.75f, 5, trunk);
    rect(gs, x - size * 0.48f, y - size * 0.65f,
         size * 0.96f, size * 0.78f, 6, leaves);
}

static void draw_school(GSGLOBAL *gs, float player_x, float player_z,
                        u64 wall, u64 roof, u64 window, u64 door)
{
    float depth = 470.0f - player_z;
    float scale, x, y, w, h;

    if (depth < 10.0f) depth = 10.0f;
    scale = perspective_scale(depth);
    x = 320.0f - player_x * scale * 0.35f;
    y = 118.0f + 255.0f / (1.0f + depth * 0.006f);
    w = 360.0f * scale;
    h = 150.0f * scale;

    rect(gs, x - w * 0.50f, y - h, w, h, 2, wall);
    rect(gs, x - w * 0.56f, y - h - 18.0f * scale,
         w * 1.12f, 25.0f * scale, 3, roof);

    rect(gs, x - w * 0.34f, y - h * 0.70f,
         34.0f * scale, 28.0f * scale, 4, window);
    rect(gs, x - w * 0.08f, y - h * 0.70f,
         34.0f * scale, 28.0f * scale, 4, window);
    rect(gs, x + w * 0.18f, y - h * 0.70f,
         34.0f * scale, 28.0f * scale, 4, window);
    rect(gs, x - 13.0f * scale, y - h * 0.42f,
         26.0f * scale, h * 0.42f, 5, door);
}

int main(void)
{
    GSGLOBAL *gs = gsKit_init_global();

    const u64 sky    = GS_SETREG_RGBAQ(105, 165, 215, 0x80, 0);
    const u64 grass  = GS_SETREG_RGBAQ(75, 145, 80, 0x80, 0);
    const u64 road   = GS_SETREG_RGBAQ(190, 170, 130, 0x80, 0);
    const u64 edge   = GS_SETREG_RGBAQ(225, 215, 175, 0x80, 0);
    const u64 wall   = GS_SETREG_RGBAQ(190, 180, 155, 0x80, 0);
    const u64 roof   = GS_SETREG_RGBAQ(105, 70, 55, 0x80, 0);
    const u64 window = GS_SETREG_RGBAQ(75, 125, 165, 0x80, 0);
    const u64 door   = GS_SETREG_RGBAQ(75, 50, 35, 0x80, 0);
    const u64 player = GS_SETREG_RGBAQ(45, 65, 190, 0x80, 0);
    const u64 npc    = GS_SETREG_RGBAQ(190, 150, 45, 0x80, 0);
    const u64 tree   = GS_SETREG_RGBAQ(35, 105, 50, 0x80, 0);
    const u64 trunk  = GS_SETREG_RGBAQ(100, 65, 35, 0x80, 0);
    const u64 shadow = GS_SETREG_RGBAQ(45, 75, 45, 0x80, 0);

    float player_x = 0.0f;
    float player_z = 0.0f;
    const float move_speed = 2.2f;
    int i;

    gs->PSM = GS_PSM_CT24;
    gs->PSMZ = GS_PSMZ_16S;
    /* This prototype draws flat sprites; disable depth testing until real 3D is added. */
    gs->ZBuffering = GS_SETTING_OFF;
    gs->PrimAlphaEnable = GS_SETTING_OFF;

    dmaKit_init(
        D_CTRL_RELE_OFF,
        D_CTRL_MFD_OFF,
        D_CTRL_STS_UNSPEC,
        D_CTRL_STD_OFF,
        D_CTRL_RCYC_8,
        1 << DMA_CHANNEL_GIF
    );
    dmaKit_chan_init(DMA_CHANNEL_GIF);

    gsKit_init_screen(gs);
    /* One-shot queues avoid stale per-frame primitives in this 2D/2.5D prototype. */
    gsKit_mode_switch(gs, GS_ONESHOT);

    padInit(0);
    padPortOpen(0, 0, pad_buffer);

    while (1)
    {
        if (padGetState(0, 0) == PAD_STATE_STABLE)
        {
            padRead(0, 0, &pad_status);

            if (!(pad_status.btns & PAD_LEFT))  player_x -= move_speed;
            if (!(pad_status.btns & PAD_RIGHT)) player_x += move_speed;
            if (!(pad_status.btns & PAD_UP))    player_z += move_speed;
            if (!(pad_status.btns & PAD_DOWN))  player_z -= move_speed;
        }

        player_x = clampf(player_x, -180.0f, 180.0f);
        player_z = clampf(player_z, -80.0f, 260.0f);

        gsKit_clear(gs, sky);

        /* Ground and a road built from horizontal perspective strips. */
        rect(gs, 0.0f, 118.0f, 640.0f, 330.0f, 1, grass);
        for (i = 0; i < 16; ++i)
        {
            float t = (float)i / 15.0f;
            float y = 142.0f + t * 306.0f;
            float width = 24.0f + t * 230.0f;
            float center = 320.0f - player_x * (0.12f + t * 0.10f);
            float strip_h = 20.0f + t * 8.0f;

            rect(gs, center - width * 0.50f - 3.0f, y,
                 width + 6.0f, strip_h, 2, edge);
            rect(gs, center - width * 0.50f, y,
                 width, strip_h, 3, road);
        }

        /* School and campus scenery at different depths. */
        draw_school(gs, player_x, player_z, wall, roof, window, door);
        draw_tree(gs, -155.0f, 180.0f, player_x, player_z, trunk, tree);
        draw_tree(gs, 155.0f, 180.0f, player_x, player_z, trunk, tree);
        draw_tree(gs, -220.0f, 300.0f, player_x, player_z, trunk, tree);
        draw_tree(gs, 220.0f, 300.0f, player_x, player_z, trunk, tree);
        draw_tree(gs, -115.0f, 390.0f, player_x, player_z, trunk, tree);
        draw_tree(gs, 115.0f, 390.0f, player_x, player_z, trunk, tree);

        /* A student marker in the courtyard. */
        {
            float depth = 300.0f - player_z;
            if (depth > 8.0f)
            {
                float scale = perspective_scale(depth);
                float x = 320.0f + (75.0f - player_x) * scale;
                float y = 118.0f + 255.0f / (1.0f + depth * 0.006f);
                float size = 22.0f * scale;
                rect(gs, x - size * 0.5f, y - size, size, size, 7, npc);
            }
        }

        /* Player stays near the lower screen while the world follows. */
        rect(gs, 309.0f, 379.0f, 22.0f, 6.0f, 7, shadow);
        rect(gs, 311.0f, 350.0f, 18.0f, 29.0f, 8, player);

        /* Match gsKit's one-shot example: submit this frame, then flip. */
        gsKit_queue_exec(gs);
        gsKit_sync_flip(gs);
    }

    return 0;
}
