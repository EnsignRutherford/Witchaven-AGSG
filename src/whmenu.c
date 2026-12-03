/*********************************************************************
*
*   WHMENU.C - menu code for Witchaven game
*
*********************************************************************/

#include "icorp.h"
#include "osd.h"


int loopinstuff; //here it is
extern int vampiretime;

//JSA 4_27 cart and elevator sound variables
extern int  cartsnd,gratesnd,lavasnd,batsnd;

extern int gameactivated;
extern int escapetomenu;

extern int difficulty;
extern int mapon;

extern int currweapon;
extern int selectedgun;
extern int currentpotion;
extern int helmettime;
extern int shadowtime;
extern int nightglowtime;
extern int strongtime;
extern int invisibletime;
extern int manatime;
extern int thunderflash;
extern int thundertime;
extern int currentorb;
extern int currweaponfired;
extern int currweaponanim;
extern int currweaponattackstyle;
extern int currweaponflip;

int goreon=1;
int loadedgame=0;
int loadgo=0;

char typemessage[162];
int typemessageleng = 0, typemode = 0;

char scantoasc[128] = {
    0,0,'1','2','3','4','5','6','7','8','9','0','-','=',0,0,
    'q','w','e','r','t','y','u','i','o','p','[',']',0,0,'a','s',
    'd','f','g','h','j','k','l',';',39,'`',0,92,'z','x','c','v',
    'b','n','m',',','.','/',0,'*',0,32,0,0,0,0,0,0,
    0,0,0,0,0,0,0,'7','8','9','-','4','5','6','+','1',
    '2','3','0','.',0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
};

char scantoascwithshift[128] = {
    0,0,'!','@','#','$','%','^','&','*','(',')','_','+',0,0,
    'Q','W','E','R','T','Y','U','I','O','P','{','}',0,0,'A','S',
    'D','F','G','H','J','K','L',':',34,'~',0,'|','Z','X','C','V',
    'B','N','M','<','>','?',0,'*',0,32,0,0,0,0,0,0,
    0,0,0,0,0,0,0,'7','8','9','-','4','5','6','+','1',
    '2','3','0','.',0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
};


extern char boardname[];
extern char loadgamename[];

extern char tempbuf[];
extern int frames;
#define MAXSAVEDGAMES 5

struct savedgame {
     char name[20];
};

struct savedgame savedgamenames[MAXSAVEDGAMES];


static void menubackground(void) {
    clearallviews(0);
    if (svga)
        svgafullscreenpic(SVGAMENU, SVGAMENU2);

    rotatesprite(svgaxoff,0<<15,svgascale,0,MAINMENU,0,
                0,svgastat,0,0,xdim-1,ydim-1);
}

static void menuwritesprite(int thex, int they, short tilenum, signed char shade,
        char stat, unsigned char dapalnum) {
    (void)stat;
    rotatesprite(svgaxoff+thex*svgascale,they*svgascale,svgascale,0,tilenum,shade,dapalnum,
                 svgaoverstat,0,0,xdim-1,ydim-1);
}


//
// fancy font
//
// to use this function you will need to name the starting letter
// the function will then scan the string and display its chars

char fancy[41] = {  'a','b','c','d','e',
                    'f','g','h','i','j',
                    'k','l','m','n','o',
                    'p','q','r','s','t',
                    'u','v','w','x','y',
                    'z','0','1','2','3',
                    '4','5','6','7','8',
                    '9','!','?','-',':',' ' };


void fancyfont(int x, int y, short tilenum, char *string, char pal) {

     int i, j;
     int len;
     int incr=0;
     int number;
     char temp[40];

     Bstrlwr(string);
     len=(int)strlen(string);
     strcpy(temp,string);

     for(i=0;i<len;i++) {
        tempbuf[i]=temp[i];
        for(j=0;j<40;j++) {
            if(tempbuf[i]==fancy[j]) {
                number=j;
            }
        }
        if( i == 0 ) {
            menuwritesprite(x,y,tilenum+number,0,0,pal);
            incr+=tilesizx[tilenum+number]+1;
        }
        else if( tempbuf[i] != ' ' ) {
            menuwritesprite(x+incr,y,tilenum+number,0,0,pal);
            incr+=tilesizx[tilenum+number]+1;
        }
        else
            incr+=8;
     }

}



void fancyfontscreen(int x, int y, short tilenum, char *string, char pal) {

     int i, j;
     int len;
     int incr=0;
     int number;
     char temp[40];

     Bstrlwr(string);
     len=(int)strlen(string);
     strcpy(temp,string);

     for(i=0;i<len;i++) {
        tempbuf[i]=temp[i];
        for(j=0;j<40;j++) {
            if(tempbuf[i]==fancy[j]) {
                number=j;
            }
        }
        if( i == 0 ) {
            rotatesprite(x<<16,y<<16,65536L,0,tilenum+number,0,pal,
                         2+8+16,0,0,xdim-1,ydim-1);
            incr+=tilesizx[tilenum+number]+1;
        }
        else if( tempbuf[i] != ' ' ) {
            rotatesprite((x+incr)<<16,y<<16,65536L,0,tilenum+number,0,pal,
                         2+8+16,0,0,xdim-1,ydim-1);
            incr+=tilesizx[tilenum+number]+1;
        }
        else
            incr+=8;
     }
}

void fancyfontperm(int x, int y, short tilenum, char *string, char pal) {

     int i, j;
     int len;
     int incr=0;
     int number;
     char temp[40];

     Bstrlwr(string);
     len=(int)strlen(string);
     strcpy(temp,string);

     for(i=0;i<len;i++) {
        tempbuf[i]=temp[i];
        for(j=0;j<40;j++) {
            if(tempbuf[i]==fancy[j]) {
                number=j;
            }
        }
        if( i == 0 ) {
            rotatesprite(x<<16,y<<16,65536L,0,tilenum+number,0,pal,
                         2+8+16+128,0,0,xdim-1,ydim-1);
            incr+=tilesizx[tilenum+number]+1;
        }
        else if( tempbuf[i] != ' ' ) {
            rotatesprite((x+incr)<<16,y<<16,65536L,0,tilenum+number,0,pal,
                         2+8+16+128,0,0,xdim-1,ydim-1);
            incr+=tilesizx[tilenum+number]+1;
        }
        else
            incr+=8;
     }
}

void svgafullscreenpic(short pic1, short pic2) {
    rotatesprite(svgaxoff,0<<15,svgascale,0,pic1,0,
                0,8+16+64,0,0,xdim-1,ydim-1);
    rotatesprite(svgaxoff,ydim<<15,svgascale,0,pic2,0,
                0,8+16+64,0,0,xdim-1,ydim-1);
}

// The main menu art has five fixed rows. To fit an OPTIONS row above HELP the
// tile is drawn in two slices, the lower one shifted down by MENUROWSHIFT.
#define MENUROWSHIFT 26
#define MENUSETTINGSROW 3
#define MENUQUITROW 5
#define MENUROWS 6

// OPTIONS has no art of its own, and the quit prompt has "Y / N" baked into
// its art. Both are composed at run time from letters cut out of the NEW GAME,
// LOAD / SAVE, BLOOD & GORE, HELP and QUIT item tiles (which share the
// yellow/red menu lettering). If the tiles aren't the expected size, OPTIONS falls back
// to the plain font and the quit prompt is left alone.
#define SETTINGSTILE_NORMAL (MAXTILES-100)
#define SETTINGSTILE_GREEN  (MAXTILES-101)
#define MENUSETTINGSCENTER 216

struct menuglyphsrc { int tile, w, h, ox, oy; };   // ox,oy: origin inside MENUSELECTIONS
// Column range inside the item tile. Pixels left of xcut and at or below ycut
// belong to the neighbouring letter and are ignored (ycut 0 = no cut).
struct menuglyph { int src, x0, x1, xcut, ycut; };

enum { GSRC_NEW, GSRC_LOAD, GSRC_BLOOD, GSRC_QUIT, GSRC_HELP, GSRC_COUNT };

