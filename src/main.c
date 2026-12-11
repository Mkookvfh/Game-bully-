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

int main(void)
{
    GSGLOBAL *gs = gsKit_init_global();

    const u64 sky       = GS_SETREG_RGBAQ(105, 165, 215, 0x80, 0);
    const u64 grass     = GS_SETREG_RGBAQ(75, 145, 80, 0x80, 0);
    const u64 path      = GS_SETREG_RGBAQ(190, 170, 130, 0x80, 0);
    const u64 wall      = GS_SETREG_RGBAQ(190, 180, 155, 0x80, 0);
    const u64 roof      = GS_SETREG_RGBAQ(105, 70, 55, 0x80, 0);
    const u64 window    = GS_SETREG_RGBAQ(75, 125, 165, 0x80, 0);
    const u64 door      = GS_SETREG_RGBAQ(75, 50, 35, 0x80, 0);
    const u64 player    = GS_SETREG_RGBAQ(45, 65, 190, 0x80, 0);
    const u64 npc       = GS_SETREG_RGBAQ(190, 150, 45, 0x80, 0);
    const u64 tree      = GS_SETREG_RGBAQ(35, 105, 50, 0x80, 0);
    const u64 trunk     = GS_SETREG_RGBAQ(100, 65, 35, 0x80, 0);

    float player_x = 310.0f;
    float player_y = 350.0f;
    const float player_size = 18.0f;
    const float player_speed = 2.5f;

    gs->PSM = GS_PSM_CT24;
    gs->PSMZ = GS_PSMZ_16S;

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
    gsKit_mode_switch(gs, GS_PERSISTENT);

    padInit(0);
    padPortOpen(0, 0, pad_buffer);

    while (1)
    {
        if (padGetState(0, 0) == PAD_STATE_STABLE)
        {
            padRead(0, 0, &pad_status);

            if (!(pad_status.btns & PAD_LEFT))  player_x -= player_speed;
            if (!(pad_status.btns & PAD_RIGHT)) player_x += player_speed;
            if (!(pad_status.btns & PAD_UP))    player_y -= player_speed;
            if (!(pad_status.btns & PAD_DOWN))  player_y += player_speed;
        }

        player_x = clampf(player_x, 12.0f, 610.0f - player_size);
        player_y = clampf(player_y, 12.0f, 430.0f - player_size);

        gsKit_clear(gs, sky);

        /* School grounds and courtyard */
        gsKit_prim_sprite(gs, 0.0f, 0.0f, 640.0f, 448.0f, 1, grass);
        gsKit_prim_sprite(gs, 265.0f, 175.0f, 375.0f, 448.0f, 2, path);

        /* Main school building */
        gsKit_prim_sprite(gs, 155.0f, 65.0f, 485.0f, 205.0f, 3, wall);
        gsKit_prim_sprite(gs, 135.0f, 45.0f, 505.0f, 85.0f, 4, roof);
        gsKit_prim_sprite(gs, 300.0f, 145.0f, 340.0f, 205.0f, 5, door);

        /* Windows */
        gsKit_prim_sprite(gs, 185.0f, 105.0f, 235.0f, 145.0f, 5, window);
        gsKit_prim_sprite(gs, 265.0f, 105.0f, 295.0f, 145.0f, 5, window);
        gsKit_prim_sprite(gs, 345.0f, 105.0f, 375.0f, 145.0f, 5, window);
        gsKit_prim_sprite(gs, 405.0f, 105.0f, 455.0f, 145.0f, 5, window);

        /* Trees */
        gsKit_prim_sprite(gs, 70.0f, 175.0f, 88.0f, 235.0f, 5, trunk);
        gsKit_prim_sprite(gs, 48.0f, 145.0f, 110.0f, 205.0f, 6, tree);
        gsKit_prim_sprite(gs, 540.0f, 175.0f, 558.0f, 235.0f, 5, trunk);
        gsKit_prim_sprite(gs, 518.0f, 145.0f, 580.0f, 205.0f, 6, tree);

        /* A stationary student placeholder */
        gsKit_prim_sprite(gs, 420.0f, 300.0f, 436.0f, 326.0f, 7, npc);

        /* Player placeholder */
        gsKit_prim_sprite(
            gs,
            player_x,
            player_y,
            player_x + player_size,
            player_y + player_size,
            8,
            player
        );

        gsKit_queue_exec(gs);
        gsKit_sync_flip(gs);
    }

    return 0;
}