static const struct menuglyphsrc menuglyphsrcs[GSRC_COUNT] = {
    { NEWGAMEGREEN,   146, 19, 15, 0 },
    { NEWGAMEGREEN+1, 153, 21, 13, 22 },
    { NEWGAMEGREEN+2, 180, 22, 0, 46 },
    { QUITGREEN,       60, 25, 56, 92 },
    { NEWGAMEGREEN+3,  62, 24, 57, 68 },
};

static const struct menuglyph glyph_S = { GSRC_LOAD,  87, 102 };
static const struct menuglyph glyph_T = { GSRC_QUIT,  42,  59 };
static const struct menuglyph glyph_I = { GSRC_QUIT,  34,  41 };
static const struct menuglyph glyph_N = { GSRC_NEW,    1,  16 };
static const struct menuglyph glyph_A = { GSRC_LOAD, 103, 118 };
static const struct menuglyph glyph_B = { GSRC_BLOOD,  0,  16 };
static const struct menuglyph glyph_O = { GSRC_LOAD,  10,  27, 14, 17 };
static const struct menuglyph glyph_P = { GSRC_HELP,  46,  61, 50, 20 };

static int menusettingsok = -1;
static int menusettingsbase;

static int menuglyphpixel(const struct menuglyph *g, int x, int y, int normal) {
    const struct menuglyphsrc *s = &menuglyphsrcs[g->src];
    int tile = normal ? MENUSELECTIONS : s->tile;

    if (g->ycut && x < g->xcut && y >= g->ycut) return 255;
    if (normal) { x += s->ox; y += s->oy; }
    if (x < 0 || y < 0 || x >= tilesizx[tile] || y >= tilesizy[tile]) return 255;
    if (waloff[tile] == 0) loadtile(tile);
    if (waloff[tile] == 0) return 255;
    return ((unsigned char *)waloff[tile])[x*tilesizy[tile]+y];
}

static int menuglyphtilesok(void) {
    int i;
    for (i = 0; i < GSRC_COUNT; i++) {
        const struct menuglyphsrc *s = &menuglyphsrcs[i];
        if (tilesizx[s->tile] != s->w || tilesizy[s->tile] != s->h) return 0;
    }
    return tilesizx[MENUSELECTIONS] == 180 && tilesizy[MENUSELECTIONS] == 117;
}

// Top and bottom occupied rows of a glyph.
static void menuglyphextent(const struct menuglyph *g, int *top, int *bot) {
    int x, y;
    *top = menuglyphsrcs[g->src].h; *bot = -1;
    for (x = g->x0; x <= g->x1; x++)
        for (y = 0; y < menuglyphsrcs[g->src].h; y++)
            if (menuglyphpixel(g, x, y, 0) != 255) {
                if (y < *top) *top = y;
                if (y > *bot) *bot = y;
            }
}

// Draw a glyph into a column-major buffer, its bottom on row dbot. Gaps in the
// glyph leave the buffer alone.
static void menuglyphblit(unsigned char *dst, int dw, int dh, int dx, int dbot,
                          const struct menuglyph *g, int normal) {
    int top, bot, x, y;

    menuglyphextent(g, &top, &bot);
    for (x = g->x0; x <= g->x1; x++, dx++) {
        if (dx < 0 || dx >= dw) continue;
        for (y = top; y <= bot; y++) {
            int v = menuglyphpixel(g, x, y, normal), yy = dbot - (bot - y);
            if (v == 255 || yy < 0 || yy >= dh) continue;
            dst[dx*dh+yy] = (unsigned char)v;
        }
    }
}

// Debug aid: with WHAVEN_GSG_INPUT_DEBUG set, write the menu art to
// menu-tiles.bin (per tile: int32 tile, w, h, then w*h column-major bytes).
static void menudumptiles(void) {
    static const int tiles[] = { MENUSELECTIONS, NEWGAMEGREEN, NEWGAMEGREEN+1, NEWGAMEGREEN+2,
                                 NEWGAMEGREEN+3, NEWGAMEGREEN+4, AREYOUSURE };
    const char *dir = getenv("WHAVEN_DUMP_DIR");
    char path[512];
    FILE *fp;
    unsigned i;

    if (!getenv("WHAVEN_GSG_INPUT_DEBUG") || !dir) return;
    snprintf(path, sizeof(path), "%s/menu-tiles.bin", dir);
    fp = fopen(path, "wb");
    if (!fp) return;
    for (i = 0; i < sizeof(tiles)/sizeof(tiles[0]); i++) {
        int hdr[3], t = tiles[i];
        if (waloff[t] == 0) loadtile(t);
        hdr[0] = t; hdr[1] = tilesizx[t]; hdr[2] = tilesizy[t];
        fwrite(hdr, sizeof(int), 3, fp);
        if (waloff[t]) fwrite((void *)waloff[t], 1, (size_t)hdr[1]*hdr[2], fp);
    }
    fclose(fp);
}

// Replace the "Y / N" of the quit prompt with "A / B".
static void menubuildquitprompt(void) {
    const int tile = AREYOUSURE, ytop = 30;
    int w = tilesizx[tile], h = tilesizy[tile], x, y, bot = 0;
    short anm;
    unsigned char *old, *dst;

    if (w != 189 || h != 57) return;
    if (waloff[tile] == 0) loadtile(tile);
    if (waloff[tile] == 0) return;
    old = (unsigned char *)malloc(w*h);
    if (!old) return;
    memcpy(old, (void *)waloff[tile], w*h);
    anm = picanm[tile];

    dst = (unsigned char *)allocatepermanenttile(tile, w, h);
    if (!dst) { free(old); return; }
    picanm[tile] = anm;
    memcpy(dst, old, w*h);
    free(old);

    // Baseline of the old N, then wipe the Y and the N.
    for (x = 110; x <= 131; x++)
        for (y = ytop; y < h; y++)
            if (dst[x*h+y] != 255 && y > bot) bot = y;
    for (x = 60; x <= 89; x++) for (y = ytop; y < h; y++) dst[x*h+y] = 255;
    for (x = 107; x < w; x++) for (y = ytop; y < h; y++) dst[x*h+y] = 255;

    menuglyphblit(dst, w, h, 75 - (glyph_A.x1 - glyph_A.x0 + 1) / 2, bot, &glyph_A, 1);
    menuglyphblit(dst, w, h, 121 - (glyph_B.x1 - glyph_B.x0 + 1) / 2, bot, &glyph_B, 1);
}

static void menubuildsettings(void) {
    static const struct menuglyph *word[7] = {
        &glyph_O, &glyph_P, &glyph_T, &glyph_I, &glyph_O, &glyph_N, &glyph_S };
    int i, x, width = 0, height = 0, top, bot, base;
    unsigned char *buf[2];

    menudumptiles();
    menusettingsok = 0;
    if (!menuglyphtilesok()) return;

    for (i = 0; i < 7; i++) {
        menuglyphextent(word[i], &top, &bot);
        width += word[i]->x1 - word[i]->x0 + 1;
        if (bot - top + 1 > height) height = bot - top + 1;
    }

    buf[0] = (unsigned char *)allocatepermanenttile(SETTINGSTILE_NORMAL, width, height);
    buf[1] = (unsigned char *)allocatepermanenttile(SETTINGSTILE_GREEN, width, height);
    if (!buf[0] || !buf[1]) return;
    memset(buf[0], 255, width*height);
    memset(buf[1], 255, width*height);

    for (x = 0, i = 0; i < 7; i++) {
        menuglyphblit(buf[0], width, height, x, height - 1, word[i], 1);
        menuglyphblit(buf[1], width, height, x, height - 1, word[i], 0);
        x += word[i]->x1 - word[i]->x0 + 1;
    }

    // Baseline of the NEW GAME text, so OPTIONS sits level with its row.
    menuglyphextent(&glyph_N, &top, &base);
    menusettingsbase = base;
    menubuildquitprompt();
    menusettingsok = 1;
}

static int menuscreeny(int y) {
    return svga ? (int)scale(y, ydim, 480) : y;
}

static void menudrawselections(int select, const int redpic[][2]) {
    int end2 = redpic[2][1] + tilesizy[NEWGAMEGREEN+2];
    int split = end2 < redpic[MENUSETTINGSROW][1] ? (end2 + redpic[MENUSETTINGSROW][1]) / 2 : redpic[MENUSETTINGSROW][1];
    char label[] = "options";
    int i, width = 0, x, y;

    if (menusettingsok < 0) menubuildsettings();

    rotatesprite(svgaxoff+127*svgascale,58*svgascale,svgascale,0,MENUSELECTIONS,0,0,
                 svgaoverstat,0,0,xdim-1,menuscreeny(split)-1);
    // The shadow under BLOOD & GORE runs two rows past the split; keep those
    // rows in place outside the HELP/QUIT columns so they don't get shifted.
    rotatesprite(svgaxoff+127*svgascale,58*svgascale,svgascale,0,MENUSELECTIONS,0,0,
                 svgaoverstat,0,0,((svgaxoff+177*svgascale)>>16)-1,menuscreeny(split+2)-1);
    rotatesprite(svgaxoff+127*svgascale,58*svgascale,svgascale,0,MENUSELECTIONS,0,0,
                 svgaoverstat,(svgaxoff+248*svgascale)>>16,0,xdim-1,menuscreeny(split+2)-1);
    rotatesprite(svgaxoff+127*svgascale,(58+MENUROWSHIFT)*svgascale,svgascale,0,MENUSELECTIONS,0,0,
                 svgaoverstat,(svgaxoff+177*svgascale)>>16,menuscreeny(split+MENUROWSHIFT),
                 ((svgaxoff+248*svgascale)>>16)-1,ydim-1);

    if (menusettingsok > 0) {
        short tile = select == MENUSETTINGSROW ? SETTINGSTILE_GREEN : SETTINGSTILE_NORMAL;
        x = MENUSETTINGSCENTER - tilesizx[tile] / 2;
        // Body of the lettering (tall glyphs like the i dot stick up) is centred in the gap.
        y = redpic[MENUSETTINGSROW][1] + MENUROWSHIFT - 5 - (tilesizy[tile] - 1);
        menuwritesprite(x, y, tile, 0, 0, 0);
    }
    else {
        for (i = 0; label[i]; i++) width += tilesizx[THEFONT + label[i] - 'a'] + 1;
        x = 127 + (tilesizx[MENUSELECTIONS] - width) / 2;
        y = redpic[MENUSETTINGSROW][1] + (MENUROWSHIFT - tilesizy[THEFONT]) / 2;
        fancyfont(x, y, THEFONT, label, select == MENUSETTINGSROW ? 7 : 0);
    }

    if (select != MENUSETTINGSROW) {
        int tile = NEWGAMEGREEN + (select < MENUSETTINGSROW ? select : select - 1);
        menuwritesprite(redpic[select][0], redpic[select][1], tile, 0, 0, 0);
    }
}

int menuscreen(struct player *plr) {

    const int redpic[MENUROWS][2] = {
                        { 142,58 },
                        { 140,80 },
                        { 127,104 },
                        { 0,126 },
                        { 184,126+MENUROWSHIFT },
                        { 183,150+MENUROWSHIFT } };

    int exit=0;
    int select=0;
    int goaltime;
    void configmenu(void);


    if (netgame) {
        return(0);
//        netkillme();
    }

//JSA BLORB
    SND_CheckLoops();

    keystatus[1]=keystatus[0x1c]=keystatus[0x9c]=0;

    //goaltime=totalclock-20L;
    goaltime=totalclock+10L;

    if(svga) {
        svgascale = scale(65536L, ydim, 480);
        svgaxoff = (xdim<<15) - scale(640, ydim<<15, 480);
        svgastat = 8+16+64;
        svgaoverstat = 8+16;
    }
    else {
        svgascale = 65536;
        svgaxoff = 0;
        svgastat = 2+8+16+64;
        svgaoverstat = 2+8+16;
    }

    flushperms();

    ready2send = 0;
    while( !exit ) {
        handleevents();
        OSD_DispatchQueued();
        menubackground();
        menudrawselections(select, redpic);

        nextpage();

            if( totalclock >= goaltime ) {
                if( keystatus[LDN] || keystatus[RDN] ) {
                    TEMPSND();
                    select++;
                    if ( select >= MENUROWS )
                        select=0;
                    goaltime=totalclock+15L;
                }
                if( keystatus[LUP] || keystatus[RUP] ) {
                    TEMPSND();
                    select--;
                    if ( select < 0 )
                        select=MENUROWS-1;
                    goaltime=totalclock+15L;
                }
                if( keystatus[1] > 0) {
                    TEMPSND();
                    if(gameactivated == 1) {
                        //select=5;
                        totalclock = ototalclock;
                        exit=1;
                    }
                    else
                        select=MENUQUITROW;
                    keystatus[1]=0;
                }
                if( keystatus[0x35] ) {
                    keystatus[0x35]=0;
                    configmenu();
                }
                if( keystatus[0x1c] > 0 || keystatus[0x9c] > 0) {
                    keystatus[0x1c]=keystatus[0x9c]=0;keystatus[1]=0;
                    switch(select) {
                    case 0:                 // ok
                        gameactivated=0;
                        //JSA BLORB
                        SND_Sting(S_STING1);
                        SND_FadeMusic();
                        srand(totalclock&30000);
                        //tille maps are finished
                        //if(loadedgame == 0 && netgame == 0)
                        //   mapon=1;
#if 0
                        if (netgame) {
                            netpickmonster();
                            exit=1;
                            break;
                        }
#endif
                        startnewgame(plr);
                        gameactivated=1;
                        exit=1;
                        keystatus[0x1c]=keystatus[0x9c]=0;keystatus[1]=0;
                    break;
                    case 1:
                        TEMPSND();
                        loadsave(plr);
                        if(loadgo == 1)
                            exit=1;
                            loadgo=0;
                        keystatus[0x1c]=keystatus[0x9c]=0;keystatus[1]=0;
                    break;
                    case 2:
                        TEMPSND();
                        thedifficulty();
                        keystatus[0x1c]=keystatus[0x9c]=0;keystatus[1]=0;
                    break;
                    case 3:
                        TEMPSND();
                        configmenu();
                        keystatus[0x1c]=keystatus[0x9c]=0;keystatus[1]=0;
                    break;
                    case 4:
                        TEMPSND();
                        help();
                    break;
                    case 5:
                        TEMPSND();
                        quit();
                    break;
                    } // switch
                } // if
            } // the delay
      } // while
    ready2send = 1;

    escapetomenu=0;

//      if (netgame) {
//          netreviveme();
//      }

return(0);
}

//JUNE8
#define  MAXHELPSCREENS   10

void help(void) {

    struct {
        int helpnames;
    }thenames[MAXHELPSCREENS] = {
        { WEAPONS },
        { SPELLS },
        { POTIONS },
        { WALKING },
        { FLYING },
        { CREDIT1 },
        { CREDIT2 },
        { CREDIT3 },
        { CREDIT4 },
        { BETAPAGE }
    };

    int select=0;
    int goaltime = totalclock+10;
    int exit=0;

    while (!exit) {
        handleevents();
        menubackground();
        menuwritesprite(0,0,thenames[select].helpnames,0,0,0);
        nextpage();

        if(totalclock >= goaltime) {
                if( keystatus[LDN]
                    || keystatus[keys[KEYRIGHT]]
                    || keystatus[RDN]
                    || keystatus[keys[KEYBACK]]
                    || keystatus[RRIGHT]) {
                    TEMPSND();
                    select++;
                    if ( select > 9 )
                        select=9;
                    goaltime=totalclock+15L;
                }
                if( keystatus[LUP]
                    || keystatus[keys[KEYLEFT]]
                    || keystatus[RUP]
                    || keystatus[keys[KEYFWD]]
                    || keystatus[RLEFT]) {
                    TEMPSND();
                    select--;
                    if ( select < 0 )
                        select=0;
                    goaltime=totalclock+15L;
                }
                if( keystatus[1] > 0) {
                    exit=1;
                    keystatus[1]=0;
                }
                if( keystatus[0x1c] > 0 || keystatus[0x9c] > 0) {
                    exit=2;
                    keystatus[0x1c]=keystatus[0x9c]=0;
                }
        }
    }
    keystatus[1]=keystatus[0x1c]=keystatus[0x9c]=0;

}

//JUNE6
void loadsave(struct player *plr) {

    int exit=0;
    int select=0;
    int goaltime;

    goaltime=totalclock+10L;

    while ( !exit ) {
        handleevents();
        menubackground();
        if(select == 0) {
            menuwritesprite(182,80,LOADGREEN,0,0,0);
            menuwritesprite(182,119,SAVERED,0,0,0);
        }
        else {
            menuwritesprite(182,80,LOADRED,0,0,0);
            menuwritesprite(182,119,SAVEGREEN,0,0,0);
        }
        nextpage();

        if( totalclock >= goaltime ) {
                if( keystatus[LDN] || keystatus[RDN] ) {
                    TEMPSND();
                    select=1;
                    goaltime=totalclock+15L;
                }
                if( keystatus[LUP] || keystatus[RUP] ) {
                    TEMPSND();
                    select=0;
                    goaltime=totalclock+15L;
                }
                if( keystatus[1] > 0) {
                    exit=1;
                    keystatus[1]=0;
                }
                if( keystatus[0x1c] > 0 || keystatus[0x9c] > 0) {
                    exit=2;
                    keystatus[0x1c]=keystatus[0x9c]=0;
                }
            }
    }

    keystatus[1]=0;

    if(exit == 2)
        switch(select){
        case 0:                 // ok
            loadgame(plr);
        break;
        case 1:                 // ok
            if( gameactivated == 1)
                savegame(plr);
        break;
        }

}

//JUNE6
void quit(void) {

    int exit=0;

    while( !exit ) {
        handleevents();
        menubackground();
        menuwritesprite(123,79,AREYOUSURE,0,0,0);
        nextpage();

        if ( keystatus[0x9c] > 0 || keystatus[0x1c] > 0 || keystatus[0x15] > 0 ) {
            exit=1;
            keystatus[0x1c]=keystatus[0x9c]=0;
        }
        if ( keystatus[1] > 0 || keystatus[0x31] > 0 ) {
            exit=2;
            keystatus[1]=0;
        }
    }

    if ( exit==2 ) {
        keystatus[1]=0;
    }
    else {
        shutdowngame();
    }

}


void thedifficulty(void) {

        struct {
            int x;
            int y;
        }redpic[4]={
                        { 148,146 },
                        { 181,146 },
                        { 215,144 },
                        { 257,143 } };

        int exit=0;
        int selected;
        int select;
        int select2=0;
        int select3=goreon;
        int redpicnum;
        int pickone=0;
        int goaltime;

        select=difficulty-1;
        keystatus[1]=0;
        keystatus[0x1c]=0;
        keystatus[0x9c]=0;

        //loadtile(MAINMENU);

        goaltime=totalclock+10L;

        while ( !exit ) {
            handleevents();

        if( totalclock >= goaltime ) {

            if(keystatus[LUP] > 0 || keystatus[RUP] > 0) {
                TEMPSND();
                select2=0;
                goaltime=totalclock+15L;
            }
            if(keystatus[LDN] > 0 || keystatus[RDN] > 0) {
                TEMPSND();
                select2=1;
                goaltime=totalclock+15L;
            }
            if(select2 == 0)
                pickone=0;
            else
                pickone=1;

            redpicnum=HORNYSKULL1+select;

            menubackground();

            if(select2 == 0) {
                menuwritesprite(148,114,DIFFICULTRED,0,0,0);
                menuwritesprite(127,58,BLOODGOREGREEN,0,0,0);
            }
            else {
                menuwritesprite(148,114,DIFFICULTGREEN,0,0,0);
                menuwritesprite(127,58,BLOODGORERED,0,0,0);
            }
            menuwritesprite(147,143,HORNYBACK,0,0,0);
            menuwritesprite(redpic[select].x,redpic[select].y,redpicnum,0,0,0);

            if( goreon == 1 ) {
                menuwritesprite(180,84,NOGORESHADOW,0,0x04,0);
                menuwritesprite(214,81,GORESOLID,0,0,0);
            }
            else {
                menuwritesprite(180,84,NOGORESOLID,0,0,0);
                menuwritesprite(214,81,GORESHADOW,0,0x04,0);
            }
            nextpage();

            if( pickone == 1 ) {
                if( keystatus[LLEFT] > 0 || keystatus[RLEFT] > 0) {
                    TEMPSND();
                    select--;
                    if( select < 0)
                        select=0;
                    goaltime=totalclock+15L;
                }
                if( keystatus[LRIGHT] > 0 || keystatus[RRIGHT] > 0) {
                    TEMPSND();
                    select++;
                    if( select > 3)
                        select=3;
                    goaltime=totalclock+15L;
                }
                selected=select;
            }
            else {
                if( keystatus[LLEFT] > 0 || keystatus[RLEFT] > 0) {
                    TEMPSND();
                    select3=0;
                    goaltime=totalclock+15L;
                }
                if( keystatus[LRIGHT] > 0 || keystatus[RRIGHT] > 0) {
                    TEMPSND();
                    select3=1;
                    goaltime=totalclock+15L;
                }
                if(select3 == 0)
                    goreon=0;
                else
                    goreon=1;
            }
            if( keystatus[0x1c] > 0 || keystatus[0x9c] > 0) {
                exit=1;
                keystatus[0x1c]=keystatus[0x9c]=0;
            }
            if( keystatus[1] > 0 ) {
                exit=2;
                keystatus[1]=0;
            }
        } // IF

        } // WHILE

        if ( exit == 1 ) {
            switch(selected) {
            case 0:
            difficulty=1;
            break;
            case 1:
            difficulty=2;
            break;
            case 2:
            difficulty=3;
            break;
            case 3:
            difficulty=4;
            break;
            }
        }


}

void startnewgame(struct player *plr) {

    char tempshow2dsector[MAXSECTORS>>3];
    char tempshow2dwall[MAXWALLS>>3];
    char tempshow2dsprite[MAXSPRITES>>3];
    int i;

    if (netgame) {
        SND_StartMusic(mapon-1);
        goto skip;
    }
    if(loadedgame == 0) {
        sprintf(boardname,"level%d.map",mapon);
        setupboard(boardname);
        initplayersprite();
        cleanup();
        SND_StartMusic(mapon-1);
    }
    else if(loadedgame == 1) {
        loadplayerstuff();
            for(i=0;i<(MAXSECTORS>>3);i++) tempshow2dsector[i]=show2dsector[i];
            for(i=0;i<(MAXWALLS>>3);i++) tempshow2dwall[i]=show2dwall[i];
            for(i=0;i<(MAXSPRITES>>3);i++) tempshow2dsprite[i]=show2dsprite[i];
        setupboard(boardname);
            for(i=0;i<(MAXSECTORS>>3);i++) show2dsector[i]=tempshow2dsector[i];
            for(i=0;i<(MAXWALLS>>3);i++) show2dwall[i]=tempshow2dwall[i];
            for(i=0;i<(MAXSPRITES>>3);i++) show2dsprite[i]=tempshow2dsprite[i];
        loadedgame=0;
        SND_StartMusic(mapon-1);
    }
skip:
    if (plr->screensize < 320)
        permanentwritesprite(0,0,BACKGROUND,0,0,0,319,199,0);

    if (plr->screensize <= 320) {
        permanentwritesprite(0,200-46,NEWSTATUSBAR,0,0,0,319,199,0);
    }
    updatepics();

}

void loadgame(struct player *plr) {

    int select=0;
    int exit=0;
    int i;
    int goaltime;

    goaltime=totalclock+10L;

    for(i=0;i<MAXSAVEDGAMES;i++)
        if( !savedgamedat(i))
            strcpy(savedgamenames[i].name,"empty");

    while ( !exit ) {
        handleevents();

        menubackground();
        menuwritesprite(138,84,SAVENUMBERS,0,0,0);
        menuwritesprite(190,48,LOADPIC,0,0,0);

        for(i=0;i<MAXSAVEDGAMES;i++) {
            if( i == select )
                fancyfont(154,81+(i*17),THEFONT,savedgamenames[select].name,7);
            else
                fancyfont(154,81+(i*17),THEFONT,savedgamenames[i].name,0);
        }

        nextpage();

        if( totalclock >= goaltime ) {
            if ( keystatus[LUP] > 0 || keystatus[RUP] > 0) {
                select--;
                if( select < 0 )
                    select=4;
                goaltime=totalclock+15L;
            }
            if ( keystatus[LDN] > 0 || keystatus[RDN] > 0) {
                select++;
                if( select > 4 )
                    select=0;
                goaltime=totalclock+15L;
            }

            if ( keystatus[1] > 0 ) {
                exit=1;
                keystatus[1]=0;
            }

            if ( keystatus[0x1c] > 0 || keystatus[0x9c] > 0) {
                keystatus[0x1c]=keystatus[0x9c]=0;
                if( strcmp(savedgamenames[select].name,"empty") == 0 )
                    exit=0;
                else {
                    exit=2;
                    loadgo=1;
                }
            }
        }
    }

    if ( exit == 2 ) {
        keystatus[1]=keystatus[0x1c]=keystatus[0x9c]=0;
        sprintf(boardname,"svgm%d.map",select);
        sprintf(loadgamename,"svgn%d.dat",select);
        loadedgame=1;
        gameactivated=1;
        startnewgame(plr);
    }


}

void savegame(struct player *plr) {

    int exit=0;
    int i;
    int select=0;
    int goaltime;

    (void)plr;

    for(i=0;i<MAXSAVEDGAMES;i++)
        if( !savedgamedat(i))
            strcpy(savedgamenames[i].name,"EMPTY");

    goaltime=totalclock+10L;

    while ( !exit ) {
        handleevents();

        menubackground();
        menuwritesprite(138,84,SAVENUMBERS,0,0,0);
        menuwritesprite(188,50,SAVEPIC,0,0,0);

        for( i=0;i<MAXSAVEDGAMES;i++) {
            if(i == select)
                fancyfont(154,81+(i*17),THEFONT,savedgamenames[select].name,7);
            else
                fancyfont(154,81+(i*17),THEFONT,savedgamenames[i].name,0);
        }

        nextpage();

        if( totalclock >= goaltime ) {
            if( keystatus[LUP] > 0 || keystatus[RUP] > 0) {
                select--;
                if ( select < 0)
                    select=4;
                goaltime=totalclock+15L;
            }

            if( keystatus[LDN] > 0 || keystatus[RDN] > 0) {
                select++;
                if( select > 4 )
                    select=0;
                goaltime=totalclock+15L;
            }

            if( keystatus[1] > 0 ) {
                exit=1;
                keystatus[1]=0;
            }

            if( keystatus[0x1c] > 0 || keystatus[0x9c] > 0) {
                exit=2;
                typemessageleng = 0;
                keystatus[0x1c]=keystatus[0x9c]=0;
                savegametext(select);
            }
        }
    }

}


void savegametext(int select) {

    struct player *plr;

    int exit=0;
    int i, j;
    char tempbuf[40];
    char temp[40];

    int  typemessageleng=0;

    plr=&player[pyrn];

    keystatus[0x1c]=keystatus[0x9c]=0;

    for(i=0;i<128;i++)
        keystatus[i]=0;

    if( Bstrcasecmp(savedgamenames[select].name,"empty") == 0 ) {
        // Pre-fill so a keypad-only player can just press Enter.
        sprintf(temp,"map %d",mapon);
    }
    else {
        strcpy(temp,savedgamenames[select].name);
    }
    typemessageleng=(int)strlen(temp);

    while( !exit ) {
        handleevents();

        menubackground();
        menuwritesprite(138,84,SAVENUMBERS,0,0,0);
        menuwritesprite(188,50,SAVEPIC,0,0,0);

        for(i=0;i<MAXSAVEDGAMES;i++) {
            if( i == select ) {
                strcpy(tempbuf,temp);
                fancyfont(154,81+(i*17),THEFONT,tempbuf,7);
            }
            else {
                strcpy(tempbuf,savedgamenames[i].name);
                fancyfont(154,81+(i*17),THEFONT,tempbuf,0);
            }
        }
        nextpage();

        if (keystatus[0xe] > 0) {  // backspace
            if (typemessageleng > 0) {
                temp[typemessageleng]='\0';
                typemessageleng--;
                temp[typemessageleng]='\0';
            }
            else {
                typemessageleng=0;
                temp[0]='\0';
            }
            keystatus[0xe]=0;
        }
        if(typemessageleng < 10) {
            for(i=0;i<128;i++) {
                if(keystatus[i] > 0
                    && keystatus[0x0e] == 0    // keypressed not
                    && keystatus[1] == 0       //            esc
                    && keystatus[0x1c] == 0    //            enter l or r
                    && keystatus[0x9c] == 0) { //            backspace
                        for(j=0;j<41;j++) {
                            if(scantoasc[i] == ' ') {
                                continue;
                            }
                            else if(scantoasc[i] == fancy[j]) {
                                temp[typemessageleng]=fancy[j];
                                typemessageleng++;
                                temp[typemessageleng]='\0';
                                keystatus[i]=0;
                            }
                            else
                                keystatus[i]=0;
                        }
                }
            }
        }
        if( keystatus[1] > 0) {
            exit=1;
            keystatus[1]=0;
        }
        if ( keystatus[0x1c] > 0 || keystatus[0x9c] > 0) {
            if( typemessageleng > 0 ) {
                strcpy(savedgamenames[select].name,temp);
                sprintf(tempbuf,"svgm%d.map",select);
                saveboard(tempbuf,&plr->x,&plr->y,&plr->z,&plr->ang,&plr->sector);
                savedgamename(select);
            }
            else {
                sprintf(tempbuf,"svgm%d.map",select);
                saveboard(tempbuf,&plr->x,&plr->y,&plr->z,&plr->ang,&plr->sector);
                savedgamename(select);
            }
            exit=2;
            keystatus[0x1c]=keystatus[0x9c]=0;
        }
    }

    if( exit == 2 ) {
        keystatus[0x1c]=keystatus[0x9c]=0;
    }

}


int savedgamename(int gn) {

    struct player *plr;
    int  file;
    int  i;
    int tmpanimateptr[MAXANIMATES];

    plr=&player[0];

    plr->screensize=320;

    sprintf(tempbuf,"svgn%d.dat",gn);
    file = open(tempbuf,O_BINARY|O_TRUNC|O_CREAT|O_WRONLY,S_IREAD|S_IWRITE );

    if (file != -1)
    {
        write(file,savedgamenames[gn].name,sizeof(struct savedgame));
        write(file,&player[0],sizeof(struct player));
        write(file,&currweapon,sizeof(currweapon));
        write(file,&selectedgun,sizeof(selectedgun));
        write(file,&currentpotion,sizeof(currentpotion));
        write(file,&helmettime,sizeof(helmettime));
        write(file,&shadowtime,sizeof(shadowtime));
        write(file,&nightglowtime,sizeof(nightglowtime));
        write(file,&visibility,sizeof(visibility));
        write(file,&strongtime,sizeof(strongtime));
        write(file,&invisibletime,sizeof(invisibletime));
        write(file,&manatime,sizeof(manatime));
        write(file,&thunderflash,sizeof(thunderflash));
        write(file,&thundertime,sizeof(thundertime));

        write(file,&currentorb,sizeof(currentorb));
        write(file,&currweaponfired,sizeof(currweaponfired));
        write(file,&currweaponanim,sizeof(currweaponanim));
        write(file,&currweaponattackstyle,sizeof(currweaponattackstyle));
        write(file,&currweaponflip,sizeof(currweapon));
        write(file,&mapon,sizeof(mapon));

        write(file,&totalclock,sizeof(totalclock));
        write(file,&ototalclock,sizeof(ototalclock));
        write(file,&lockclock,sizeof(lockclock));

        //Warning: only works if all pointers are in sector structures!
        for(i=MAXANIMATES-1;i>=0;i--)
            tmpanimateptr[i] = (int)((intptr_t)animateptr[i]-(intptr_t)sector);
        write(file,tmpanimateptr,MAXANIMATES<<2);

        write(file,animategoal,MAXANIMATES<<2);
        write(file,animatevel,MAXANIMATES<<2);
        write(file,&animatecnt,4);

        write(file,show2dsector,MAXSECTORS>>3);
        write(file,show2dwall,MAXWALLS>>3);
        write(file,show2dsprite,MAXSPRITES>>3);
        write(file,&automapping,1);
        write(file,&shieldpoints,2);
        write(file,&vampiretime,2);
        write(file,&poisoned,2);
        write(file,&poisontime,2);

        close(file);
        return 1;
    }
    else
        return 0;



}

int savedgamedat(int gn) {

    int     fh=0;
    char    fname[20];
    char    fsname[20];
    ssize_t nr=0;

    sprintf(fname,"svgm%d.map",gn);

    sprintf(fsname,"svgn%d.dat",gn);

    if( access(fname, F_OK)!=0 )
        return 0;

    if( access(fsname, F_OK)!=0 )
        return 0;

    fh = open(fsname, O_RDONLY | O_BINARY);

    if( fh<0 )
        return 0;

    nr=read(fh, savedgamenames[gn].name, sizeof(struct savedgame));

    close(fh);

    if( nr != sizeof(struct savedgame) )
        return 0;

    return 1;

}

void loadplayerstuff(void) {

    int fh;
    int i;
    int tmpanimateptr[MAXANIMATES];

    fh=open(loadgamename, O_RDONLY | O_BINARY);

    read(fh, savedgamenames[0].name, sizeof(struct savedgame));
    read(fh, &player[0],sizeof(struct player));
    read(fh,&currweapon,sizeof(currweapon));
    read(fh,&selectedgun,sizeof(selectedgun));
    read(fh,&currentpotion,sizeof(currentpotion));
    read(fh,&helmettime,sizeof(helmettime));
    read(fh,&shadowtime,sizeof(shadowtime));
    read(fh,&nightglowtime,sizeof(nightglowtime));
    read(fh,&visibility,sizeof(visibility));
    read(fh,&strongtime,sizeof(strongtime));
    read(fh,&invisibletime,sizeof(invisibletime));
    read(fh,&manatime,sizeof(manatime));
    read(fh,&thunderflash,sizeof(thunderflash));
    read(fh,&thundertime,sizeof(thundertime));

    read(fh,&currentorb,sizeof(currentorb));
    read(fh,&currweaponfired,sizeof(currweaponfired));
    read(fh,&currweaponanim,sizeof(currweaponanim));
    read(fh,&currweaponattackstyle,sizeof(currweaponattackstyle));
    read(fh,&currweaponflip,sizeof(currweaponflip));
    read(fh,&mapon,sizeof(mapon));

    read(fh,&totalclock,sizeof(totalclock));
    read(fh,&ototalclock,sizeof(ototalclock));
    read(fh,&lockclock,sizeof(lockclock));

        //Warning: only works if all pointers are in sector structures!
    read(fh,tmpanimateptr,MAXANIMATES<<2);

    for(i=MAXANIMATES-1;i>=0;i--)
        animateptr[i] = (int *)(tmpanimateptr[i]+(intptr_t)sector);

    read(fh,animategoal,MAXANIMATES<<2);
    read(fh,animatevel,MAXANIMATES<<2);
    read(fh,&animatecnt,4);

    read(fh,show2dsector,MAXSECTORS>>3);
    read(fh,show2dwall,MAXWALLS>>3);
    read(fh,show2dsprite,MAXSPRITES>>3);
    read(fh,&automapping,1);
    read(fh,&shieldpoints,2);
    read(fh,&vampiretime,2);
    read(fh,&poisoned,2);
    read(fh,&poisontime,2);

    close(fh);

}

/***************************************************************************
 *   screen effects for TEKWAR follow...fades, palette stuff, etc..        *
 *                                                                         *
 *                                                     12/15/94 Jeff S.    *
 ***************************************************************************/



#define   MESSIAHRANDOMKEY    215
#define   LEDRANDOMKEY        10

char      forcemessiah=0;
int      messcnt;
int      ledcnt;
char      ledflash;
char      tremors;
char      dofadein=0;

#define   DEADTIME       2   // # minutes of nothing happening
#define   FLASHINTERVAL  20

int      passlock,lastastep,lastbstep,astep,bstep;

extern char pee;
extern char flashflag;

void screenfx(struct player *plr) {
    (void)plr;

 return;
}


#define   MAXSTRLEN      30

//
// (extern asm template)
//
// extern int near asm_main (int *parmeter1, int parameter2);
// Extern must be EXACT prototype.
//
//  #pragma aux asm_main "*_"             /* Define the auxilary function. */ \
//    parm caller     [eax] [ebx]         /* Calling parameters.           */ \
//    value           [eax]               /* Return value.                 */ \
//    modify          [ecx]; // Non parameter registers that will be altered.

void
clearpal(void)
{
    debugprintf("clearpal()\n");
}


char  palette1[256][3],palette2[256][3];

void
getpalette(char *palette)
{
    (void)palette;
    debugprintf("getpalette()\n");
}

void
fillpalette(int red, int green, int blue)
{
    (void)red; (void)green; (void)blue;
    debugprintf("fillpalette()\n");
}


char      foggy=0;

void
fadeout(int start, int end, int red, int green, int blue, int steps)
{
    int      i,j,orig,delta;
    char      *origptr,*newptr;

    getpalette(&palette1[0][0]);
    memcpy(palette2,palette1,768);

    for( i=0; i<steps; i++ ) {
        origptr=&palette1[start][0];
        newptr=&palette2[start][0];
        for( j=start; j<=end; j++ ) {
            orig = *origptr++;
            delta = red-orig;
            *newptr++ = orig + delta * i / steps;
            orig = *origptr++;
            delta = green-orig;
            *newptr++ = orig + delta * i / steps;
            orig = *origptr++;
            delta = blue-orig;
            *newptr++ = orig + delta * i / steps;
        }

        //asmsetpalette(&palette2[0][0]);
    }

      if( foggy == 0 )
        fillpalette(red,green,blue);

 return;
}


void
fadein(int start, int end, int steps)
{
    int  i,j,delta;

      if( steps == 0 ) {
             return;
      }

    getpalette(&palette1[0][0]);
    memcpy(&palette2[0][0],&palette1[0][0],sizeof(palette1));

    start *= 3;
    end = end*3+2;

      // fade through intermediate frames
    for( i=0; i<steps; i++ ) {
        for( j=start; j<=end; j++ ) {
            delta=palette[j]-palette1[0][j];
            palette2[0][j]=palette1[0][j] + delta * i / steps;
        }

        //asmsetpalette(&palette2[0][0]);
    }

      // final color
    //asmsetpalette(palette);

      dofadein=0;
      //clearkeys();
}


void
fog1(void)
{
      if( foggy == 0 ) {
             foggy=1;
             fadeout(1,254,8,8,10,2);
      }
      else {
             foggy=0;
             fadein(0,255,2);
      }
}


void
fog2(void)
{
      unsigned char *lookptr;

      lookptr=palookup[0];
      palookup[0]=palookup[1];
      palookup[1]=lookptr;
}

void
makefxlookups(void)
{
      unsigned char palbuf[256];
      short     i;

      for( i=0; i<256; i++ )
             palbuf[i]=*(palookup[0]+i);

      makepalookup(1, palbuf, 60,60,60,1);
}



#define   NUMWHITESHIFTS      3
#define   WHITESTEPS          20
#define   WHITETICS           6

#define   NUMREDSHIFTS        4
#define   REDSTEPS            8

#define   NUMGREENSHIFTS      4
#define   GREENSTEPS          8

#define   NUMBLUESHIFTS       4
#define   BLUESTEPS           8

unsigned char whiteshifts[NUMREDSHIFTS][768];
unsigned char redshifts[NUMREDSHIFTS][768];
unsigned char greenshifts[NUMGREENSHIFTS][768];
unsigned char blueshifts[NUMBLUESHIFTS][768];

int       redcount,whitecount,greencount,bluecount;
char      palshifted;


void
initpaletteshifts(void)
{
    unsigned char *workptr,*baseptr;
    int       i,j,delta;

    for( i=1; i<=NUMREDSHIFTS; i++ ) {
        workptr=(unsigned char *)&redshifts[i-1][0];
        baseptr=&palette[0];
        for( j=0; j<=255; j++) {
            delta=64-*baseptr;
            *workptr++=*baseptr++ + delta * i / REDSTEPS;
            delta=-*baseptr;
            *workptr++=*baseptr++ + delta * i / REDSTEPS;
            delta=-*baseptr;
            *workptr++=*baseptr++ + delta * i / REDSTEPS;
        }
    }

    for( i=1; i<=NUMWHITESHIFTS; i++ ) {
        workptr=&whiteshifts[i-1][0];
        baseptr=&palette[0];
        for( j=0; j<=255; j++ ) {
            delta = 64-*baseptr;
            *workptr++ = *baseptr++ + delta * i / WHITESTEPS;
            delta = 62-*baseptr;
            *workptr++ = *baseptr++ + delta * i / WHITESTEPS;
            delta = 0-*baseptr;
            *workptr++ = *baseptr++ + delta * i / WHITESTEPS;
        }
    }

    for( i=1; i<=NUMGREENSHIFTS; i++) {
        workptr=&greenshifts[i-1][0];
        baseptr=&palette[0];
        for( j=0; j<=255; j++) {
            delta=-*baseptr;
            *workptr++=*baseptr++ + delta * i / GREENSTEPS;
            delta=64-*baseptr;
            *workptr++=*baseptr++ + delta * i / GREENSTEPS;
            delta=-*baseptr;
            *workptr++=*baseptr++ + delta * i / GREENSTEPS;
        }
    }

    for( i=1; i<=NUMBLUESHIFTS; i++) {
        workptr=&blueshifts[i-1][0];
        baseptr=&palette[0];
        for( j=0; j<=255; j++) {
            delta=-*baseptr;
            *workptr++=*baseptr++ + delta * i / BLUESTEPS;
            delta=-*baseptr;
            *workptr++=*baseptr++ + delta * i / BLUESTEPS;
            delta=64-*baseptr;
            *workptr++=*baseptr++ + delta * i / BLUESTEPS;
        }
    }


 return;
}

void
startgreenflash(int greentime)
{
    greencount=0;

    greencount+=greentime;

    if( greencount < 0 ) {
        greencount=0;
    }

}

void
startblueflash(int bluetime)
{
    bluecount=0;

    bluecount+=bluetime;

    if( bluecount < 0 ) {
        bluecount=0;
    }

}


void
startredflash(int damage)
{

      redcount=0;

      redcount+=damage;

      if( redcount < 0 ) {
             redcount=0;
      }
}

void
startwhiteflash(int bonus)
{
      whitecount = 0;

      whitecount+=bonus;

      if( whitecount < 0 ) {
             whitecount=0;
      }

}


void
updatepaletteshifts(void)
{
      int   red,white,green,blue;

    if (whitecount)
    {
        white = whitecount/WHITETICS +1;
        if (white>NUMWHITESHIFTS)
            white = NUMWHITESHIFTS;
        whitecount -= TICSPERFRAME;
        if (whitecount < 0)
            whitecount = 0;
    }
    else {
        white = 0;
      }

    if (redcount)
    {
        red = redcount/10 +1;
        if (red>NUMREDSHIFTS)
            red = NUMREDSHIFTS;
        redcount -= TICSPERFRAME;
        if (redcount < 0)
            redcount = 0;
    }
    else {
        red = 0;
      }

    if (greencount)
    {
        green = greencount/10 +1;
        if (green>NUMGREENSHIFTS)
            green = NUMGREENSHIFTS;
        greencount -= TICSPERFRAME;
        if (greencount < 0)
            greencount = 0;
    }
    else {
        green = 0;
      }

    if (bluecount)
    {
        blue = bluecount/10 +1;
        if (blue>NUMBLUESHIFTS)
            blue = NUMBLUESHIFTS;
        bluecount -= TICSPERFRAME;
        if (bluecount < 0)
            bluecount = 0;
    }
    else {
        blue = 0;
      }

    if( red ) {
#if USE_POLYMOST && USE_OPENGL
        if (getrendermode() >= 3) setpalettefade(64,0,0,64 * red / REDSTEPS);
        else
#endif
        setbrightness(gbrightness,&redshifts[red-1][0],0);
        palshifted = 1;
    }
    else if( white ) {
#if USE_POLYMOST && USE_OPENGL
        if (getrendermode() >= 3) setpalettefade(64,62,0,64 * white / WHITESTEPS);
        else
#endif
        setbrightness(gbrightness,&whiteshifts[white-1][0],0);
        palshifted = 1;
    }
    else if( green ) {
#if USE_POLYMOST && USE_OPENGL
        if (getrendermode() >= 3) setpalettefade(0,64,0,64 * green / GREENSTEPS);
        else
#endif
        setbrightness(gbrightness,&greenshifts[green-1][0],0);
        palshifted=1;
    }
    else if( blue ) {
#if USE_POLYMOST && USE_OPENGL
        if (getrendermode() >= 3) setpalettefade(0,0,64,64 * blue / BLUESTEPS);
        else
#endif
        setbrightness(gbrightness,&blueshifts[blue-1][0],0);
        palshifted=1;
    }

    else if( palshifted ) {
#if USE_POLYMOST && USE_OPENGL
        if (getrendermode() >= 3) setpalettefade(0,0,0,0);
        else
#endif
        setbrightness(gbrightness,palette,0);  // back to normal
        palshifted = 0;
    }

 return;
}


void
finishpaletteshifts(void)
{
    if( palshifted == 1 ) {
        palshifted = 0;
        //asmsetpalette(&palette[0]);
    }

 return;
}

#if 0
void clearkeys(void) {

      memset(keystatus, 0, sizeof(keystatus));

 //return;
}
#endif


//JUST USING THIS FOR NOW
void TEMPSND(void) {
SND_Sound( rand()%60 );
}

void cleanup(void) {

    if( difficulty > 1 ) {
        currweapon=1;
        selectedgun=1;
    }
    else {
        currweapon=4;
        selectedgun=4;
    }
    currentpotion=0;
    helmettime=-1;
    shadowtime=-1;
    nightglowtime=-1;
    strongtime=-1;
    invisibletime=-1;
    manatime=-1;
    currentorb=0;
    currweaponfired=3;
    currweaponanim=0;
    currweaponattackstyle=0;
    currweaponflip=0;

}


enum configverb {
    init = 0,
    increase = 1,
    decrease = -1,
    draw = -2,
    activate = -3,
};

static const char *configitem_setvolume(enum configverb verb, int source) {
    static char digistr[16]={0}, midistr[16]={0};
    switch (verb) {
        case increase:
        case decrease: {
            int vol = source == DIGI ? digilevel : musiclevel;
            vol = max(1, min(16, vol + (int)verb));
            SND_Mixer(source, vol);
            if (source == DIGI) {
                digilevel = vol;
                SND_Sound(10);
                digistr[0]=0;
            } else {
                musiclevel = vol;
                midistr[0]=0;
            }
            break;
        }
        case draw:
            if (source == DIGI) {
                if (!digistr[0]) snprintf(digistr,sizeof(digistr),"%d",digilevel);
                return digistr;
            } else {
                if (!midistr[0]) snprintf(midistr,sizeof(midistr),"%d",musiclevel);
                return midistr;
            }
            break;
        default: break;
    }
    return NULL;
};

static const char *configitem_videomode(enum configverb verb, int param) {
    static char displaystr[64]={0}, colourstr[64]={0}, resstr[64]={0};
    static int sel = -1;
    int rx, ry;
    switch (verb) {
        case init: {
            rx = xres, ry = yres;
            sel = checkvideomode(&rx, &ry, bpp, fullscreen, 0);
            break;
        }
        case increase:
        case decrease: {
            int newsel = sel;
            int vs = validmode[sel].validmodeset;
            switch (param) {
                case 0: // Display.
                    if ((int)verb < 0) vs = validmodeset[vs].prevfsmodeset;
                    else if ((int)verb > 0) vs = validmodeset[vs].nextfsmodeset;
                    if (vs < 0) vs = validmode[newsel].validmodeset;
                    break;
                case 1: // Colour.
                    if ((int)verb < 0) vs = validmodeset[vs].prevbppmodeset;
                    else if ((int)verb > 0) vs = validmodeset[vs].nextbppmodeset;
                    if (vs < 0) vs = validmode[newsel].validmodeset;
                    break;
                case 2: // Resolution.
                    newsel += (int)verb;
                    if (newsel < validmodeset[vs].firstmode) newsel = validmodeset[vs].firstmode;
                    else if (newsel > validmodeset[vs].lastmode) newsel = validmodeset[vs].lastmode;
                    break;
                default: return NULL;
            }

            rx = validmode[newsel].xdim;
            ry = validmode[newsel].ydim;
            newsel = checkvideomode(&rx, &ry, validmodeset[vs].bpp,
                SETGAMEMODE_FULLSCREEN(validmodeset[vs].display, validmodeset[vs].fs), 1);
            if (newsel >= 0) {
                sel = newsel;
                displaystr[0] = colourstr[0] = resstr[0] = 0;
            }
            break;
        }
        case activate: {
            fullscreen = SETGAMEMODE_FULLSCREEN(validmode[sel].display,validmode[sel].fs);
            xdimgame = validmode[sel].xdim;
            ydimgame = validmode[sel].ydim;
            bppgame = validmode[sel].bpp;
            setup3dscreen();
            break;
        }
        case draw:
            switch (param) {
                case 0:
                    if (!displaystr[0]) {
                        if (!validmode[sel].fs) strcpy(displaystr, "Windowed");
                        else if (displaycnt > 1) {
                            int l = snprintf(displaystr, sizeof(displaystr), "%d: %s", validmode[sel].display,
                                getdisplayname(validmode[sel].display));
                            if (l > 12) strcpy(&displaystr[12-3], "...");
                        }
                        else strcpy(displaystr, "Fullscreen");
                    }
                    return displaystr;
                case 1:
                    if (!colourstr[0]) snprintf(colourstr, sizeof(colourstr), "%d-bpp", validmode[sel].bpp);
                    return colourstr;
                case 2:
                    if (!resstr[0]) snprintf(resstr, sizeof(resstr), "%dx%d", validmode[sel].xdim, validmode[sel].ydim);
                    return resstr;
            }
        default: break;
    }
    return NULL;
};

static const char *configitem_setkeys(enum configverb verb, int param) {
    extern const int defaultkeys[NUMKEYS];
    extern const int modernkeys[NUMKEYS];
    if (verb==activate) {
        if (param == 0) memcpy(keys,defaultkeys,sizeof(keys));
        else if (param == 1) memcpy(keys,modernkeys,sizeof(keys));
    }
    return NULL;
};

static const char *configitem_showosd(enum configverb verb, int param) {
    (void)param;
    if (verb==activate) OSD_ShowDisplay(1);
    return NULL;
}

void configmenu(void) {
    enum menuitemtype {
        spacer,
        inttoggle,
        callback,
    };
    static const struct {
        enum menuitemtype type;
        const char *label;
        union {
            struct {
                int *value;
            } inttoggle;
            struct {
                const char * (*func)(enum configverb,int);
                int param;
            } callback;
        } value;
    } items[] = {
        {
            .type = callback,
            .label = "Sound volume",
            .value = { .callback = { configitem_setvolume, DIGI } }
        },
        {
            .type = callback,
            .label = "Music volume",
            .value = { .callback = { configitem_setvolume, MIDI } }
        },
        { .type = spacer },
        {
            .type = callback,
            .label = "Display",
            .value = { .callback = { configitem_videomode, 0 } }
        },
        {
            .type = callback,
            .label = "Colour",
            .value = { .callback = { configitem_videomode, 1 } }
        },
        {
            .type = callback,
            .label = "Resolution",
            .value = { .callback = { configitem_videomode, 2 } }
        },
        { .type = spacer },
        {
            .type = inttoggle,
            .label = "Mouse look toggle",
            .value = { .inttoggle = { &mouselookmode } }
        },
        { .type = spacer },
        {
            .type = callback,
            .label = "Set default keys (arrows movement)",
            .value = { .callback = { configitem_setkeys, 0 } }
        },
        {
            .type = callback,
            .label = "Set modern keys (WASD movement)",
            .value = { .callback = { configitem_setkeys, 1 } }
        },
        { .type = spacer },
        {
            .type = callback,
            .label = "Show console",
            .value = { .callback = { configitem_showosd, 0 } }
        },
    };

    int delaytime=totalclock+10, item, select=0, y;

    for (item=0; item<(int)Barraylen(items); item++) {
        if (items[item].type == callback)
            (void)items[item].value.callback.func(init, items[item].value.callback.param);
    }

    while (1) {
        handleevents();
        OSD_DispatchQueued();

        if (keystatus[1]) {
            keystatus[1]=0;
            break;
        }
        if (totalclock >= delaytime) {
            enum configverb verb=init;
            if (keystatus[LUP] || keystatus[RUP]) {
                delaytime=totalclock+15;
                do select = max(0, select-1);
                while (select > 0 && items[select].type == spacer);
            }
            if (keystatus[LDN] || keystatus[RDN]) {
                delaytime=totalclock+15;
                do select = min((int)Barraylen(items)-1, select+1);
                while (select < (int)Barraylen(items)-1 && items[select].type == spacer);
            }
            switch (items[select].type) {
                case callback:
                    if (keystatus[LLEFT] || keystatus[RLEFT]) verb=decrease;
                    else if (keystatus[LRIGHT] || keystatus[RRIGHT]) verb=increase;
                    // fallthrough
                case inttoggle:
                    if (keystatus[0x1c]) verb=activate, keystatus[0x1c]=0;
                    break;
                default: break;
            }
            if (verb != init) {
                delaytime=totalclock+20;
                switch (items[select].type) {
                    case inttoggle:
                        *items[select].value.inttoggle.value = !*items[select].value.inttoggle.value;
                        break;
                    case callback:
                        items[select].value.callback.func(verb, items[select].value.callback.param);
                        break;
                    default: break;
                }
            }
        }

        clearallviews(0);
        if (svga) svgafullscreenpic(SVGAMENU, SVGAMENU2);
        rotatesprite(svgaxoff,0<<15,svgascale,0,TITLEPIC,0, 0,svgastat,0,0,xdim-1,ydim-1);

        y=24;
        for (item=0; item<(int)Barraylen(items); item++) {
            if (items[item].type == spacer) {
                y+=6;
                continue;
            }
            printext256((svgaxoff>>16)+32,y, item==select ? 237 : 29, -1, items[item].label, 2);
            switch (items[item].type) {
                case spacer: break;
                case inttoggle: {
                    int val = *items[item].value.inttoggle.value;
                    printext256((svgaxoff>>16)+200,y, item==select ? 125 : 29, -1, val ? "On":"Off", 2);
                    break;
                }
                case callback: {
                    const char *str = items[item].value.callback.func(draw, items[item].value.callback.param);
                    if (str) printext256((svgaxoff>>16)+200,y, item==select ? 125 : 29, -1, str, 2);
                    break;
                }
            }
            y+=15;
        }

        nextpage();
    }
}
