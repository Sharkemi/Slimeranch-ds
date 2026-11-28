/*
 * SLIME RANCH DS - prototipo 3D en PRIMERA PERSONA (version 13)
 *
 *  Mundo abierto continuo (sin teletransportes):
 *    - terreno irregular con colinas, rocas y un anillo de montanas
 *    - el mundo se "carga" y "descarga" por trozos alrededor de ti
 *    - el rancho es una cuenca cerrada con UNA sola puerta al norte
 *  Rancho: mercado, casa y 6 parcelas. Cada parcela tiene un boton:
 *    SELECT cerca del boton abre el menu de construccion (pantalla tactil):
 *    Corral (slimes), Huerto (cultivos) o Silo.
 *  Slimes con saciedad (hambre 0-100%), cultivos y comida silvestre
 *
 * Controles:
 *   D-pad    mover (arriba/abajo = adelante/atras, izq/der = lado)
 *   Y / A    girar izquierda / derecha
 *   X / B    mirar arriba / abajo
 *   L        saltar
 *   R        aspirar (mantener): slimes, comida, plorts y cosechas
 *   Pantalla tactil:
 *       tocar un slot            = elegirlo
 *       tocar fuera de los slots = disparar el slot elegido (mantener = rafaga)
 *   START    pasar al siguiente slot (alternativa a tocar)
 *   SELECT   activar el boton de una parcela (cerca de ella) / cerrar el menu
 *
 * Reglas:
 *   Un slime solo come si su hambre llega al 33%. Cada comida baja 33%.
 *   Parcelas (solo en el rancho): dispara una Baya o una Raiz sobre la tierra
 *   oscura para plantarla. Cuando crece, aspira para cosechar.
 *   En la pradera hay arbustos de Bayas y Raices silvestres.
 *   Lo que esta dentro del rancho se queda ahi; lo que sueltes lejos, fuera
 *   del rancho, desaparece cuando te alejas mucho.
 *
 * Pantalla superior: juego en 3D. Pantalla inferior: mochila y dinero.
 *
 * Requiere devkitPro + libnds (paquete nds-dev).
 */

#include <nds.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* Las versiones nuevas de libnds ya no traen el tipo f32 (punto fijo 20.12) */
#ifndef F32_DEFINIDO
#define F32_DEFINIDO
typedef int f32;
#endif

/* ------------------------------------------------------------------ */
/* Constantes                                                          */
/* ------------------------------------------------------------------ */

/* Angulos: 32768 = vuelta completa (formato de libnds) */
#define ANG(d)        ((d) * 32768 / 360)
#define I2F(n)        ((n) * 4096)          /* entero -> f32 (4.12) */
#define F2I(v) ((v) >> 12)
#define SH(c, p)      ((c) * (p) / 100)     /* oscurecer componente */

#define MAX_SLIMES    24
#define MAX_ITEMS     40                    /* comida y plorts sueltos en el mundo */
#define MAX_WILD      8 
#define MAX_HENS      5                     /* gallinas silvestres a la vez */                    /* slimes silvestres a la vez */
#define MAX_OBJS      200                   /* arboles y rocas cargados */
#define NUM_PLOTS     8                     /* parcelas del rancho */
#define SPOTS_PER     1                     /* un huerto = una sola planta */
#define NUM_SPOTS     (NUM_PLOTS * SPOTS_PER)
#define FIRST_WILD    NUM_SPOTS             /* de aqui en adelante: plantas silvestres */
#define MAX_PLANTS    (NUM_SPOTS + 20)
#define NUM_SLOTS     4
#define STACK_MAX     20
#define NUM_TYPES     6                     /* tipos de slime (y de plort) */
#define NUM_FOODS     3                     /* tipos de comida: fruta, verdura y carne */
#define NUM_CROPS     2                     /* de esas, las que se siembran (fruta y verdura) */

/* Identificadores de objeto (lo que cabe en la mochila) */
#define ITEM_SLIME0   0                                 /* 0..2 slimes */
#define ITEM_FOOD0    (ITEM_SLIME0 + NUM_TYPES)         /* 3..4 comidas */
#define ITEM_PLORT0   (ITEM_FOOD0 + NUM_FOODS)          /* 5..7 plorts */
#define NUM_ITEMS     (ITEM_PLORT0 + NUM_TYPES)
#define IS_SLIME(k)   ((k) < ITEM_FOOD0)
#define IS_FOOD(k)    ((k) >= ITEM_FOOD0 && (k) < ITEM_PLORT0)
#define IS_PLORT(k)   ((k) >= ITEM_PLORT0)

/* Mundo: una rejilla de alturas de 57 x 57 puntos, uno cada 4 unidades */
#define WORLD_HALF    160                   /* el mundo va de -160 a +160 */
#define CELL          4
#define GRID_N        81
#define GRID_OFF      40
#define PLAY_X        140                   /* zona jugable: las montanas empiezan fuera */
#define PLAY_ZC       -26
#define PLAY_ZH       114
#define LIMIT         154                   /* tope para el jugador y los objetos */

/* Rancho: rectangulo x de -30 a 30, z de 32 a 80, puerta en el lado norte */
#define RANCH_HX      30
#define RANCH_Z0      32
#define RANCH_Z1      80
#define GATE_HALF     7                     /* ancho del paso entre las montanas */
#define WALL_M        3                     /* el muro invisible esta al pie de la montana */
#define FENCE_T       floattof32(0.35)      /* medio grosor de la cerca */
#define FENCE_H       floattof32(1.15)      /* lo bajo que vuela algo para chocar con ella */

/* Rancho: mercado, casa y parcelas */
#define MKT_X         I2F(-14)
#define MKT_Z         I2F(46)
#define MKT_R         floattof32(2.1)
#define HOUSE_X       I2F(14)
#define HOUSE_Z       I2F(44)
#define HOUSE_R       floattof32(2.4)
#define SELL_X        (MKT_X + floattof32(1.6))   /* panel de venta, cara este */
#define SELL_R        floattof32(1.5)
#define SELL_Y0       floattof32(0.4)
#define SELL_Y1       floattof32(2.6)
#define SPOT_HALF     floattof32(2.0)       /* medio ancho del cuadro de siembra */
#define PAD_HALF      5                     /* la parcela mide 10 x 10 */
#define BTN_DZ        floattof32(5.8)       /* el boton esta al norte de la parcela */
#define BTN_R         floattof32(3.5)       /* distancia para poder activarlo */

/* Parcelas: que hay construido */
#define PLOT_EMPTY    0
#define PLOT_CORRAL   1
#define PLOT_GARDEN   2
#define PLOT_SILO     3
#define NUM_BUILDS    3
#define START_MONEY   250

/* Cultivos */
#define GROW_PLOT     1200                  /* cuadros que tarda en crecer una parcela */
#define BERRY_MAX     3
#define BERRY_REGROW  600
#define WILD_REGROW   2400
#define HARV_R        I2F(4)                /* alcance para cosechar */
#define HARVEST_CD    14

#define PLAYER_SPEED  floattof32(0.12)
#define SPRINT_SPEED  floattof32(0.20)       /* corriendo */
#define ENERGY_MAX    900
#define ENERGY_COOL   40                    /* cuadros sin gastar antes de recuperar */
#define ENERGY_TIRED  200                   /* agotado: no corre hasta recuperar esto */
#define PLAYER_R      floattof32(0.35)
#define SLIME_R       floattof32(0.45)
#define SLIME_H       floattof32(0.7)       /* alto para choques entre slimes */
#define SLIME_CY      floattof32(0.3)       /* altura del centro de un slime */
#define ITEM_R        floattof32(0.15)
#define ITEM_CY       floattof32(0.2)
#define ITEM_COL      floattof32(0.42)      /* distancia de choque entre objetos */
#define TREE_R        floattof32(0.7)
#define BUSH_R        floattof32(0.55)
#define EYE_H         floattof32(1.25)      /* altura de los ojos */
#define MAX_CLIMB     floattof32(0.075)     /* cuanto puede subir el terreno por paso */
#define STEP_DOWN     floattof32(0.30)      /* mas que esto de bajada = caida */
#define SLIME_CLIMB   floattof32(0.06)

#define GRAVITY       floattof32(-0.02)     /* slimes y objetos */
#define PLAYER_GRAV   floattof32(-0.011)    /* jugador: gravedad lunar */
#define JUMP_VY       floattof32(0.19)      /* salto: ~1.6 de alto, ~34 cuadros */
#define HOP_VY        floattof32(0.20)
#define HOP_SPEED     floattof32(0.07)

/* Aspiradora */
#define VAC_RANGE     I2F(5)
#define VAC_CONE      floattof32(0.6)       /* coseno del semi-angulo (~53 grados) */
#define VAC_PULL      floattof32(0.16)      /* velocidad de succion hacia la boquilla */
#define NOZ_X         floattof32(0.367)     /* punta de la boquilla, en espacio de camara */
#define NOZ_Y         floattof32(-0.41)
#define NOZ_Z         floattof32(-1.507)
#define NOZ_CAPTURE   floattof32(0.5)       /* se traga lo que llega a esta distancia */
#define BUMP_SPEED    floattof32(0.17)      /* rebote contra ti con la mochila llena */
#define BUMP_VY       floattof32(0.16)
#define BUMP_IGNORE   28                    /* cuadros que lo rebotado ignora la aspiradora */
#define ABSORB_FRAMES 14                    /* animacion de la boquilla al tragar */
#define FIRE_FRAMES   9                     /* animacion de la boquilla al disparar */

#define FIRE_SPEED    floattof32(0.38)      /* velocidad del disparo */
#define FIRE_LIFT     floattof32(0.04)      /* empujoncito extra hacia arriba */
#define FIRE_COOLDOWN 12                    /* cuadros entre disparos */

#define BOUNCE_MIN    floattof32(0.07)      /* por debajo de esto ya no rebota */
#define BOUNCE_DAMP   floattof32(0.5)       /* fraccion de velocidad vertical que conserva */
#define BOUNCE_HDAMP  floattof32(0.75)      /* fraccion de velocidad horizontal que conserva */
#define ITEM_DAMP     floattof32(0.4)       /* rebote de comida y plorts */
#define ITEM_BOUNCE   floattof32(0.10)      /* rebote de un objeto que choca con un slime */
#define NUDGE_SPEED   floattof32(0.08)      /* empujon a algo que esta quieto */
#define NUDGE_VY      floattof32(0.12)

/* Slimes: comer y saciedad (100% = 6000 cuadros, unos 100 segundos) */
#define SEEK_R        I2F(6)                /* los slimes huelen la comida a esta distancia */
#define EAT_R         floattof32(0.85)      /* distancia a la que un slime se come la comida */
#define EAT_DY        floattof32(1.0)       /* diferencia de altura maxima para comer */
#define DIGEST_FRAMES 100                   /* cuadros desde que come hasta soltar el plort */
#define PLORT_GAP     22                    /* cuadros entre dos plorts seguidos */
#define HUNGER_MAX    6000                  /* 100% */
#define HUNGER_EAT    2000                  /* 33.33%: solo come con esta hambre o mas */
#define HUNGER_FOOD   2000                  /* cuanto baja el hambre con cada comida */
#define HUNGER_START  3000

/* Carga y descarga del mundo */
#define CHUNK_SHIFT   16                    /* trozos de 16 x 16 unidades */
#define CHUNK_R       2                     /* se cargan 5 x 5 trozos alrededor del jugador */
#define ACTIVE_R      64                    /* mas lejos, lo del rancho se congela */
#define DESPAWN_R     46                    /* mas lejos, lo de afuera desaparece */
#define DRAW_R        32                    /* distancia maxima de dibujo */
#define FOG_D0SQ      196                   /* la niebla empieza a 14 unidades */
#define FOG_D1SQ      1156                  /* y es total a 34 */

#define CAM_TURN      260
#define CAM_PITCH     140                   /* mirar arriba/abajo */
#define PITCH_LIM     ANG(55)

/* Zona tactil de los slots: cada uno ocupa 16 px de alto, desde y = 40 */
#define TOUCH_Y0      40
#define TOUCH_H       16

/* Marco del boton de disparo en la pantalla inferior (30 caracteres) */
#define BOX_LINE      "+----------------------------+"
#define BOX_TEXT      "|   TOCA AQUI PARA DISPARAR  |"

/* ------------------------------------------------------------------ */
/* Datos                                                               */
/* ------------------------------------------------------------------ */

typedef struct {
    int active;
    int type;
    f32 x, y, z;     /* y es la altura sobre el terreno */
    f32 vx, vy, vz;
    int heading;
    int timer;
    int sucked;
    int wob;
    int thrown;      /* disparado o rebotado: rebota al caer */
    int ignoreVac;   /* cuadros que ignora la aspiradora */
    int digest;      /* cuadros que faltan para soltar el siguiente plort */
    int owed;        /* plorts que todavia debe soltar */
    int hunger;      /* 0..HUNGER_MAX */
    int bumped;      /* rebotado por la aspiradora: sigue sujeto a la barrera del corral */
} Slime;

/* Comida o plort suelto en el mundo */
typedef struct {
    int active;
    int kind;        /* ITEM_FOOD0.. o ITEM_PLORT0.. */
    f32 x, y, z;     /* y es la altura sobre el terreno */
    f32 vx, vy, vz;
    int sucked;
    int ignoreVac;
    int spin;
    int heading;     /* gallinas: hacia donde miran */
    int timer;       /* gallinas: cuadros para el siguiente saltito */
} Item;

typedef struct {
    int item;        /* ITEM_* */
    int count;
    int hsum;        /* suma del hambre de los slimes guardados aqui */
} Slot;

/* Arbol o roca (cargados por trozos) */
#define OBJ_TREE 0
#define OBJ_ROCK 1
#define OBJ_PILLAR 2                 /* columna de las ruinas */
typedef struct {
    f32 x, z, gy, r;
    int kind;
    int var;
} Obj;

/* Planta: parcela del rancho (plot >= 0) o arbusto/verdura silvestre (plot = -1) */
typedef struct {
    int active;
    f32 x, z, gy;
    int food;        /* 0 = Baya (arbusto), 1 = Raiz (verdura) */
    int stage;       /* 0 vacia, 1 creciendo, 2 lista */
    int count;       /* bayas disponibles */
    int timer;
    int plot;
} Plant;

static Slime slimes[MAX_SLIMES];
static Item  items[MAX_ITEMS];
static Slot  slots[NUM_SLOTS];
static Obj   objs[MAX_OBJS];
static int   numObjs = 0;
static Plant plants[MAX_PLANTS];
static int   tick = 0;
static int   hudDirty = 1;
static int   selSlot = 0;

/* Terreno */
static f32            latH[GRID_N * GRID_N];
static unsigned short latC[GRID_N * GRID_N];

/* Jugador y camara (se usan para activar, congelar y dibujar) */
static f32   gpx = 0, gpz = 0;
static f32   camFX = 0, camFZ = 0;
static int   fogK = 0;
static int   energy = ENERGY_MAX, energyCool = 0, tired = 0, sprintNow = 0;

/* Dia y noche: 10 minutos reales = 24 horas del juego; empieza a las 9:00 */
#define DAY_FRAMES    36000
#define NIGHT_LIGHT   10                    /* luz de noche (de 32) */
static int   dayClock = DAY_FRAMES * 9 / 24;
static int   lightK = 32;                   /* 10..32: que tan iluminado esta todo */
static int   skyT = 32;                          /* 0 noche .. 32 dia pleno */
static int   skyTintG = 31, skyTintB = 31;
/* colores (0..31) del horizonte y del cenit de las texturas del cielo */
#define SKY_D_R 13
#define SKY_D_G 28
#define SKY_D_B 22
#define SKY_DT_R 2
#define SKY_DT_G 20
#define SKY_DT_B 25
#define SKY_N_R 2
#define SKY_N_G 3
#define SKY_N_B 9
#define SKY_NT_R 0
#define SKY_NT_G 1
#define SKY_NT_B 4
static int   skyR = 14, skyG = 24, skyB = 31;   /* color del cielo y de la niebla */
static int   lastClockTen = -1;
static int   harvestCd = 0;

/* Trozo central que esta cargado */
static int   chunkCX = 9999, chunkCZ = 9999;

/* Dinero y mercado */
static int   money = START_MONEY;
static const int basePrice[NUM_TYPES] = { 10, 14, 18, 30, 26, 34 };
static int   price[NUM_TYPES] = { 10, 14, 18, 30, 26, 34 };
static int   lastSale = 0, lastSaleType = 0, saleMsgTimer = 0, saleFlash = 0;

/* Animacion de la boquilla */
static int   nozAbsorb = 0;
static int   nozFire = 0;

static const char *regionName[2] = { "Pradera", "Rancho" };
static const char *zoneName[5] = { "Dry Reef", "Rancho", "Moss Blanket", "Indigo Quarry", "Ancient Ruins" };
static int zone = 0;

static const char *itemName[NUM_ITEMS] = {
    "Fresa", "Arandano", "Ambar", "Lava", "Limon", "Antiguo",
    "Baya", "Raiz", "Gallina",
    "Plort Fresa", "Plort Arandano", "Plort Ambar", "Plort Lava", "Plort Limon", "Plort Antiguo"
};
static const char *plortShort[NUM_TYPES] = { "Fresa", "Arand", "Ambar", "Lava", "Limon", "Antig" };

static const int slimeCol[NUM_TYPES][3] = {
    { 31, 12, 20 },   /* Fresa (rosa) */
    {  9, 17, 31 },   /* Arandano */
    { 31, 21,  5 },   /* Ambar */
    { 24,  3,  2 },   /* Lava */
    { 24, 30,  4 },   /* Limon */
    { 14, 10, 20 }    /* Antiguo */
};

/* Dieta: el bit f esta encendido si el slime come la comida f (0 = Baya, 1 = Raiz, 2 = Gallina) */
static const int slimeDiet[NUM_TYPES] = { 7, 1, 2, 4, 2, 1 };   /* Fresa todo, Arandano fruta, Ambar verdura, Lava carne, Limon verdura, Antiguo fruta */
static const int slimeFav[NUM_TYPES]  = { 0, 0, 1, 2, 1, 0 };   /* comida favorita (da 2 plorts) */

/* Parcelas: centros (2 filas de 3) y lo que hay en cada una */
static const int plotCX[NUM_PLOTS] = { -21, -7, 7, 21, -21, -7, 7, 21 };
static const int plotCZ[NUM_PLOTS] = {  58, 58, 58, 58,  72, 72, 72, 72 };
static int plotType[NUM_PLOTS];

/* Silo: guarda comida y plorts (7 clases: Baya, Raiz, Gallina y los 4 plorts) */
#define SILO_KINDS   (NUM_FOODS + NUM_TYPES)
#define SILO_MAX     50
#define SILO_R       floattof32(2.7)      /* lo que entra a este radio queda guardado */
#define SILO_TOP     floattof32(5.0)
#define SILO_NEAR    floattof32(4.6)      /* a esta distancia el silo te responde */
#define SILO_EJECT   6                    /* cuadros entre un objeto y el siguiente al sacar */
static int siloAmt[NUM_PLOTS][SILO_KINDS];
static int siloSel = 0;                   /* clase que sale al aspirar junto al silo */
static int nearSilo = -1;
static int siloTimer = 0;

/* Mejoras del corral */
#define NUM_UPS        2
#define UP_COLLECTOR   1
#define UP_FEEDER      2
#define COLLECT_FRAMES 90                 /* el recolector pasa cada 1.5 s */
#define FEED_FRAMES    240                /* el alimentador suelta comida cada 4 s */
static int plotUp[NUM_PLOTS];
static const char *upName[NUM_UPS] = { "Recolector", "Alimentador" };
static const int   upCost[NUM_UPS] = { 500, 250 };
static const char *upDesc[NUM_UPS] = { "Plorts al silo mas cercano.", "Da comida del silo." };
static int menuPlot = -1, menuSel = 0, nearPlot = -1;
static const char *noteText = "";
static int noteTimer = 0;

static const char *plotName[4] = { "Libre", "Corral", "Huerto", "Silo" };
static const char *buildName[NUM_BUILDS] = { "Corral", "Huerto", "Silo" };
static const int   buildCost[NUM_BUILDS] = { 250, 200, 150 };
static const char *buildDesc[NUM_BUILDS] = {
    "Barrera: solo frena slimes.",
    "Dispara comida al tubo.",
    "Guarda comida y plorts."
};

/* Hexagono unitario para la base del slime */
static const v16 HX[6] = {
    floattov16(1.0), floattov16(0.5), floattov16(-0.5),
    floattov16(-1.0), floattov16(-0.5), floattov16(0.5)
};
static const v16 HZ[6] = {
    floattov16(0.0), floattov16(0.866), floattov16(0.866),
    floattov16(0.0), floattov16(-0.866), floattov16(-0.866)
};

/* ------------------------------------------------------------------ */
/* Terreno                                                             */
/* ------------------------------------------------------------------ */

static unsigned hash2(int a, int b, int s)
{
    unsigned h = (unsigned)a * 73856093u ^ (unsigned)b * 19349663u ^ (unsigned)s * 83492791u;
    h ^= h >> 13;
    h *= 1274126177u;
    h ^= h >> 16;
    return h;
}

static int smooth(int t)
{
    return mulf32(mulf32(t, t), 3 * 4096 - 2 * t);
}

/* Ruido de valores: i, j son puntos de la rejilla; cada 2^shift puntos hay un valor al azar */
static int vnoise(int i, int j, int shift, int seed)
{
    int ci = i >> shift, cj = j >> shift;
    int m = (1 << shift) - 1;
    int fi = smooth(((i & m) << 12) >> shift);
    int fj = smooth(((j & m) << 12) >> shift);
    int a = (int)(hash2(ci, cj, seed) & 0xFFF);
    int b = (int)(hash2(ci + 1, cj, seed) & 0xFFF);
    int c = (int)(hash2(ci, cj + 1, seed) & 0xFFF);
    int d = (int)(hash2(ci + 1, cj + 1, seed) & 0xFFF);
    int top = a + mulf32(b - a, fi);
    int bot = c + mulf32(d - c, fi);
    return top + mulf32(bot - top, fj);
}

static int clampi(int v, int lo, int hi)
{
    return (v < lo) ? lo : ((v > hi) ? hi : v);
}

static int maxi(int a, int b) { return (a > b) ? a : b; }
static int mini(int a, int b) { return (a < b) ? a : b; }

/* Distancia (cuadrada, tipo Chebyshev) de un punto a un rectangulo */
static int rectD(int x, int z, int x0, int x1, int z0, int z1)
{
    int dx = maxi(maxi(x0 - x, x - x1), 0);
    int dz = maxi(maxi(z0 - z, z - z1), 0);
    return maxi(dx, dz);
}

/*
 * Cuanto "dentro de la montana" esta un punto (0 = terreno libre).
 * Zonas libres: Dry Reef (centro, la primera), el camino al rancho, el rancho, y por pasillos
 * Moss Blanket (este), Indigo Quarry (oeste) y Ancient Ruins (norte). Todo lo demas es montana.
 */
static int mountDist(int x, int z)
{
    int dPlay = maxi(abs(x) - PLAY_X, abs(z - PLAY_ZC) - PLAY_ZH);
    int dReef = rectD(x, z, -50, 50, -50, 6);                /* Dry Reef, la primera zona */
    int dPass = rectD(x, z, -7, 7, 6, 36);                   /* camino al rancho */
    int dRanch = rectD(x, z, -(RANCH_HX + 3), RANCH_HX + 3, RANCH_Z0 - 3, RANCH_Z1 + 3);
    int dE = mini(rectD(x, z, 50, 70, -34, -22), rectD(x, z, 70, 134, -70, -6));      /* Moss Blanket */
    int dW = mini(rectD(x, z, -70, -50, -34, -22), rectD(x, z, -134, -70, -70, -6));  /* Indigo Quarry */
    int dN = mini(rectD(x, z, -7, 7, -64, -50), rectD(x, z, -40, 40, -130, -64));     /* Ancient Ruins */
    int dOpen = mini(dReef, mini(dPass, mini(dRanch, mini(dE, mini(dW, dN)))));
    return maxi(dPlay, dOpen);
}

/* Altura del terreno en (x, z). Es la misma malla de triangulos que se dibuja. */
static f32 terrainY(f32 x, f32 z)
{
    int i, j, fx, fz;
    f32 h00, h10, h01, h11;

    if (x < -I2F(WORLD_HALF)) x = -I2F(WORLD_HALF);
    if (x > I2F(WORLD_HALF) - 1) x = I2F(WORLD_HALF) - 1;
    if (z < -I2F(WORLD_HALF)) z = -I2F(WORLD_HALF);
    if (z > I2F(WORLD_HALF) - 1) z = I2F(WORLD_HALF) - 1;

    i  = (x >> 14) + GRID_OFF;
    j  = (z >> 14) + GRID_OFF;
    fx = (x & 0x3FFF) >> 2;
    fz = (z & 0x3FFF) >> 2;

    h00 = latH[j * GRID_N + i];
    h10 = latH[j * GRID_N + i + 1];
    h01 = latH[(j + 1) * GRID_N + i];
    h11 = latH[(j + 1) * GRID_N + i + 1];

    if (fx + fz <= 4096)
        return h00 + mulf32(fx, h10 - h00) + mulf32(fz, h01 - h00);
    return h11 + mulf32(4096 - fx, h01 - h11) + mulf32(4096 - fz, h10 - h11);
}

static int inRanchM(f32 x, f32 z, int m)
{
    return x >= I2F(-RANCH_HX - m) && x <= I2F(RANCH_HX + m) &&
           z >= I2F(RANCH_Z0 - m) && z <= I2F(RANCH_Z1 + m);
}

/* Zonas del mapa */
#define Z_REEF    0
#define Z_RANCH   1
#define Z_MOSS    2
#define Z_QUARRY  3
#define Z_RUINS   4
static int zoneAt(int x, int z)
{
    if (abs(x) <= RANCH_HX + 2 && z >= RANCH_Z0 - 2 && z <= RANCH_Z1 + 2) return Z_RANCH;
    if (x > 60)  return Z_MOSS;
    if (x < -60) return Z_QUARRY;
    if (z < -56) return Z_RUINS;
    return Z_REEF;
}

/* Pasillos entre zonas: ahi no se ponen arboles ni rocas para no taparlos */
static int inPassage(f32 x, f32 z)
{
    return (x > I2F(-9) && x < I2F(9) && z > I2F(2) && z < I2F(38)) ||
           (x > I2F(46) && x < I2F(74) && z > I2F(-38) && z < I2F(-18)) ||
           (x < I2F(-46) && x > I2F(-74) && z > I2F(-38) && z < I2F(-18)) ||
           (x > I2F(-9) && x < I2F(9) && z > I2F(-68) && z < I2F(-46));
}

static void initTerrain(void)
{
    int i, j;

    /* alturas */
    for (j = 0; j < GRID_N; j++) {
        for (i = 0; i < GRID_N; i++) {
            int x = (i - GRID_OFF) * CELL;
            int z = (j - GRID_OFF) * CELL;
            int n1 = vnoise(i, j, 2, 1);
            int n2 = vnoise(i, j, 1, 2);
            int n3 = (int)(hash2(i, j, 3) & 0xFFF);
            f32 h = mulf32(n1 - 2048, floattof32(3.4)) +
                    mulf32(n2 - 2048, floattof32(1.0)) +
                    mulf32(n3 - 2048, floattof32(0.4));
            int ox = abs(x) - RANCH_HX;
            int oz = abs(z - 56) - 24;
            int dr = maxi(0, maxi(ox, oz));
            int w  = clampi((dr - 4) * 4096 / 10, 0, 4096);   /* plano dentro y cerca del rancho */
            int d  = mountDist(x, z);

            h = mulf32(h, w);
            if (d > 0) {                                      /* anillo de montanas */
                /* parabola suave al pie y luego pendiente fija (maximo 5.6 de alto por celda) */
                f32 m = (d <= 8) ? d * d * 328 : 8 * 8 * 328 + (d - 8) * 5734;
                int dc = (d > 10) ? 10 : d;
                if (m > I2F(28)) m = I2F(28);
                m += mulf32(n3 - 2048, dc * 512);
                if (m < 0) m = 0;
                h += m;
            }
            latH[j * GRID_N + i] = h;
        }
    }

    /* colores por vertice: pasto, tierra del rancho, roca y nieve */
    for (j = 0; j < GRID_N; j++) {
        for (i = 0; i < GRID_N; i++) {
            int x = (i - GRID_OFF) * CELL;
            int z = (j - GRID_OFF) * CELL;
            f32 h = latH[j * GRID_N + i];
            f32 dh = 0, e;
            int hv = (int)(hash2(i, j, 9) & 0xFF);
            int r, g, b, t, rr, zn;

            if (i > 0)          { e = abs(h - latH[j * GRID_N + i - 1]);  if (e > dh) dh = e; }
            if (i < GRID_N - 1) { e = abs(h - latH[j * GRID_N + i + 1]);  if (e > dh) dh = e; }
            if (j > 0)          { e = abs(h - latH[(j - 1) * GRID_N + i]); if (e > dh) dh = e; }
            if (j < GRID_N - 1) { e = abs(h - latH[(j + 1) * GRID_N + i]); if (e > dh) dh = e; }

            zn = zoneAt(x, z);
            if (zn == Z_RANCH) {
                r = 22 + (hv & 1);  g = 18 + ((hv >> 1) & 1);  b = 10;      /* tierra */
            } else if (zn == Z_REEF) {
                r = 25 + (hv & 3);  g = 19 + ((hv >> 2) & 3);  b = 9 + ((hv >> 4) & 1);   /* arena */
            } else if (zn == Z_QUARRY) {
                r = 9 + (hv & 3);   g = 13 + ((hv >> 2) & 3);  b = 20 + ((hv >> 4) & 3);  /* piedra azul */
            } else if (zn == Z_RUINS) {
                r = 12 + (hv & 3);  g = 17 + ((hv >> 2) & 3);  b = 13 + ((hv >> 4) & 3);  /* piedra verdosa */
            } else {
                r = 7 + (hv & 3);   g = 19 + ((hv >> 2) & 5);  b = 7 + ((hv >> 5) & 3);
            }

            /* roca en lo empinado y en lo alto */
            t = clampi(((dh - floattof32(0.8)) * 32) / floattof32(1.2), 0, 32);
            if (h > I2F(5)) t = maxi(t, clampi(((h - I2F(5)) * 32) / I2F(5), 0, 32));
            rr = 13 + (hv & 3);
            if (zn == Z_REEF)        { r += ((rr + 10 - r) * t) >> 5; g += ((rr + 2 - g) * t) >> 5; b += ((rr - 4 - b) * t) >> 5; }
            else if (zn == Z_QUARRY) { r += ((rr - 3 - r) * t) >> 5;  g += ((rr - 1 - g) * t) >> 5; b += ((rr + 6 - b) * t) >> 5; }
            else {
                r += ((rr + 3 - r) * t) >> 5;             /* roca algo calida */
                g += ((rr - g) * t) >> 5;
                b += ((rr - 2 - b) * t) >> 5;
            }

            /* nieve en las cumbres */
            if (h > I2F(17)) {
                t = clampi(((h - I2F(17)) * 32) / I2F(5), 0, 32);
                r += ((29 - r) * t) >> 5;
                g += ((30 - g) * t) >> 5;
                b += ((31 - b) * t) >> 5;
            }
            latC[j * GRID_N + i] = (unsigned short)RGB15(clampi(r, 0, 31), clampi(g, 0, 31), clampi(b, 0, 31));
        }
    }
}

/* ------------------------------------------------------------------ */
/* Utilidades                                                          */
/* ------------------------------------------------------------------ */

static int isFrozen(f32 x, f32 z)
{
    f32 dx = x - gpx, dz = z - gpz;
    if (dx > I2F(ACTIVE_R) || dx < -I2F(ACTIVE_R) || dz > I2F(ACTIVE_R) || dz < -I2F(ACTIVE_R))
        return 1;
    return mulf32(dx, dx) + mulf32(dz, dz) > I2F(ACTIVE_R * ACTIVE_R);
}

static void pushOutCircle(f32 *x, f32 *z, f32 cx, f32 cz, f32 cr, f32 radius)
{
    f32 dx = *x - cx;
    f32 dz = *z - cz;
    f32 minD = cr + radius;
    f32 d2;

    if (dx > minD || dx < -minD || dz > minD || dz < -minD) return;
    d2 = mulf32(dx, dx) + mulf32(dz, dz);
    if (d2 > 0 && d2 < mulf32(minD, minD)) {
        f32 d = sqrtf32(d2);
        if (d > 0) {
            *x = cx + mulf32(divf32(dx, d), minD);
            *z = cz + mulf32(divf32(dz, d), minD);
        }
    }
}

/* Saca (x, z) de un rectangulo ensanchado por radius, por el lado mas cercano */
static void pushOutRect(f32 *x, f32 *z, f32 radius, f32 x0, f32 x1, f32 z0, f32 z1)
{
    f32 ex0 = x0 - radius, ex1 = x1 + radius;
    f32 ez0 = z0 - radius, ez1 = z1 + radius;
    f32 l, r, t, b, m;

    if (*x <= ex0 || *x >= ex1 || *z <= ez0 || *z >= ez1) return;

    l = *x - ex0;  r = ex1 - *x;
    t = *z - ez0;  b = ez1 - *z;
    m = l;
    if (r < m) m = r;
    if (t < m) m = t;
    if (b < m) m = b;

    if (m == l)      *x = ex0;
    else if (m == r) *x = ex1;
    else if (m == t) *z = ez0;
    else             *z = ez1;
}

#define OB_PLAYER 1     /* el jugador: la cerca del rancho lo frena, el corral NO */
#define OB_WALKER 2     /* slime que camina (no volando): lo frena la barrera del corral */

/*
 * Choques con arboles, rocas, arbustos, edificios, silos y cercas.
 * yrel = altura sobre el suelo: la cerca del rancho es baja y lo que vuela alto la pasa.
 * La barrera del corral solo detiene a los slimes que caminan (ni salen ni entran):
 * el jugador, lo que se dispara y los plorts la cruzan.
 */
static void pushOutObstacles(f32 *x, f32 *z, f32 radius, f32 yrel, int flags)
{
    int i;
    const f32 hx = I2F(RANCH_HX + WALL_M);
    const f32 z0 = I2F(RANCH_Z0 - WALL_M);
    const f32 z1 = I2F(RANCH_Z1 + WALL_M);
    const f32 gap = I2F(GATE_HALF);

    for (i = 0; i < numObjs; i++)
        pushOutCircle(x, z, objs[i].x, objs[i].z, objs[i].r, radius);

    for (i = FIRST_WILD; i < MAX_PLANTS; i++)
        if (plants[i].active && plants[i].food == 0)
            pushOutCircle(x, z, plants[i].x, plants[i].z, BUSH_R, radius);

    pushOutCircle(x, z, MKT_X, MKT_Z, MKT_R, radius);
    pushOutCircle(x, z, HOUSE_X, HOUSE_Z, HOUSE_R, radius);

    for (i = 0; i < NUM_PLOTS; i++) {
        f32 cx, cz, h;
        if (plotType[i] == PLOT_EMPTY || plotType[i] == PLOT_GARDEN) continue;
        cx = I2F(plotCX[i]);
        cz = I2F(plotCZ[i]);
        if (*x < cx - I2F(PAD_HALF + 2) || *x > cx + I2F(PAD_HALF + 2) ||
            *z < cz - I2F(PAD_HALF + 2) || *z > cz + I2F(PAD_HALF + 2)) continue;

        if (plotType[i] == PLOT_SILO) {
            pushOutCircle(x, z, cx, cz, floattof32(1.9), radius);
        } else if (flags & OB_WALKER) {              /* corral: barrera en los 4 lados */
            h = I2F(PAD_HALF);
            pushOutRect(x, z, radius, cx - h - FENCE_T, cx - h + FENCE_T, cz - h - FENCE_T, cz + h + FENCE_T);
            pushOutRect(x, z, radius, cx + h - FENCE_T, cx + h + FENCE_T, cz - h - FENCE_T, cz + h + FENCE_T);
            pushOutRect(x, z, radius, cx - h, cx + h, cz - h - FENCE_T, cz - h + FENCE_T);
            pushOutRect(x, z, radius, cx - h, cx + h, cz + h - FENCE_T, cz + h + FENCE_T);
        }
    }

    if ((flags & OB_PLAYER) || yrel < FENCE_H) {
        pushOutRect(x, z, radius, -hx - FENCE_T, -hx + FENCE_T, z0 - FENCE_T, z1 + FENCE_T);
        pushOutRect(x, z, radius,  hx - FENCE_T,  hx + FENCE_T, z0 - FENCE_T, z1 + FENCE_T);
        pushOutRect(x, z, radius, -hx, -gap, z0 - FENCE_T, z0 + FENCE_T);
        pushOutRect(x, z, radius,  gap,  hx, z0 - FENCE_T, z0 + FENCE_T);
        pushOutRect(x, z, radius, -hx,  hx, z1 - FENCE_T, z1 + FENCE_T);
    }
}

static void clampWorld(f32 *x, f32 *z)
{
    if (*x >  I2F(LIMIT)) *x =  I2F(LIMIT);
    if (*x < -I2F(LIMIT)) *x = -I2F(LIMIT);
    if (*z >  I2F(LIMIT)) *z =  I2F(LIMIT);
    if (*z < -I2F(LIMIT)) *z = -I2F(LIMIT);
}

/*
 * Angulo (formato libnds) de una direccion (nx, nz) ya normalizada, tal que
 * sinLerp(h) = nx y cosLerp(h) = nz. Aproximacion de atan sin usar floats.
 */
static int angleFromDir(f32 nx, f32 nz)
{
    f32 ax = (nx < 0) ? -nx : nx;
    f32 az = (nz < 0) ? -nz : nz;
    f32 t, a;
    int h;

    if (ax == 0 && az == 0) return 0;

    if (az >= ax) {
        t = divf32(ax, az);                           /* 0..1 */
        a = mulf32(t, 4096 + mulf32(1424, 4096 - t)); /* atan(t) aprox. */
        h = a;
    } else {
        t = divf32(az, ax);
        a = mulf32(t, 4096 + mulf32(1424, 4096 - t));
        h = ANG(90) - a;
    }
    if (nz < 0) h = ANG(180) - h;
    if (nx < 0) h = -h;
    return h & 0x7FFF;
}

/* Gira el punto (x, z) alrededor de (cx, cz) lo mismo que gira la camara */
static void rotateAround(f32 *x, f32 *z, f32 cx, f32 cz, int dyaw)
{
    f32 dx = *x - cx;
    f32 dz = *z - cz;
    f32 c = cosLerp(dyaw);
    f32 s = sinLerp(dyaw);
    *x = cx + mulf32(dx, c) + mulf32(dz, s);
    *z = cz + mulf32(dz, c) - mulf32(dx, s);
}

/* Posicion en el mundo de la punta de la boquilla (y absoluta) */
static void nozzlePos(f32 px, f32 py, f32 pz, int yaw, int pitch, f32 *nx, f32 *ny, f32 *nz)
{
    f32 sp = sinLerp(pitch), cp = cosLerp(pitch);
    f32 sy = sinLerp(yaw),   cy = cosLerp(yaw);
    f32 y1 = mulf32(NOZ_Y, cp) + mulf32(NOZ_Z, sp);
    f32 z1 = -mulf32(NOZ_Y, sp) + mulf32(NOZ_Z, cp);

    *nx = px + mulf32(NOZ_X, cy) + mulf32(z1, sy);
    *nz = pz - mulf32(NOZ_X, sy) + mulf32(z1, cy);
    *ny = EYE_H + py + y1;
}

/*
 * Mueve (x, y, z) hacia (tx, ty, tz) una distancia VAC_PULL.
 * Devuelve la distancia que queda despues de moverlo.
 */
static f32 stepToward(f32 *x, f32 *y, f32 *z, f32 tx, f32 ty, f32 tz)
{
    f32 dx = tx - *x;
    f32 dy = ty - *y;
    f32 dz = tz - *z;
    f32 d2 = mulf32(dx, dx) + mulf32(dy, dy) + mulf32(dz, dz);
    f32 d;

    if (d2 <= 0) return 0;
    d = sqrtf32(d2);
    if (d <= VAC_PULL) {
        *x = tx; *y = ty; *z = tz;
        return 0;
    }
    *x += mulf32(divf32(dx, d), VAC_PULL);
    *y += mulf32(divf32(dy, d), VAC_PULL);
    *z += mulf32(divf32(dz, d), VAC_PULL);
    return d - VAC_PULL;
}

/* Velocidad de rebote lejos del jugador (para cuando no cabe en la mochila) */
static void bumpAway(f32 x, f32 z, f32 px, f32 pz, f32 fx, f32 fz, f32 *vx, f32 *vz)
{
    f32 bx = x - px;
    f32 bz = z - pz;
    f32 bd = sqrtf32(mulf32(bx, bx) + mulf32(bz, bz));
    if (bd > 0) { bx = divf32(bx, bd); bz = divf32(bz, bd); }
    else        { bx = fx; bz = fz; }
    *vx = mulf32(bx, BUMP_SPEED);
    *vz = mulf32(bz, BUMP_SPEED);
}

/* ------------------------------------------------------------------ */
/* Jugador                                                             */
/* ------------------------------------------------------------------ */

static int moveOffset(int u, int r)
{
    if (u > 0) {
        if (r > 0) return -ANG(45);
        if (r < 0) return  ANG(45);
        return 0;
    }
    if (u < 0) {
        if (r > 0) return -ANG(135);
        if (r < 0) return  ANG(135);
        return ANG(180);
    }
    return (r > 0) ? -ANG(90) : ANG(90);
}

/*
 * Mueve al jugador sobre el terreno. py es la altura absoluta de los pies.
 * Las pendientes muy empinadas (montanas) no se pueden subir, ni saltando.
 */
static void movePlayer(f32 *px, f32 *pz, f32 *py, f32 *pvy, int *grounded,
                       int u, int r, int yaw, int jump)
{
    f32 gy;

    if (u || r) {
        int mang = (yaw + moveOffset(u, r)) & 0x7FFF;
        f32 spd = sprintNow ? SPRINT_SPEED : PLAYER_SPEED;
        f32 dx = mulf32(-sinLerp(mang), spd);
        f32 dz = mulf32(-cosLerp(mang), spd);
        f32 g0 = terrainY(*px, *pz);

        if (terrainY(*px + dx, *pz + dz) - g0 <= MAX_CLIMB)      { *px += dx; *pz += dz; }
        else if (terrainY(*px + dx, *pz) - g0 <= MAX_CLIMB)      { *px += dx; }
        else if (terrainY(*px, *pz + dz) - g0 <= MAX_CLIMB)      { *pz += dz; }
    }
    clampWorld(px, pz);
    pushOutObstacles(px, pz, PLAYER_R, 0, OB_PLAYER);
    gy = terrainY(*px, *pz);

    if (jump && *grounded) { *pvy = JUMP_VY; *grounded = 0; }

    if (*grounded) {
        if (gy < *py - STEP_DOWN) { *grounded = 0; *pvy = 0; }   /* se cae de un borde */
        else *py = gy;
    }
    if (!*grounded) {
        *pvy += PLAYER_GRAV;
        *py  += *pvy;
        if (*py < gy) *py = gy;
        if (*py <= gy && *pvy <= 0) { *py = gy; *pvy = 0; *grounded = 1; }
    }
}

/* ------------------------------------------------------------------ */
/* Objetos del mundo cargados por trozos (arboles, rocas, plantas)     */
/* ------------------------------------------------------------------ */

static int tooClose(f32 x, f32 z, f32 minD)
{
    int i;
    for (i = 0; i < numObjs; i++) {
        f32 dx = x - objs[i].x, dz = z - objs[i].z;
        if (dx > minD || dx < -minD || dz > minD || dz < -minD) continue;
        return 1;
    }
    for (i = FIRST_WILD; i < MAX_PLANTS; i++) {
        f32 dx, dz;
        if (!plants[i].active) continue;
        dx = x - plants[i].x;
        dz = z - plants[i].z;
        if (dx > minD || dx < -minD || dz > minD || dz < -minD) continue;
        return 1;
    }
    return 0;
}

static int addPlant(f32 x, f32 z, f32 gy, int food)
{
    int i;
    for (i = FIRST_WILD; i < MAX_PLANTS; i++) {
        Plant *p = &plants[i];
        if (p->active) continue;
        p->active = 1;
        p->x = x;  p->z = z;  p->gy = gy;
        p->food = food;
        p->stage = 2;
        p->count = (food == 0) ? BERRY_MAX : 1;
        p->timer = BERRY_REGROW;
        p->plot = -1;
        return 1;
    }
    return 0;
}

/* Genera de nuevo lo que hay en los 5 x 5 trozos alrededor del trozo (cx, cz) */
static void rebuildChunks(int cx, int cz)
{
    int a, b, k, i;

    numObjs = 0;
    for (i = FIRST_WILD; i < MAX_PLANTS; i++) plants[i].active = 0;

    for (b = cz - CHUNK_R; b <= cz + CHUNK_R; b++) {
        for (a = cx - CHUNK_R; a <= cx + CHUNK_R; a++) {
            unsigned h = hash2(a, b, 7);
            int nTree = 2 + (int)((h & 3) % 3);
            int nRock = 1 + (int)(((h >> 3) & 3) % 3);
            int nBush = 0, nVeg = 0;
            int cx0 = a * 16 + 8, cz0 = b * 16 + 8;
            int zn = zoneAt(cx0, cz0);
            int total;

            /* comida silvestre segun la zona: Reef verduras, Moss frutas, el resto un poco de todo */
            if (zn == Z_REEF)        nVeg  = ((h >> 9) % 2 == 0) ? 1 + (int)((h >> 12) & 1) : 0;
            else if (zn == Z_MOSS) {
                nVeg  = ((h >> 9) % 2 == 0) ? 1 + (int)((h >> 12) & 1) : 0;
                nBush = ((h >> 6) % 4 == 0) ? 1 : 0;
            } else if (zn == Z_QUARRY) {
                nBush = ((h >> 6) % 3 == 0) ? 1 : 0;
                nVeg  = ((h >> 9) % 12 == 0) ? 1 : 0;
            } else if (zn == Z_RUINS) {
                nBush = ((h >> 6) % 2 == 0) ? 1 + (int)((h >> 13) & 1) : 0;
                nVeg  = ((h >> 9) % 12 == 0) ? 1 : 0;
            }
            if (zn == Z_REEF || zn == Z_QUARRY) { nRock += nTree; nTree = 0; }   /* sin arboles: mas rocas */

            /* trozos que tocan las montanas: mas rocas y nada de arboles */
            if (mountDist(cx0 - 8, cz0 - 8) > 0 || mountDist(cx0 + 8, cz0 - 8) > 0 ||
                mountDist(cx0 - 8, cz0 + 8) > 0 || mountDist(cx0 + 8, cz0 + 8) > 0 ||
                mountDist(cx0, cz0) > 0) {
                nTree = 0;
                nRock += 3;
                nBush = 0;
                nVeg = 0;
            }
            total = nTree + nRock + nBush + nVeg;

            for (k = 0; k < total; k++) {
                unsigned q = hash2(a * 16 + k, b * 16 + k * 3 + 1, 11 + k);
                f32 x = I2F(a * 16 + (int)(q & 15)) + (int)((q >> 4) & 0xFF) * 16;
                f32 z = I2F(b * 16 + (int)((q >> 12) & 15)) + (int)((q >> 16) & 0xFF) * 16;
                f32 gy;
                int isTree = (k < nTree);
                int isRock = (!isTree && k < nTree + nRock);
                int isBush = (!isTree && !isRock && k < nTree + nRock + nBush);

                if (x > I2F(150) || x < -I2F(150) || z > I2F(150) || z < -I2F(150)) continue;
                if (inRanchM(x, z, 3)) continue;
                if (inPassage(x, z)) continue;
                if (mountDist(F2I(x), F2I(z)) > 0 && !isRock) continue;

                gy = terrainY(x, z);
                if (!isRock) {
                    f32 gx2 = terrainY(x + I2F(2), z);
                    if (gy > I2F(3) || abs(gx2 - gy) > floattof32(0.9)) continue;
                }
                if (tooClose(x, z, isRock ? I2F(2) : floattof32(2.2))) continue;

                if (isTree || isRock) {
                    Obj *o;
                    if (numObjs >= MAX_OBJS) continue;
                    o = &objs[numObjs++];
                    o->x = x;  o->z = z;  o->gy = gy;
                    o->kind = isRock ? OBJ_ROCK : OBJ_TREE;
                    if (isTree && zoneAt(F2I(x), F2I(z)) == Z_RUINS) o->kind = OBJ_PILLAR;   /* ruinas: columnas */
                    o->var = (int)((q >> 24) & 0xFF) | ((int)(q & 0x7F00));
                    o->r = isRock ? (floattof32(0.7) + (o->var & 7) * floattof32(0.06)) : TREE_R;
                } else {
                    addPlant(x, z, gy, isBush ? 0 : 1);
                }
            }
        }
    }
}

/* Parcelas del rancho: al empezar todas estan libres */
static void initPlots(void)
{
    int i;
    for (i = 0; i < MAX_PLANTS; i++) plants[i].active = 0;
    for (i = 0; i < NUM_PLOTS; i++) plotType[i] = PLOT_EMPTY;
    memset(siloAmt, 0, sizeof(siloAmt));
    memset(plotUp, 0, sizeof(plotUp));
    siloSel = 0;
    nearSilo = -1;
    menuPlot = -1;
    nearPlot = -1;
}

/* Un huerto trae un solo cuadro de siembra en el centro */
static void activateGarden(int plot)
{
    int q;
    for (q = 0; q < SPOTS_PER; q++) {
        Plant *p = &plants[plot * SPOTS_PER + q];
        p->active = 1;
        p->x = I2F(plotCX[plot]);
        p->z = I2F(plotCZ[plot]);
        p->gy = 0;
        p->food = 0;
        p->stage = 0;
        p->count = 0;
        p->timer = 0;
        p->plot = plot;
    }
}

/* Compra una construccion (build = 0 corral, 1 huerto, 2 silo). 0 = listo, 1 = falta dinero, 2 = ocupada */
static int tryBuy(int plot, int build)
{
    if (plot < 0 || plot >= NUM_PLOTS || plotType[plot] != PLOT_EMPTY) return 2;
    if (money < buildCost[build]) return 1;
    money -= buildCost[build];
    plotType[plot] = PLOT_CORRAL + build;
    plotUp[plot] = 0;
    if (plotType[plot] == PLOT_GARDEN) activateGarden(plot);
    hudDirty = 1;
    return 0;
}

/* Compra una mejora de un corral. 0 = listo, 1 = falta dinero, 2 = no se puede */
static int tryUpgrade(int plot, int up)
{
    if (plot < 0 || plot >= NUM_PLOTS || plotType[plot] != PLOT_CORRAL) return 2;
    if (up < 0 || up >= NUM_UPS || (plotUp[plot] & (1 << up))) return 2;
    if (money < upCost[up]) return 1;
    money -= upCost[up];
    plotUp[plot] |= (1 << up);
    hudDirty = 1;
    return 0;
}

/* Parcela cuyo boton esta a tu alcance (o -1) */
static int plotButtonNear(f32 px, f32 pz)
{
    int i, best = -1;
    f32 bd = mulf32(BTN_R, BTN_R);
    for (i = 0; i < NUM_PLOTS; i++) {
        f32 dx = px - I2F(plotCX[i]);
        f32 dz = pz - (I2F(plotCZ[i]) - BTN_DZ);
        f32 d2 = mulf32(dx, dx) + mulf32(dz, dz);
        if (d2 < bd) { bd = d2; best = i; }
    }
    return best;
}

/* Crecimiento y rebrote */
static void updatePlants(void)
{
    int i;
    if (harvestCd > 0) harvestCd--;

    for (i = 0; i < MAX_PLANTS; i++) {
        Plant *p = &plants[i];
        if (!p->active) continue;

        if (p->stage == 1) {
            if (--p->timer <= 0) {
                p->stage = 2;
                p->count = (p->food == 0) ? BERRY_MAX : 1;
                p->timer = BERRY_REGROW;
            }
        } else if (p->stage == 2) {
            if (p->food == 0 && p->count < BERRY_MAX) {
                if (--p->timer <= 0) { p->count++; p->timer = BERRY_REGROW; }
            }
        } else if (p->plot < 0) {                   /* verdura silvestre cosechada */
            if (--p->timer <= 0) { p->stage = 2; p->count = 1; }
        }
    }
}

/* ------------------------------------------------------------------ */
/* Mochila                                                             */
/* ------------------------------------------------------------------ */

/* Slot donde cabe este objeto, o -1 si la mochila no tiene lugar */
static int findSlot(int kind)
{
    int i;
    for (i = 0; i < NUM_SLOTS; i++)
        if (slots[i].count > 0 && slots[i].item == kind && slots[i].count < STACK_MAX)
            return i;
    for (i = 0; i < NUM_SLOTS; i++)
        if (slots[i].count == 0)
            return i;
    return -1;
}

/* Guarda un objeto en la mochila. Devuelve 1 si cupo. Un slime guarda su hambre. */
static int storeItemH(int kind, int hunger)
{
    int slot = findSlot(kind);
    if (slot < 0) return 0;
    if (slots[slot].count == 0) { slots[slot].item = kind; slots[slot].hsum = 0; }
    slots[slot].count++;
    if (IS_SLIME(kind)) slots[slot].hsum += hunger;
    hudDirty = 1;
    return 1;
}

static int storeItem(int kind)
{
    return storeItemH(kind, 0);
}

/* Que slot esta bajo un toque en la coordenada y (o -1 si ninguno) */
static int slotAtY(int y)
{
    if (y < TOUCH_Y0 || y >= TOUCH_Y0 + TOUCH_H * NUM_SLOTS) return -1;
    return (y - TOUCH_Y0) / TOUCH_H;
}

static int countHungry(void)
{
    int i, n = 0;
    for (i = 0; i < MAX_SLIMES; i++)
        if (slimes[i].active && slimes[i].hunger >= HUNGER_EAT) n++;
    return n;
}

/* Energia de correr: START (mantener) + moverte. Se gasta corriendo y se recupera sin correr. */
static void updateEnergy(int wantSprint, int moving)
{
    int before = energy / 90;
    sprintNow = wantSprint && moving && energy > 0 && !tired;
    if (sprintNow) {
        energy -= 2;
        energyCool = ENERGY_COOL;
        if (energy <= 0) { energy = 0; tired = 1; sprintNow = 0; }
    } else {
        if (energyCool > 0) energyCool--;
        else if (energy < ENERGY_MAX) energy++;
        if (tired && energy >= ENERGY_TIRED) tired = 0;
    }
    if (energy / 90 != before) hudDirty = 1;
}

/* Hora del juego en minutos (0..1439) */
static int clockMinutes(void)
{
    return (int)((long long)dayClock * 1440 / DAY_FRAMES);
}

/* Avanza el reloj y calcula la luz y el color del cielo */
static void updateDayNight(void)
{
    int h10, t, warm;       /* h10: hora * 10 */

    dayClock++;
    if (dayClock >= DAY_FRAMES) dayClock = 0;
    h10 = clockMinutes() / 6;

    if (h10 < 50)        t = 0;                                   /* noche */
    else if (h10 < 70)   t = (h10 - 50) * 32 / 20;                /* amanecer */
    else if (h10 < 180)  t = 32;                                  /* dia */
    else if (h10 < 200)  t = 32 - (h10 - 180) * 32 / 20;          /* atardecer */
    else                 t = 0;

    skyT = t;
    lightK = NIGHT_LIGHT + (32 - NIGHT_LIGHT) * t / 32;
    /* horizonte (y niebla) = color de abajo de la textura, de dia y de noche */
    skyR = (SKY_N_R * (32 - t) + SKY_D_R * t) / 32;
    skyG = (SKY_N_G * (32 - t) + SKY_D_G * t) / 32;
    skyB = (SKY_N_B * (32 - t) + SKY_D_B * t) / 32;
    warm = (t * (32 - t)) >> 3;                                   /* 0..32, maximo a media luz */
    skyTintG = 31 - (warm >> 3);                                  /* tinte calido suave en alba y ocaso */
    skyTintB = 31 - (warm >> 2);
    skyG = skyG * skyTintG / 31;
    skyB = skyB * skyTintB / 31;
    glClearColor(skyR, skyG, skyB, 31);

    if (clockMinutes() / 10 != lastClockTen) {
        lastClockTen = clockMinutes() / 10;
        hudDirty = 1;
    }
}

/* Silo cuya torre tienes cerca (o -1) */
static int siloNear(f32 px, f32 pz)
{
    int i, best = -1;
    f32 bd = mulf32(SILO_NEAR, SILO_NEAR);
    for (i = 0; i < NUM_PLOTS; i++) {
        f32 dx, dz, d2;
        if (plotType[i] != PLOT_SILO) continue;
        dx = px - I2F(plotCX[i]);
        dz = pz - I2F(plotCZ[i]);
        d2 = mulf32(dx, dx) + mulf32(dz, dz);
        if (d2 < bd) { bd = d2; best = i; }
    }
    return best;
}

/* La comida y los plorts que llegan al silo se guardan (si hay lugar) */
static void updateSilos(void)
{
    int i, p;
    for (i = 0; i < MAX_ITEMS; i++) {
        Item *it = &items[i];
        int k;
        if (!it->active || it->sucked || it->kind < ITEM_FOOD0) continue;
        if (it->y > SILO_TOP) continue;
        k = it->kind - ITEM_FOOD0;
        for (p = 0; p < NUM_PLOTS; p++) {
            f32 dx, dz;
            if (plotType[p] != PLOT_SILO) continue;
            dx = it->x - I2F(plotCX[p]);
            dz = it->z - I2F(plotCZ[p]);
            if (mulf32(dx, dx) + mulf32(dz, dz) > mulf32(SILO_R, SILO_R)) continue;
            if (siloAmt[p][k] >= SILO_MAX) break;
            siloAmt[p][k]++;
            it->active = 0;
            hudDirty = 1;
            break;
        }
    }
}

/* Aspirar junto al silo saca la clase elegida a tu mochila */
static void siloExtract(int vac)
{
    if (siloTimer > 0) siloTimer--;
    if (!vac || nearSilo < 0 || siloTimer > 0) return;
    if (siloAmt[nearSilo][siloSel] <= 0) return;
    if (!storeItem(ITEM_FOOD0 + siloSel)) return;
    siloAmt[nearSilo][siloSel]--;
    siloTimer = SILO_EJECT;
    nozAbsorb = ABSORB_FRAMES;
    hudDirty = 1;
}

static void drawHud(int region)
{
    int i, row;
    consoleClear();

    if (menuPlot >= 0 && plotType[menuPlot] != PLOT_EMPTY) {   /* mejoras del corral */
        iprintf("\x1b[1;4HMEJORAS DEL CORRAL");
        iprintf("\x1b[2;2HDinero: $%d", money);
        for (i = 0; i < NUM_UPS; i++) {
            row = 6 + i * 2;
            if (plotUp[menuPlot] & (1 << i))
                iprintf("\x1b[%d;1H%c%-11s listo", row, (i == menuSel) ? '>' : ' ', upName[i]);
            else
                iprintf("\x1b[%d;1H%c%-11s $%d", row, (i == menuSel) ? '>' : ' ', upName[i], upCost[i]);
        }
        iprintf("\x1b[14;1H%s", BOX_LINE);
        iprintf("\x1b[15;1H%s", "|   TOCA AQUI PARA COMPRAR   |");
        iprintf("\x1b[16;1H%s", BOX_LINE);
        iprintf("\x1b[18;2H%s", upDesc[menuSel]);
        iprintf("\x1b[20;2HSELECT: cerrar el menu");
        if (noteTimer > 0) iprintf("\x1b[22;2H%s", noteText);
        return;
    }
    if (menuPlot >= 0) {                                 /* menu de construccion */
        iprintf("\x1b[1;4HPARCELA LIBRE");
        iprintf("\x1b[2;2HDinero: $%d", money);
        iprintf("\x1b[4;2HQue quieres construir?");
        for (i = 0; i < NUM_BUILDS; i++) {
            row = 6 + i * 2;
            iprintf("\x1b[%d;1H%c%-8s $%d", row, (i == menuSel) ? '>' : ' ', buildName[i], buildCost[i]);
        }
        iprintf("\x1b[12;2HPronto: Gallinero, Incinerador,");
        iprintf("\x1b[13;2HEstanque");
        iprintf("\x1b[14;1H%s", BOX_LINE);
        iprintf("\x1b[15;1H%s", "|   TOCA AQUI PARA COMPRAR   |");
        iprintf("\x1b[16;1H%s", BOX_LINE);
        iprintf("\x1b[18;2H%s", buildDesc[menuSel]);
        iprintf("\x1b[20;2HSELECT: cerrar el menu");
        if (noteTimer > 0) iprintf("\x1b[22;2H%s", noteText);
        return;
    }

    iprintf("\x1b[1;4HSLIME RANCH DS   %02d:%02d", clockMinutes() / 60, clockMinutes() % 60);
    iprintf("\x1b[2;2H%-13s Dinero: $%d", zoneName[zone], money);
    iprintf("\x1b[3;2HSlimes con hambre: %d", countHungry());
    {
        int n = (energy * 10 + ENERGY_MAX - 1) / ENERGY_MAX, k;
        char bar[11];
        for (k = 0; k < 10; k++) bar[k] = (k < n) ? '#' : '.';
        bar[10] = 0;
        iprintf("\x1b[4;2HEnergia [%s]%s", bar, tired ? " !" : "  ");
    }
    iprintf("\x1b[5;2HMochila (toca un slot):");
    for (i = 0; i < NUM_SLOTS; i++) {
        row = 6 + i * 2;
        if (slots[i].count > 0)
            iprintf("\x1b[%d;1H%c[%d] %-14s %2d/%d", row, (i == selSlot) ? '>' : ' ',
                    i + 1, itemName[slots[i].item], slots[i].count, STACK_MAX);
        else
            iprintf("\x1b[%d;1H%c[%d] ----", row, (i == selSlot) ? '>' : ' ', i + 1);
    }
    iprintf("\x1b[14;1H%s", BOX_LINE);
    iprintf("\x1b[15;1H%s", BOX_TEXT);
    iprintf("\x1b[16;1H%s", BOX_LINE);
    if (nearSilo >= 0) {                                 /* panel del silo */
        iprintf("\x1b[17;2HSILO  SELECT: elegir  R: sacar");
        for (i = 0; i < NUM_FOODS; i++)                       /* comida a la izquierda */
            iprintf("\x1b[%d;0H%c%-7s %2d", 18 + i, (i == siloSel) ? '>' : ' ',
                    itemName[ITEM_FOOD0 + i], siloAmt[nearSilo][i]);
        for (i = 0; i < NUM_TYPES; i++) {                     /* plorts en dos columnas */
            int kp = NUM_FOODS + i;
            int col = (i < 3) ? 11 : 22;
            iprintf("\x1b[%d;%dH%c%-5s%2d", 18 + (i < 3 ? i : i - 3), col, (kp == siloSel) ? '>' : ' ',
                    plortShort[i], siloAmt[nearSilo][kp]);
        }
        if (noteTimer > 0)
            iprintf("\x1b[23;2H%s", noteText);
        return;
    }
    iprintf("\x1b[18;2HD-pad: mover   L: saltar");
    iprintf("\x1b[19;2HY/A: girar   X/B: mirar");
    iprintf("\x1b[20;2HR: aspirar  START: correr");
    if (nearPlot >= 0) {
        if (plotType[nearPlot] == PLOT_EMPTY)
            iprintf("\x1b[21;2HSELECT: construir aqui");
        else if (plotType[nearPlot] == PLOT_CORRAL)
            iprintf("\x1b[21;2HCorral  SELECT: mejoras");
        else
            iprintf("\x1b[21;2HParcela: %s", plotName[plotType[nearPlot]]);
    } else if (region == 1) {
        iprintf("\x1b[22;1HVenta Fr$%d Ar$%d Am$%d La$%d Li$%d An$%d", price[0], price[1], price[2], price[3], price[4], price[5]);
    }
    if (noteTimer > 0)
        iprintf("\x1b[23;2H%s", noteText);
    else if (saleMsgTimer > 0)
        iprintf("\x1b[23;2HVendiste %s: +$%d", itemName[ITEM_PLORT0 + lastSaleType], lastSale);
}

/* ------------------------------------------------------------------ */
/* Objetos sueltos (comida y plorts)                                   */
/* ------------------------------------------------------------------ */

static int spawnItem(int kind, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz)
{
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        Item *it = &items[i];
        if (it->active) continue;
        it->active = 1;
        it->kind = kind;
        it->x = x;  it->y = y;  it->z = z;
        it->vx = vx; it->vy = vy; it->vz = vz;
        it->sucked = 0;
        it->ignoreVac = 0;
        it->spin = rand() & 0x7FFF;
        it->heading = rand() & 0x7FFF;
        it->timer = 30 + rand() % 90;
        return 1;
    }
    return 0;
}

static int itemMoving(const Item *it)
{
    return it->y > 0 || it->vy != 0 || it->vx != 0 || it->vz != 0;
}

/*
 * Choques de objetos: contra slimes y contra otros objetos.
 * Lo que viene volando rebota; lo que esta quieto sale empujado.
 */
static void collideItems(void)
{
    int i, j;
    const f32 minIS = SLIME_R + ITEM_R;

    for (i = 0; i < MAX_ITEMS; i++) {
        Item *a = &items[i];
        if (!a->active || a->sucked) continue;
        if (isFrozen(a->x, a->z)) continue;

        /* --- contra slimes --- */
        for (j = 0; j < MAX_SLIMES; j++) {
            Slime *s = &slimes[j];
            f32 dx, dz, dy, d2, d, nx, nz;
            int amoving;

            if (!s->active || s->sucked) continue;

            dy = a->y - s->y;
            if (dy > SLIME_H || dy < -floattof32(0.3)) continue;

            dx = a->x - s->x;
            dz = a->z - s->z;
            d2 = mulf32(dx, dx) + mulf32(dz, dz);
            if (d2 >= mulf32(minIS, minIS)) continue;

            if (d2 < 16) { d = 0; nx = 4096; nz = 0; }
            else { d = sqrtf32(d2); nx = divf32(dx, d); nz = divf32(dz, d); }

            amoving = itemMoving(a);

            /* el objeto sale empujado fuera del slime */
            a->x = s->x + mulf32(nx, minIS);
            a->z = s->z + mulf32(nz, minIS);

            if (amoving) {
                /* viene volando: rebota contra el slime */
                a->vx = mulf32(nx, ITEM_BOUNCE);
                a->vz = mulf32(nz, ITEM_BOUNCE);
                if (a->vy < floattof32(0.10)) a->vy = floattof32(0.10);
                /* y el slime recibe un golpecito si esta quieto */
                if (!s->thrown && s->y == 0 && s->vy == 0) {
                    s->vx = mulf32(-nx, NUDGE_SPEED / 2);
                    s->vz = mulf32(-nz, NUDGE_SPEED / 2);
                    s->vy = NUDGE_VY;
                }
            } else if (s->thrown) {
                /* un slime volando empuja al objeto que esta quieto */
                a->vx = mulf32(nx, NUDGE_SPEED);
                a->vz = mulf32(nz, NUDGE_SPEED);
                a->vy = NUDGE_VY;
            }
        }

        /* --- contra otros objetos --- */
        for (j = i + 1; j < MAX_ITEMS; j++) {
            Item *b = &items[j];
            f32 dx, dz, dy, d2, d, nx, nz, half;
            int am, bm;

            if (!b->active || b->sucked) continue;

            dy = a->y - b->y;
            if (dy < 0) dy = -dy;
            if (dy > floattof32(0.4)) continue;

            dx = b->x - a->x;
            dz = b->z - a->z;
            d2 = mulf32(dx, dx) + mulf32(dz, dz);
            if (d2 >= mulf32(ITEM_COL, ITEM_COL)) continue;

            if (d2 < 16) { d = 0; nx = 4096; nz = 0; }
            else { d = sqrtf32(d2); nx = divf32(dx, d); nz = divf32(dz, d); }

            am = itemMoving(a);
            bm = itemMoving(b);

            half = (ITEM_COL - d) >> 1;
            a->x -= mulf32(nx, half);  a->z -= mulf32(nz, half);
            b->x += mulf32(nx, half);  b->z += mulf32(nz, half);

            if (am || bm) {
                /* al menos uno venia moviendose: los dos salen rebotando */
                a->vx = mulf32(-nx, NUDGE_SPEED);  a->vz = mulf32(-nz, NUDGE_SPEED);
                b->vx = mulf32(nx, NUDGE_SPEED);   b->vz = mulf32(nz, NUDGE_SPEED);
                if (a->vy < floattof32(0.06)) a->vy = floattof32(0.06);
                if (b->vy < floattof32(0.10)) b->vy = floattof32(0.10);
                if (!bm && am) b->vy = NUDGE_VY;
                if (!am && bm) a->vy = NUDGE_VY;
            }
        }
    }
}

/* Poste depositador de un huerto (el mismo lugar que el boton de la parcela) */
#define DEP_R   floattof32(1.5)
#define DEP_TOP floattof32(3.0)

/* Una Baya o Raiz que entra al depositador de un huerto con la planta libre queda sembrada */
static void tryPlant(Item *it)
{
    int p;
    if (!IS_FOOD(it->kind) || it->kind >= ITEM_FOOD0 + NUM_CROPS || it->sucked || it->y > DEP_TOP) return;

    for (p = 0; p < NUM_SPOTS; p++) {
        Plant *pl = &plants[p];
        f32 dx, dz;
        if (!pl->active || pl->stage != 0 || pl->plot < 0) continue;
        dx = it->x - I2F(plotCX[pl->plot]);
        dz = it->z - (I2F(plotCZ[pl->plot]) - BTN_DZ);
        if (dx > DEP_R || dx < -DEP_R || dz > DEP_R || dz < -DEP_R) continue;

        pl->food = it->kind - ITEM_FOOD0;
        pl->stage = 1;
        pl->timer = GROW_PLOT;
        pl->count = 0;
        it->active = 0;
        return;
    }
}

/* Poste mas cercano de silo a un corral (o -1) */
static int siloForCorral(int plot)
{
    int i, best = -1, bd = 0x7FFFFFFF;
    for (i = 0; i < NUM_PLOTS; i++) {
        int dx, dz, d;
        if (plotType[i] != PLOT_SILO) continue;
        dx = plotCX[i] - plotCX[plot];
        dz = plotCZ[i] - plotCZ[plot];
        d = dx * dx + dz * dz;
        if (d < bd) { bd = d; best = i; }
    }
    return best;
}

/* Recolector: mete los plorts del corral al silo. Alimentador: saca comida del silo para los slimes con hambre. */
static void updateCorralUpgrades(void)
{
    int p, i;
    f32 h = I2F(PAD_HALF);
    for (p = 0; p < NUM_PLOTS; p++) {
        int silo;
        f32 cx, cz;
        if (plotType[p] != PLOT_CORRAL || plotUp[p] == 0) continue;
        silo = siloForCorral(p);
        if (silo < 0) continue;
        cx = I2F(plotCX[p]);
        cz = I2F(plotCZ[p]);

        if ((plotUp[p] & UP_COLLECTOR) && (tick % COLLECT_FRAMES) == p) {
            for (i = 0; i < MAX_ITEMS; i++) {
                Item *it = &items[i];
                int k;
                if (!it->active || it->sucked || !IS_PLORT(it->kind)) continue;
                if (it->x < cx - h || it->x > cx + h || it->z < cz - h || it->z > cz + h) continue;
                k = it->kind - ITEM_FOOD0;
                if (siloAmt[silo][k] >= SILO_MAX) continue;
                siloAmt[silo][k]++;
                it->active = 0;
                hudDirty = 1;
                break;                              /* uno por pasada */
            }
        }

        if ((plotUp[p] & UP_FEEDER) && (tick % FEED_FRAMES) == p * 7) {
            int hungry = 0, k, food = -1;
            for (i = 0; i < MAX_SLIMES; i++) {
                Slime *s = &slimes[i];
                if (!s->active || s->sucked || s->hunger < HUNGER_EAT) continue;
                if (s->x < cx - h || s->x > cx + h || s->z < cz - h || s->z > cz + h) continue;
                hungry = 1;
                break;
            }
            if (!hungry) continue;
            for (k = 0; k < NUM_FOODS; k++)
                if (siloAmt[silo][k] > 0) { food = k; break; }
            if (food < 0) continue;
            if (spawnItem(ITEM_FOOD0 + food, cx, floattof32(3.0), cz, 0, 0, 0)) {
                siloAmt[silo][food]--;
                hudDirty = 1;
            }
        }
    }
}

static void updateItems(void)
{
    int i;

    for (i = 0; i < MAX_ITEMS; i++) {
        Item *it = &items[i];
        if (!it->active) continue;

        if (it->ignoreVac > 0) it->ignoreVac--;
        if (isFrozen(it->x, it->z)) continue;

        /* las gallinas dan saltitos por su cuenta */
        if (it->kind == ITEM_FOOD0 + 2 && !it->sucked && it->y == 0 && it->vy == 0 && it->vx == 0 && it->vz == 0) {
            if (--it->timer <= 0) {
                it->heading = (it->heading + (rand() % 9 - 4) * 1500) & 0x7FFF;
                it->vx = mulf32(-sinLerp(it->heading), floattof32(0.05));
                it->vz = mulf32(-cosLerp(it->heading), floattof32(0.05));
                it->vy = floattof32(0.1);
                it->timer = 40 + rand() % 90;
            }
        }

        if (it->sucked) {
            /* en la succion: la aspiradora lo mueve, sin gravedad */
        } else if (it->y > 0 || it->vy != 0) {
            it->vy += GRAVITY;
            it->y  += it->vy;
            it->x  += it->vx;
            it->z  += it->vz;
            if (it->y <= 0) {
                it->y = 0;
                if (it->vy < -BOUNCE_MIN) {
                    it->vy = mulf32(-it->vy, ITEM_DAMP);
                    it->vx = mulf32(it->vx, floattof32(0.6));
                    it->vz = mulf32(it->vz, floattof32(0.6));
                } else {
                    it->vy = 0;
                    it->vx = it->vz = 0;
                }
            }
        }
    }

    collideItems();

    for (i = 0; i < MAX_ITEMS; i++) {
        Item *it = &items[i];
        if (!it->active) continue;
        if (isFrozen(it->x, it->z)) continue;
        clampWorld(&it->x, &it->z);
        pushOutObstacles(&it->x, &it->z, ITEM_R, it->y, (it->kind == ITEM_FOOD0 + 2 && it->y == 0) ? OB_WALKER : 0);
        if (IS_PLORT(it->kind)) it->spin = (it->spin + 300) & 0x7FFF;
        else                    tryPlant(it);
    }
}

/* ------------------------------------------------------------------ */
/* Slimes                                                              */
/* ------------------------------------------------------------------ */

static void initSlime(Slime *s, int type, f32 x, f32 z)
{
    s->active = 1;
    s->type = type;
    s->x = x;
    s->z = z;
    s->y = 0;
    s->vx = s->vy = s->vz = 0;
    s->heading = rand() & 0x7FFF;
    s->timer = 30 + rand() % 90;
    s->sucked = 0;
    s->wob = rand() & 0x7FFF;
    s->thrown = 0;
    s->ignoreVac = 0;
    s->digest = 0;
    s->owed = 0;
    s->hunger = HUNGER_START;
    s->bumped = 0;
}

/* Gallinas silvestres: viven en Indigo Quarry y Ancient Ruins */
static void spawnWildHen(void)
{
    int tries, i, n = 0;

    for (i = 0; i < MAX_ITEMS; i++)
        if (items[i].active && items[i].kind == ITEM_FOOD0 + 2 && !inRanchM(items[i].x, items[i].z, 0)) n++;
    if (n >= MAX_HENS) return;

    for (tries = 0; tries < 8; tries++) {
        int a = rand() & 0x7FFF;
        int dist = 18 + rand() % 14;
        f32 x = gpx + mulf32(sinLerp(a), I2F(dist));
        f32 z = gpz + mulf32(cosLerp(a), I2F(dist));
        f32 g;
        int zn;

        if (x > I2F(140) || x < -I2F(140) || z > I2F(140) || z < -I2F(140)) continue;
        if (inRanchM(x, z, 3)) continue;
        if (mountDist(F2I(x), F2I(z)) > 0) continue;
        zn = zoneAt(F2I(x), F2I(z));
        if (zn != Z_QUARRY) continue;
        g = terrainY(x, z);
        if (g > I2F(3)) continue;
        if (abs(terrainY(x + I2F(2), z) - g) > floattof32(0.5)) continue;
        if (abs(terrainY(x, z + I2F(2)) - g) > floattof32(0.5)) continue;
        spawnItem(ITEM_FOOD0 + 2, x, 0, z, 0, 0, 0);
        return;
    }
}

static int countWild(void)
{
    int i, n = 0;
    for (i = 0; i < MAX_SLIMES; i++)
        if (slimes[i].active && !inRanchM(slimes[i].x, slimes[i].z, 0)) n++;
    return n;
}

/* Un slime silvestre aparece lejos del jugador, fuera del rancho y en terreno suave */
/* Que slimes viven en cada zona (0 Fresa todo, 1 Arandano fruta, 2 Ambar verdura, 3 Lava carne, 4 Limon verdura, 5 Antiguo fruta) */
static const int zoneSlime[5][2] = { {0, 0}, {0, 0}, {2, 4}, {1, 3}, {5, 5} };   /* Reef: Fresa, Moss: Ambar+Limon, Quarry: Arandano+Lava, Ruinas: Antiguo */

static void spawnWild(void)
{
    int tries, i;

    if (countWild() >= MAX_WILD) return;

    for (i = 0; i < MAX_SLIMES; i++) {
        if (slimes[i].active) continue;

        for (tries = 0; tries < 8; tries++) {
            int a = rand() & 0x7FFF;
            int dist = 22 + rand() % 12;
            f32 x = gpx + mulf32(sinLerp(a), I2F(dist));
            f32 z = gpz + mulf32(cosLerp(a), I2F(dist));
            f32 g;

            if (x > I2F(140) || x < -I2F(140) || z > I2F(140) || z < -I2F(140)) continue;
            if (inRanchM(x, z, 3)) continue;
            if (mountDist(F2I(x), F2I(z)) > 0) continue;
            g = terrainY(x, z);
            if (g > I2F(3)) continue;
            if (abs(terrainY(x + I2F(2), z) - g) > floattof32(0.5)) continue;
            if (abs(terrainY(x, z + I2F(2)) - g) > floattof32(0.5)) continue;

            {
                int zn = zoneAt(F2I(x), F2I(z));
                int ty = zoneSlime[zn][rand() % 2];
                initSlime(&slimes[i], ty, x, z);
            }
            return;
        }
        return;
    }
}

/* Lo de afuera del rancho desaparece cuando te alejas mucho */
static void despawnFar(void)
{
    int i;
    for (i = 0; i < MAX_SLIMES; i++) {
        Slime *s = &slimes[i];
        f32 dx, dz;
        if (!s->active || s->sucked || inRanchM(s->x, s->z, 0)) continue;
        dx = s->x - gpx;  dz = s->z - gpz;
        if (mulf32(dx, dx) + mulf32(dz, dz) > I2F(DESPAWN_R * DESPAWN_R)) s->active = 0;
    }
    for (i = 0; i < MAX_ITEMS; i++) {
        Item *it = &items[i];
        f32 dx, dz;
        if (!it->active || it->sucked || inRanchM(it->x, it->z, 0)) continue;
        dx = it->x - gpx;  dz = it->z - gpz;
        if (mulf32(dx, dx) + mulf32(dz, dz) > I2F(DESPAWN_R * DESPAWN_R)) it->active = 0;
    }
}

static int dietAllows(int slimeType, int food)
{
    return (slimeDiet[slimeType] >> food) & 1;
}

/*
 * Busca la comida mas cercana que este slime come, dentro de SEEK_R.
 * Solo si tiene hambre suficiente. Deja en (*dx, *dz) el vector hacia la comida.
 */
static int findFood(const Slime *s, f32 *dx, f32 *dz)
{
    int j, found = 0;
    f32 best = mulf32(SEEK_R, SEEK_R);

    if (s->hunger < HUNGER_EAT) return 0;

    for (j = 0; j < MAX_ITEMS; j++) {
        const Item *it = &items[j];
        f32 ex, ez, d2;
        if (!it->active || it->sucked || !IS_FOOD(it->kind)) continue;
        if (!dietAllows(s->type, it->kind - ITEM_FOOD0)) continue;
        ex = it->x - s->x;
        ez = it->z - s->z;
        d2 = mulf32(ex, ex) + mulf32(ez, ez);
        if (d2 < best) { best = d2; *dx = ex; *dz = ez; found = 1; }
    }
    return found;
}

/* Los slimes que se tocan se separan; si uno viene volando, empuja al otro */
static void collideSlimes(void)
{
    int i, j;
    const f32 minD = SLIME_R * 2;

    for (i = 0; i < MAX_SLIMES - 1; i++) {
        Slime *a = &slimes[i];
        if (!a->active || a->sucked) continue;
        if (isFrozen(a->x, a->z)) continue;

        for (j = i + 1; j < MAX_SLIMES; j++) {
            Slime *b = &slimes[j];
            f32 dx, dz, dy, d2, d, nx, nz, half;

            if (!b->active || b->sucked) continue;

            dy = a->y - b->y;
            if (dy < 0) dy = -dy;
            if (dy > SLIME_H) continue;

            dx = b->x - a->x;
            dz = b->z - a->z;
            d2 = mulf32(dx, dx) + mulf32(dz, dz);
            if (d2 >= mulf32(minD, minD)) continue;

            if (d2 < 16) {               /* justo encimados: elegir una direccion */
                d = 0; nx = 4096; nz = 0;
            } else {
                d = sqrtf32(d2);
                nx = divf32(dx, d);
                nz = divf32(dz, d);
            }

            /* separarlos */
            half = (minD - d) >> 1;
            a->x -= mulf32(nx, half);  a->z -= mulf32(nz, half);
            b->x += mulf32(nx, half);  b->z += mulf32(nz, half);

            /* el que viene volando empuja al que esta quieto en el suelo */
            if (a->thrown && !b->thrown && b->y == 0 && b->vy == 0) {
                b->vx = mulf32(nx, NUDGE_SPEED);
                b->vz = mulf32(nz, NUDGE_SPEED);
                b->vy = NUDGE_VY;
            } else if (b->thrown && !a->thrown && a->y == 0 && a->vy == 0) {
                a->vx = mulf32(-nx, NUDGE_SPEED);
                a->vz = mulf32(-nz, NUDGE_SPEED);
                a->vy = NUDGE_VY;
            }
        }
    }
}

static void updateSlimes(void)
{
    int i;

    for (i = 0; i < MAX_SLIMES; i++) {
        Slime *s = &slimes[i];
        if (!s->active) continue;

        if (s->ignoreVac > 0) s->ignoreVac--;
        if (isFrozen(s->x, s->z)) continue;

        if (s->hunger < HUNGER_MAX) s->hunger++;

        if (s->sucked) {
            /* en la succion: la aspiradora lo mueve, sin gravedad */
        } else if (s->y > 0 || s->vy != 0) {
            /* en el aire */
            f32 ox = s->x, oz = s->z;
            s->vy += GRAVITY;
            s->y  += s->vy;
            s->x  += s->vx;
            s->z  += s->vz;

            /* un slime que salta solo no sube pendientes muy empinadas */
            if (!s->thrown && terrainY(s->x, s->z) - terrainY(ox, oz) > SLIME_CLIMB) {
                s->x = ox;  s->z = oz;
                s->vx = -s->vx / 2;
                s->vz = -s->vz / 2;
                s->heading = (s->heading + ANG(180)) & 0x7FFF;
            }

            if (s->y <= 0) {
                s->y = 0;
                if (s->thrown && s->vy < -BOUNCE_MIN) {
                    /* rebote: conserva parte de la velocidad */
                    s->vy = mulf32(-s->vy, BOUNCE_DAMP);
                    s->vx = mulf32(s->vx, BOUNCE_HDAMP);
                    s->vz = mulf32(s->vz, BOUNCE_HDAMP);
                } else {
                    f32 fx, fz;
                    s->vy = 0;
                    s->vx = s->vz = 0;
                    s->thrown = 0;
                    s->bumped = 0;
                    s->timer = 40 + rand() % 120;
                    /* con comida cerca y hambre, salta pronto hacia ella */
                    if (s->digest == 0 && findFood(s, &fx, &fz)) s->timer = 14;
                }
            }
        } else {
            /* en el suelo: esperar y saltar */
            if (--s->timer <= 0) {
                f32 fx, fz, d;
                if (s->digest == 0 && findFood(s, &fx, &fz) &&
                    (d = sqrtf32(mulf32(fx, fx) + mulf32(fz, fz))) > 0) {
                    /* salta hacia la comida */
                    f32 nx = divf32(fx, d);
                    f32 nz = divf32(fz, d);
                    s->heading = angleFromDir(nx, nz);
                    s->vx = mulf32(nx, HOP_SPEED);
                    s->vz = mulf32(nz, HOP_SPEED);
                } else {
                    /* salto al azar */
                    s->heading = (s->heading + (rand() % 16384) - 8192) & 0x7FFF;
                    s->vx = mulf32(sinLerp(s->heading), HOP_SPEED);
                    s->vz = mulf32(cosLerp(s->heading), HOP_SPEED);
                }
                s->vy = HOP_VY;
            }
        }
    }

    collideSlimes();

    for (i = 0; i < MAX_SLIMES; i++) {
        Slime *s = &slimes[i];
        if (!s->active || isFrozen(s->x, s->z)) continue;

        /* limites y obstaculos */
        if (s->x >  I2F(LIMIT) || s->x < -I2F(LIMIT) ||
            s->z >  I2F(LIMIT) || s->z < -I2F(LIMIT)) {
            clampWorld(&s->x, &s->z);
            s->heading = (s->heading + ANG(180)) & 0x7FFF;
        }
        pushOutObstacles(&s->x, &s->z, SLIME_R, s->y, (s->thrown && !s->bumped) ? 0 : OB_WALKER);
    }
}

/* Comer y soltar plorts */
static void updateEating(void)
{
    int i, j;

    for (i = 0; i < MAX_SLIMES; i++) {
        Slime *s = &slimes[i];
        if (!s->active || s->sucked) continue;
        if (isFrozen(s->x, s->z)) continue;

        /* digiriendo: cuando termina, suelta un plort */
        if (s->digest > 0) {
            if (--s->digest == 0 && s->owed > 0) {
                f32 vx = ((rand() % 9) - 4) * floattof32(0.01);
                f32 vz = ((rand() % 9) - 4) * floattof32(0.01);
                if (spawnItem(ITEM_PLORT0 + s->type, s->x, s->y + floattof32(0.4), s->z,
                              vx, floattof32(0.14), vz)) {
                    s->owed--;
                    if (s->owed > 0) s->digest = PLORT_GAP;
                } else {
                    s->digest = 30;          /* no hay lugar: reintentar luego */
                }
            }
            continue;
        }
        if (s->owed > 0) continue;

        /* sin hambre suficiente no come, aunque tenga comida enfrente */
        if (s->hunger < HUNGER_EAT) continue;

        for (j = 0; j < MAX_ITEMS; j++) {
            Item *it = &items[j];
            f32 dx, dz, dy, d2;
            int food;

            if (!it->active || it->sucked || !IS_FOOD(it->kind)) continue;
            food = it->kind - ITEM_FOOD0;
            if (!dietAllows(s->type, food)) continue;

            dy = it->y - s->y;
            if (dy < 0) dy = -dy;
            if (dy > EAT_DY) continue;

            dx = it->x - s->x;
            dz = it->z - s->z;
            d2 = mulf32(dx, dx) + mulf32(dz, dz);
            if (d2 > mulf32(EAT_R, EAT_R)) continue;

            it->active = 0;                  /* se la comio */
            s->hunger -= HUNGER_FOOD;
            if (s->hunger < 0) s->hunger = 0;
            s->digest = DIGEST_FRAMES;
            s->owed = (slimeFav[s->type] == food) ? 2 : 1;
            hudDirty = 1;
            break;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Aspiradora y disparo                                                */
/* ------------------------------------------------------------------ */

/* Cosecha: la succion arranca bayas de los arbustos y desentierra verduras */
static void harvest(f32 px, f32 pz, f32 fx, f32 fz)
{
    int i;

    if (harvestCd > 0) return;

    for (i = 0; i < MAX_PLANTS; i++) {
        Plant *p = &plants[i];
        f32 dx, dz, d2, d;

        if (!p->active || p->stage != 2) continue;
        if (p->food == 0 && p->count <= 0) continue;

        dx = p->x - px;
        dz = p->z - pz;
        d2 = mulf32(dx, dx) + mulf32(dz, dz);
        if (d2 > mulf32(HARV_R, HARV_R) || d2 <= 0) continue;
        d = sqrtf32(d2);
        if (mulf32(dx, fx) + mulf32(dz, fz) <= mulf32(d, VAC_CONE)) continue;

        if (p->food == 0) {
            if (spawnItem(ITEM_FOOD0, p->x, floattof32(1.1), p->z, 0, 0, 0)) {
                if (p->count == BERRY_MAX) p->timer = BERRY_REGROW;
                p->count--;
                harvestCd = HARVEST_CD;
            }
        } else {
            int n = (p->plot >= 0) ? 2 : 1, k, ok = 0;
            for (k = 0; k < n; k++) {
                f32 vx = ((rand() % 9) - 4) * floattof32(0.012);
                f32 vz = ((rand() % 9) - 4) * floattof32(0.012);
                if (spawnItem(ITEM_FOOD0 + 1, p->x, floattof32(0.3), p->z, vx, floattof32(0.12), vz)) ok = 1;
            }
            if (ok) {
                p->stage = 0;
                p->timer = WILD_REGROW;
                harvestCd = HARVEST_CD;
            }
        }
        return;
    }
}

/* Corral (parcela) en cuya barrera cae el punto, o -1 */
static int corralAt(f32 x, f32 z)
{
    int i;
    f32 h = I2F(PAD_HALF);
    for (i = 0; i < NUM_PLOTS; i++) {
        if (plotType[i] != PLOT_CORRAL) continue;
        if (x >= I2F(plotCX[i]) - h && x <= I2F(plotCX[i]) + h &&
            z >= I2F(plotCZ[i]) - h && z <= I2F(plotCZ[i]) + h) return i;
    }
    return -1;
}

/*
 * Aspiradora. Todo lo que cae dentro del cono viaja hacia la boquilla; si
 * giras la camara mientras tanto, lo que esta siendo succionado gira contigo.
 * Al llegar a la boquilla se guarda en la mochila; si no cabe, rebota.
 * py = altura absoluta de tus pies. turn = cuanto giro la camara este cuadro.
 */
static void vacuum(f32 px, f32 py, f32 pz, int yaw, int pitch, int turn, int on)
{
    int i;
    f32 fx = -sinLerp(yaw);
    f32 fz = -cosLerp(yaw);
    f32 nx, ny, nz, gyN;

    nozzlePos(px, py, pz, yaw, pitch, &nx, &ny, &nz);
    gyN = terrainY(nx, nz);

    /* slimes */
    for (i = 0; i < MAX_SLIMES; i++) {
        Slime *s = &slimes[i];
        int was = s->sucked;
        f32 dx, dz, d2, d, ty, rem, ay;

        s->sucked = 0;
        if (!on || !s->active || s->ignoreVac > 0) continue;

        if (was && turn != 0) rotateAround(&s->x, &s->z, px, pz, turn);

        dx = s->x - px;
        dz = s->z - pz;
        d2 = mulf32(dx, dx) + mulf32(dz, dz);
        if (d2 > mulf32(VAC_RANGE, VAC_RANGE) || d2 <= 0) continue;

        d = sqrtf32(d2);
        if (mulf32(dx, fx) + mulf32(dz, fz) <= mulf32(d, VAC_CONE))
            continue;                    /* fuera del cono */

        ty = ny - SLIME_CY;
        if (ty < gyN) ty = gyN;
        {
            f32 ox = s->x, oz = s->z, oy = s->y;
            ay = terrainY(s->x, s->z) + s->y;
            rem = stepToward(&s->x, &ay, &s->z, nx, ty, nz);
            s->y = ay - terrainY(s->x, s->z);
            if (s->y < 0) s->y = 0;
            /* la barrera del corral detiene a los slimes tambien al aspirarlos: ni salen ni entran */
            if (corralAt(ox, oz) != corralAt(s->x, s->z)) {
                s->x = ox; s->z = oz; s->y = oy;
                s->vx = s->vy = s->vz = 0;
                s->thrown = 0;
                s->sucked = 1;
                continue;
            }
        }
        s->vx = s->vy = s->vz = 0;
        s->thrown = 0;
        s->bumped = 0;
        s->sucked = 1;

        if (rem <= NOZ_CAPTURE) {
            if (storeItemH(ITEM_SLIME0 + s->type, s->hunger)) {
                s->active = 0;           /* cupo: se guarda en la mochila */
                s->sucked = 0;
                nozAbsorb = ABSORB_FRAMES;
            } else {
                /* no cabe: choca contigo y sale rebotando */
                bumpAway(s->x, s->z, px, pz, fx, fz, &s->vx, &s->vz);
                s->vy = BUMP_VY;
                s->thrown = 1;
                s->bumped = 1;               /* rebotado: no cruza la barrera del corral */
                s->sucked = 0;
                s->ignoreVac = BUMP_IGNORE;
            }
        }
    }

    /* comida y plorts: igual que los slimes */
    for (i = 0; i < MAX_ITEMS; i++) {
        Item *it = &items[i];
        int was = it->sucked;
        f32 dx, dz, d2, d, ty, rem, ay;

        it->sucked = 0;
        if (!on || !it->active || it->ignoreVac > 0) continue;

        if (was && turn != 0) rotateAround(&it->x, &it->z, px, pz, turn);

        dx = it->x - px;
        dz = it->z - pz;
        d2 = mulf32(dx, dx) + mulf32(dz, dz);
        if (d2 > mulf32(VAC_RANGE, VAC_RANGE) || d2 <= 0) continue;

        d = sqrtf32(d2);
        if (mulf32(dx, fx) + mulf32(dz, fz) <= mulf32(d, VAC_CONE))
            continue;

        ty = ny - ITEM_CY;
        if (ty < gyN) ty = gyN;
        ay = terrainY(it->x, it->z) + it->y;
        rem = stepToward(&it->x, &ay, &it->z, nx, ty, nz);
        it->y = ay - terrainY(it->x, it->z);
        if (it->y < 0) it->y = 0;
        it->vx = it->vy = it->vz = 0;
        it->sucked = 1;

        if (rem <= NOZ_CAPTURE) {
            if (storeItem(it->kind)) {
                it->active = 0;
                it->sucked = 0;
                nozAbsorb = ABSORB_FRAMES;
            } else {
                bumpAway(it->x, it->z, px, pz, fx, fz, &it->vx, &it->vz);
                it->vy = BUMP_VY;
                it->sucked = 0;
                it->ignoreVac = BUMP_IGNORE;
            }
        }
    }

    if (on) harvest(px, pz, fx, fz);
}

/*
 * Dispara lo que haya en el slot elegido (slime, comida o plort) hacia donde
 * apuntas (yaw = giro, pitch = inclinacion; pitch positivo = mirando abajo).
 * py = altura absoluta de tus pies. Devuelve 1 si disparo.
 */
static int fireItem(f32 px, f32 py, f32 pz, int yaw, int pitch)
{
    int i, ok = 0;
    Slot *sl = &slots[selSlot];
    f32 horiz, x, y, z, vx, vy, vz;

    if (sl->count <= 0) return 0;

    horiz = mulf32(FIRE_SPEED, cosLerp(pitch));
    x  = px - mulf32(sinLerp(yaw), floattof32(0.6));
    z  = pz - mulf32(cosLerp(yaw), floattof32(0.6));
    y  = py + floattof32(1.0) - terrainY(x, z);      /* altura sobre el terreno */
    if (y < floattof32(0.1)) y = floattof32(0.1);
    vx = mulf32(-sinLerp(yaw), horiz);
    vz = mulf32(-cosLerp(yaw), horiz);
    vy = mulf32(-sinLerp(pitch), FIRE_SPEED) + FIRE_LIFT;

    if (IS_SLIME(sl->item)) {
        for (i = 0; i < MAX_SLIMES; i++) {
            Slime *s = &slimes[i];
            if (s->active) continue;

            initSlime(s, sl->item - ITEM_SLIME0, x, z);
            s->heading = yaw & 0x7FFF;
            s->hunger = sl->count > 0 ? sl->hsum / sl->count : 0;   /* conserva el hambre con que entro */
            sl->hsum -= s->hunger;
            if (sl->hsum < 0) sl->hsum = 0;
            s->bumped = 0;
            s->y = y;
            s->vx = vx; s->vy = vy; s->vz = vz;
            s->timer  = 60;
            s->thrown = 1;
            ok = 1;
            break;
        }
    } else {
        ok = spawnItem(sl->item, x, y, z, vx, vy, vz);
    }

    if (ok) {
        sl->count--;
        if (sl->count == 0) sl->hsum = 0;
        nozFire = FIRE_FRAMES;
        hudDirty = 1;
    }
    return ok;
}

/* ------------------------------------------------------------------ */
/* Mercado                                                             */
/* ------------------------------------------------------------------ */

/* Vende los plorts que llegan volando al panel del mercado */
static void updateMarket(void)
{
    int i;

    if (saleFlash > 0) saleFlash--;

    for (i = 0; i < MAX_ITEMS; i++) {
        Item *it = &items[i];
        f32 dx, dz;
        int t, drop;

        if (!it->active || it->sucked || !IS_PLORT(it->kind)) continue;
        if (it->y < SELL_Y0 || it->y > SELL_Y1) continue;

        dx = it->x - SELL_X;
        dz = it->z - MKT_Z;
        if (mulf32(dx, dx) + mulf32(dz, dz) > mulf32(SELL_R, SELL_R)) continue;

        t = it->kind - ITEM_PLORT0;
        money += price[t];
        lastSale = price[t];
        lastSaleType = t;
        saleMsgTimer = 180;
        saleFlash = 20;

        /* saturacion: cada venta baja un poco el precio */
        drop = basePrice[t] / 8;
        if (drop < 1) drop = 1;
        price[t] -= drop;
        if (price[t] < basePrice[t] / 2) price[t] = basePrice[t] / 2;

        it->active = 0;
        hudDirty = 1;
    }
}

/* Los precios se recuperan poco a poco */
static void recoverPrices(void)
{
    int t;
    for (t = 0; t < NUM_TYPES; t++)
        if (price[t] < basePrice[t]) { price[t]++; hudDirty = 1; }
}

/* ------------------------------------------------------------------ */
/* Dibujo                                                              */
/* ------------------------------------------------------------------ */

/* Color con niebla: mezcla con el color del cielo segun fogK (0..32) */
static void setColor(int r, int g, int b)
{
    if (lightK < 32) {
        r = (r * lightK) >> 5;
        g = (g * lightK) >> 5;
        b = (b * lightK) >> 5;
    }
    if (fogK > 0) {
        r += ((skyR - r) * fogK) >> 5;
        g += ((skyG - g) * fogK) >> 5;
        b += ((skyB - b) * fogK) >> 5;
    }
    glColor(RGB15(r, g, b));
}

/* Niebla segun la distancia de (x, z) al jugador */
static void fogFor(f32 x, f32 z)
{
    f32 dx = x - gpx, dz = z - gpz;
    int d2 = (mulf32(dx, dx) + mulf32(dz, dz)) >> 12;     /* unidades al cuadrado */
    int k = ((d2 - FOG_D0SQ) * 32) / (FOG_D1SQ - FOG_D0SQ);
    fogK = clampi(k, 0, 32);
}

/* 1 si (x, z) esta demasiado lejos o detras de la camara (margin = tamano del objeto) */
static int culled(f32 x, f32 z, int margin)
{
    f32 dx = x - gpx, dz = z - gpz, d, dot;
    int r = DRAW_R + margin;

    if (dx > I2F(r) || dx < -I2F(r) || dz > I2F(r) || dz < -I2F(r)) return 1;
    d = sqrtf32(mulf32(dx, dx) + mulf32(dz, dz));
    if (d > I2F(r)) return 1;
    dot = mulf32(dx, camFX) + mulf32(dz, camFZ);
    if (dot < mulf32(d, floattof32(0.35)) - I2F(margin + 2)) return 1;
    return 0;
}

static void drawBox(v16 hx, v16 h, v16 hz, int r, int g, int b)
{
    glBegin(GL_QUADS);
    setColor(r, g, b);                                    /* arriba */
    glVertex3v16(-hx, h, -hz); glVertex3v16(hx, h, -hz);
    glVertex3v16(hx, h, hz);   glVertex3v16(-hx, h, hz);

    setColor(SH(r, 85), SH(g, 85), SH(b, 85));            /* frente y atras */
    glVertex3v16(-hx, 0, hz);  glVertex3v16(hx, 0, hz);
    glVertex3v16(hx, h, hz);   glVertex3v16(-hx, h, hz);
    glVertex3v16(-hx, 0, -hz); glVertex3v16(hx, 0, -hz);
    glVertex3v16(hx, h, -hz);  glVertex3v16(-hx, h, -hz);

    setColor(SH(r, 68), SH(g, 68), SH(b, 68));            /* lados */
    glVertex3v16(hx, 0, -hz);  glVertex3v16(hx, 0, hz);
    glVertex3v16(hx, h, hz);   glVertex3v16(hx, h, -hz);
    glVertex3v16(-hx, 0, -hz); glVertex3v16(-hx, 0, hz);
    glVertex3v16(-hx, h, hz);  glVertex3v16(-hx, h, -hz);
    glEnd();
}

static void drawPyramid(v16 hw, v16 y0, v16 y1, int r, int g, int b)
{
    glBegin(GL_TRIANGLES);
    setColor(r, g, b);
    glVertex3v16(-hw, y0, hw);  glVertex3v16(hw, y0, hw);   glVertex3v16(0, y1, 0);
    glVertex3v16(-hw, y0, -hw); glVertex3v16(hw, y0, -hw);  glVertex3v16(0, y1, 0);
    setColor(SH(r, 75), SH(g, 75), SH(b, 75));
    glVertex3v16(hw, y0, -hw);  glVertex3v16(hw, y0, hw);   glVertex3v16(0, y1, 0);
    glVertex3v16(-hw, y0, -hw); glVertex3v16(-hw, y0, hw);  glVertex3v16(0, y1, 0);
    glEnd();
}

/* Copa de dos conos (arriba y abajo), como un diamante */
static void drawBlob(v16 hw, v16 y0, v16 ym, v16 y1, int r, int g, int b)
{
    drawPyramid(hw, ym, y1, r, g, b);
    drawPyramid(hw, ym, y0, SH(r, 80), SH(g, 80), SH(b, 80));
}

/* Cuatro tipos de arbol segun o->var: pino, pino alto, redondo y arbolito chaparro */
static void drawTree(const Obj *o)
{
    int type = (o->var >> 10) & 3;
    int sc = 3500 + (o->var & 0x3FF) * 2;                 /* tamano 0.85 .. 1.35 */
    int tint = (o->var >> 2) & 3;

    glPushMatrix();
    glTranslatef32(o->x, o->gy, o->z);
    glRotateYi((o->var * 53) & 0x7FFF);
    glScalef32(sc, sc, sc);
    if (type == 0) {                                      /* pino de dos pisos */
        drawBox(floattov16(0.22), floattov16(1.1), floattov16(0.22), 17, 10, 4);
        drawPyramid(floattov16(1.0),  floattov16(0.9), floattov16(2.4), 6, 20 + tint, 6);
        drawPyramid(floattov16(0.75), floattov16(1.9), floattov16(3.1), 8, 24 + tint, 8);
    } else if (type == 1) {                               /* pino alto y delgado */
        drawBox(floattov16(0.16), floattov16(1.0), floattov16(0.16), 15, 9, 4);
        drawPyramid(floattov16(0.7),  floattov16(0.8), floattov16(2.8), 4, 15 + tint, 8);
        drawPyramid(floattov16(0.5),  floattov16(2.2), floattov16(4.4), 5, 18 + tint, 9);
    } else if (type == 2) {                               /* arbol redondo */
        drawBox(floattov16(0.26), floattov16(1.5), floattov16(0.26), 19, 12, 5);
        drawBlob(floattov16(1.25), floattov16(1.3), floattov16(2.4), floattov16(3.3), 10 + tint, 25, 5);
    } else {                                              /* arbolito chaparro */
        drawBox(floattov16(0.2), floattov16(0.8), floattov16(0.2), 19, 12, 5);
        drawBlob(floattov16(1.1), floattov16(0.6), floattov16(1.3), floattov16(2.0), 14 + tint, 25, 6);
    }
    glPopMatrix(1);
}

/* Roca irregular de 6 lados: cada una sale distinta segun o->var */
static int rtR, rtG, rtB;                  /* tinte de las rocas segun la zona */
static void rockColor(int r, int g, int b)
{
    setColor(clampi(r + rtR, 0, 31), clampi(g + rtG, 0, 31), clampi(b + rtB, 0, 31));
}

/* Columna de las ruinas: fuste con base y, a veces, rota */
static void drawPillar(const Obj *o)
{
    int broken = (o->var & 3) == 0;
    v16 hgt = floattov16(broken ? 1.3 : 2.6) + (v16)((o->var & 7) * 120);

    glPushMatrix();
    glTranslatef32(o->x, o->gy - floattof32(0.1), o->z);
    glRotateYi((o->var * 37) & 0x7FFF);
    drawBox(floattov16(0.6), floattov16(0.35), floattov16(0.6), 13, 16, 14);
    drawBox(floattov16(0.4), hgt, floattov16(0.4), 15, 19, 15);
    if (!broken) {
        glTranslatef32(0, hgt, 0);
        drawBox(floattov16(0.55), floattov16(0.25), floattov16(0.55), 12, 15, 13);
    }
    glPopMatrix(1);
}

static void drawRock(const Obj *o)
{
    int zn = zoneAt(F2I(o->x), F2I(o->z));
    rtR = (zn == Z_REEF) ? 9 : (zn == Z_QUARRY) ? -3 : (zn == Z_RUINS) ? 1 : 0;
    rtG = (zn == Z_REEF) ? 2 : (zn == Z_QUARRY) ? -1 : (zn == Z_RUINS) ? 2 : 0;
    rtB = (zn == Z_REEF) ? -5 : (zn == Z_QUARRY) ? 6 : (zn == Z_RUINS) ? 0 : 0;

    int sc = 3300 + ((o->var >> 3) & 0x7FF);              /* tamano 0.8 .. 1.3 */
    int gr = 12 + (o->var & 3);
    unsigned q = hash2(o->var, 5, 77);
    v16 bx[6], bz[6], sx[6], sz[6], sy[6];
    v16 ax, az, ay;
    int i, j, yscale = 2800 + (int)((q >> 28) & 7) * 300;  /* mas chata o mas alta */

    for (i = 0; i < 6; i++) {
        int ang = i * ANG(60) + (int)((q >> (i * 3)) & 7) * 220 - 700;
        int rad = 3000 + (int)((q >> (i * 4 + 2)) & 15) * 160;           /* 0.73 .. 1.1 */
        bx[i] = (v16)mulf32(cosLerp(ang), rad);
        bz[i] = (v16)mulf32(sinLerp(ang), rad);
        sx[i] = (v16)((bx[i] * (2600 + (int)((q >> (i * 2 + 5)) & 3) * 300)) >> 12);
        sz[i] = (v16)((bz[i] * (2600 + (int)((q >> (i * 2 + 5)) & 3) * 300)) >> 12);
        sy[i] = (v16)(1800 + (int)((q >> (i * 3 + 1)) & 7) * 330);        /* hombros a distinta altura */
    }
    ax = (v16)(((int)((q >> 3) & 15) - 8) * 60);
    az = (v16)(((int)((q >> 9) & 15) - 8) * 60);
    ay = (v16)(3900 + (int)((q >> 13) & 7) * 380);

    glPushMatrix();
    glTranslatef32(o->x, o->gy - floattof32(0.1), o->z);
    glRotateYi((o->var * 37) & 0x7FFF);
    glScalef32(sc, mulf32(sc, yscale), sc);

    glBegin(GL_QUADS);
    for (i = 0; i < 6; i++) {
        j = (i + 1) % 6;
        rockColor(gr - (i & 1) * 2, gr - (i & 1) * 2, gr + 1 - (i & 1) * 2);
        glVertex3v16(bx[i], 0, bz[i]); glVertex3v16(bx[j], 0, bz[j]);
        glVertex3v16(sx[j], sy[j], sz[j]); glVertex3v16(sx[i], sy[i], sz[i]);
    }
    glEnd();
    glBegin(GL_TRIANGLES);
    for (i = 0; i < 6; i++) {
        j = (i + 1) % 6;
        rockColor(gr + 3 + (i % 3), gr + 3 + (i % 3), gr + 4 + (i % 3));
        glVertex3v16(sx[i], sy[i], sz[i]); glVertex3v16(sx[j], sy[j], sz[j]);
        glVertex3v16(ax, ay, az);
    }
    glEnd();
    glPopMatrix(1);
}

/* Sombra pegada al terreno: cada esquina toma la altura del suelo en su lugar */
static void drawShadow(f32 x, f32 z, v16 s)
{
    f32 gy = terrainY(x, z);
    f32 lift = floattof32(0.1);
    v16 a = (v16)(terrainY(x - s, z - s) - gy + lift);
    v16 b = (v16)(terrainY(x + s, z - s) - gy + lift);
    v16 c = (v16)(terrainY(x + s, z + s) - gy + lift);
    v16 d = (v16)(terrainY(x - s, z + s) - gy + lift);

    glPushMatrix();
    glTranslatef32(x, gy, z);
    setColor(4, 11, 4);
    glBegin(GL_QUADS);
    glVertex3v16(-s, a, -s); glVertex3v16(s, b, -s);
    glVertex3v16(s, c, s);   glVertex3v16(-s, d, s);
    glEnd();
    glPopMatrix(1);
}

static void drawEye(v16 cx)
{
    const v16 w = floattov16(0.09);
    const v16 h = floattov16(0.15);
    const v16 y = floattov16(0.36);
    const v16 z = floattov16(0.80);
    glVertex3v16(cx - w, y - h, z); glVertex3v16(cx + w, y - h, z);
    glVertex3v16(cx + w, y + h, z); glVertex3v16(cx - w, y + h, z);
}

static void drawSlimeBody(int r, int g, int b)
{
    const v16 y1 = floattov16(0.55);
    const v16 yt = floattov16(0.95);
    int i, j;

    glBegin(GL_QUADS);
    setColor(SH(r, 80), SH(g, 80), SH(b, 80));
    for (i = 0; i < 6; i++) {
        j = (i + 1) % 6;
        glVertex3v16(HX[i], 0, HZ[i]);
        glVertex3v16(HX[j], 0, HZ[j]);
        glVertex3v16((HX[j] * 3) / 4, y1, (HZ[j] * 3) / 4);
        glVertex3v16((HX[i] * 3) / 4, y1, (HZ[i] * 3) / 4);
    }
    glEnd();

    glBegin(GL_TRIANGLES);
    setColor(r, g, b);
    for (i = 0; i < 6; i++) {
        j = (i + 1) % 6;
        glVertex3v16((HX[i] * 3) / 4, y1, (HZ[i] * 3) / 4);
        glVertex3v16((HX[j] * 3) / 4, y1, (HZ[j] * 3) / 4);
        glVertex3v16(0, yt, 0);
    }
    glEnd();

    glBegin(GL_QUADS);
    setColor(2, 2, 3);
    drawEye(floattov16(-0.28));
    drawEye(floattov16(0.28));
    glEnd();
}

static void drawSlime(const Slime *s)
{
    f32 base = floattof32(0.75);
    f32 sx, sy, gy;
    v16 sh;
    f32 shr;

    if (culled(s->x, s->z, 2)) return;
    fogFor(s->x, s->z);

    if (s->sucked) {
        sy = mulf32(base, 5300);
        sx = mulf32(base, 3600);
    } else if (s->y > 0) {
        f32 a = abs(s->vy);
        sy = mulf32(base, 4096 + a);
        sx = mulf32(base, 4096 - (a >> 1));
    } else if (s->digest > 0) {
        /* digiriendo: se hincha y late mas rapido */
        int w = sinLerp((tick * 1800 + s->wob) & 0x7FFF);
        sy = mulf32(base, 4400 + (w >> 3));
        sx = mulf32(base, 4400 - (w >> 4));
    } else {
        int w = sinLerp((tick * 500 + s->wob) & 0x7FFF);
        sy = mulf32(base, 4096 + (w >> 4));
        sx = mulf32(base, 4096 - (w >> 5));
    }

    shr = floattof32(0.8) - (s->y >> 2);
    if (shr < 800) shr = 800;
    sh = (v16)shr;
    drawShadow(s->x, s->z, sh);

    gy = terrainY(s->x, s->z);

    glPushMatrix();
    glTranslatef32(s->x, gy + s->y, s->z);
    glRotateYi(s->heading & 0x7FFF);
    glScalef32(sx, sy, sx);
    drawSlimeBody(slimeCol[s->type][0], slimeCol[s->type][1], slimeCol[s->type][2]);
    glPopMatrix(1);

    /* con hambre suficiente para comer: flechita amarilla sobre la cabeza */
    if (s->hunger >= HUNGER_EAT && s->digest == 0 && !s->sucked) {
        int bob = sinLerp((tick * 700 + s->wob) & 0x7FFF) >> 5;
        glPushMatrix();
        glTranslatef32(s->x, gy + s->y + floattof32(1.05) + bob, s->z);
        drawPyramid(floattov16(0.1), floattov16(0.2), 0, 31, 27, 5);
        glPopMatrix(1);
    }
}

/* Plort: cristal de ocho caras en el color de su slime */
static void drawPlort(int r, int g, int b)
{
    const v16 w  = floattov16(0.22);
    const v16 yb = floattov16(0.02);
    const v16 ym = floattov16(0.26);
    const v16 yt = floattov16(0.50);

    glBegin(GL_TRIANGLES);
    setColor(r, g, b);
    glVertex3v16(w, ym, 0);   glVertex3v16(0, ym, w);   glVertex3v16(0, yt, 0);
    glVertex3v16(0, ym, w);   glVertex3v16(-w, ym, 0);  glVertex3v16(0, yt, 0);
    setColor(SH(r, 80), SH(g, 80), SH(b, 80));
    glVertex3v16(-w, ym, 0);  glVertex3v16(0, ym, -w);  glVertex3v16(0, yt, 0);
    glVertex3v16(0, ym, -w);  glVertex3v16(w, ym, 0);   glVertex3v16(0, yt, 0);
    setColor(SH(r, 65), SH(g, 65), SH(b, 65));
    glVertex3v16(w, ym, 0);   glVertex3v16(0, yb, 0);   glVertex3v16(0, ym, w);
    glVertex3v16(0, ym, w);   glVertex3v16(0, yb, 0);   glVertex3v16(-w, ym, 0);
    setColor(SH(r, 50), SH(g, 50), SH(b, 50));
    glVertex3v16(-w, ym, 0);  glVertex3v16(0, yb, 0);   glVertex3v16(0, ym, -w);
    glVertex3v16(0, ym, -w);  glVertex3v16(0, yb, 0);   glVertex3v16(w, ym, 0);
    glEnd();
}

static void drawBayaShape(void)
{
    /* Baya: cubito rojo con una hojita */
    drawBox(floattov16(0.15), floattov16(0.28), floattov16(0.15), 28, 5, 9);
    glPushMatrix();
    glTranslatef32(0, floattof32(0.28), 0);
    drawBox(floattov16(0.05), floattov16(0.08), floattov16(0.05), 6, 22, 6);
    glPopMatrix(1);
}

/* Gallina: cuerpo, cabeza con cresta y pico, patas */
static void drawHenShape(int heading)
{
    glRotateYi(heading & 0x7FFF);
    drawBox(floattov16(0.10), floattov16(0.14), floattov16(0.05), 31, 20, 4);          /* patas */
    glTranslatef32(0, floattof32(0.12), 0);
    drawBox(floattov16(0.17), floattov16(0.20), floattov16(0.24), 29, 28, 25);         /* cuerpo */
    glPushMatrix();
    glTranslatef32(0, floattof32(0.14), -floattof32(0.21));
    drawBox(floattov16(0.08), floattov16(0.17), floattov16(0.08), 29, 28, 25);         /* cabeza */
    glTranslatef32(0, floattof32(0.17), 0);
    drawBox(floattov16(0.03), floattov16(0.06), floattov16(0.05), 30, 4, 4);           /* cresta */
    glTranslatef32(0, -floattof32(0.08), -floattof32(0.1));
    drawBox(floattov16(0.03), floattov16(0.03), floattov16(0.05), 31, 20, 4);          /* pico */
    glPopMatrix(1);
}

static void drawItem(const Item *it)
{
    if (culled(it->x, it->z, 1)) return;
    fogFor(it->x, it->z);

    drawShadow(it->x, it->z, floattov16(0.25));

    glPushMatrix();
    glTranslatef32(it->x, terrainY(it->x, it->z) + it->y, it->z);

    if (IS_PLORT(it->kind)) {
        int t = it->kind - ITEM_PLORT0;
        glRotateYi(it->spin & 0x7FFF);
        drawPlort(slimeCol[t][0], slimeCol[t][1], slimeCol[t][2]);
    } else if (it->kind == ITEM_FOOD0) {
        drawBayaShape();
    } else if (it->kind == ITEM_FOOD0 + 2) {
        drawHenShape(it->heading);
    } else {
        /* Raiz: barra morada con hojas verdes arriba */
        drawBox(floattov16(0.09), floattov16(0.50), floattov16(0.09), 20, 8, 24);
        glPushMatrix();
        glTranslatef32(0, floattof32(0.50), 0);
        drawBox(floattov16(0.13), floattov16(0.12), floattov16(0.13), 6, 22, 6);
        glPopMatrix(1);
    }

    glPopMatrix(1);
}

/*
 * Terreno: solo se dibuja una ventana de 16 x 16 celdas alrededor del jugador
 * (lo demas "no existe" para el hardware) y se funde con el cielo a lo lejos.
 */
static unsigned short winC[17 * 17];

static void drawTerrain(void)
{
    int ci = (gpx >> 14) + GRID_OFF;
    int cj = (gpz >> 14) + GRID_OFF;
    int i0 = ci - 8, j0 = cj - 8;
    int a, b;
    f32 ox = 0, oy = 0, oz = 0;

    /* color de cada punto de la ventana, con niebla */
    for (b = 0; b <= 16; b++) {
        for (a = 0; a <= 16; a++) {
            int i = i0 + a, j = j0 + b;
            if (i < 0 || j < 0 || i >= GRID_N || j >= GRID_N) { winC[b * 17 + a] = 0; continue; }
            {
                f32 dx = I2F((i - GRID_OFF) * CELL) - gpx;
                f32 dz = I2F((j - GRID_OFF) * CELL) - gpz;
                int d2 = (mulf32(dx, dx) + mulf32(dz, dz)) >> 12;
                int k = clampi(((d2 - FOG_D0SQ) * 32) / (FOG_D1SQ - FOG_D0SQ), 0, 32);
                unsigned c = latC[j * GRID_N + i];
                int r = c & 31, g = (c >> 5) & 31, bl = (c >> 10) & 31;
                if (lightK < 32) {
                    r  = (r  * lightK) >> 5;
                    g  = (g  * lightK) >> 5;
                    bl = (bl * lightK) >> 5;
                }
                r  += ((skyR - r) * k) >> 5;
                g  += ((skyG - g) * k) >> 5;
                bl += ((skyB - bl) * k) >> 5;
                winC[b * 17 + a] = (unsigned short)RGB15(r, g, bl);
            }
        }
    }

    glPushMatrix();
    for (b = 0; b < 16; b++) {
        for (a = 0; a < 16; a++) {
            int i = i0 + a, j = j0 + b;
            f32 wx, wz, base, d00, d10, d01, d11;
            unsigned short c00, c10, c01, c11;

            if (i < 0 || j < 0 || i >= GRID_N - 1 || j >= GRID_N - 1) continue;

            wx = I2F((i - GRID_OFF) * CELL);
            wz = I2F((j - GRID_OFF) * CELL);
            if (culled(wx + I2F(2), wz + I2F(2), 3)) continue;

            /* alturas relativas al promedio de la celda, para no pasar del limite de +-8 */
            d00 = latH[j * GRID_N + i];
            d10 = latH[j * GRID_N + i + 1];
            d01 = latH[(j + 1) * GRID_N + i];
            d11 = latH[(j + 1) * GRID_N + i + 1];
            base = (d00 + d10 + d01 + d11) >> 2;
            d00 = clampi(d00 - base, -I2F(7), I2F(7));
            d10 = clampi(d10 - base, -I2F(7), I2F(7));
            d01 = clampi(d01 - base, -I2F(7), I2F(7));
            d11 = clampi(d11 - base, -I2F(7), I2F(7));
            c00 = winC[b * 17 + a];
            c10 = winC[b * 17 + a + 1];
            c01 = winC[(b + 1) * 17 + a];
            c11 = winC[(b + 1) * 17 + a + 1];

            glTranslatef32(wx - ox, base - oy, wz - oz);
            ox = wx;  oy = base;  oz = wz;

            glBegin(GL_TRIANGLES);
            glColor(c00); glVertex3v16(0, (v16)d00, 0);
            glColor(c10); glVertex3v16(floattov16(4.0) - 1, (v16)d10, 0);
            glColor(c01); glVertex3v16(0, (v16)d01, floattov16(4.0) - 1);

            glColor(c11); glVertex3v16(floattov16(4.0) - 1, (v16)d11, floattov16(4.0) - 1);
            glColor(c01); glVertex3v16(0, (v16)d01, floattov16(4.0) - 1);
            glColor(c10); glVertex3v16(floattov16(4.0) - 1, (v16)d10, 0);
            glEnd();
        }
    }
    glPopMatrix(1);
}

/* Planta: arbusto con bayas, verdura o brote */
static void drawPlant(const Plant *p)
{
    if (culled(p->x, p->z, 1)) return;
    fogFor(p->x, p->z);

    glPushMatrix();
    glTranslatef32(p->x, p->gy, p->z);

    if (p->stage == 1) {
        /* brote: crece con el tiempo */
        int pr = ((GROW_PLOT - p->timer) * 4096) / GROW_PLOT;       /* 0..4096 */
        v16 h = (v16)(floattof32(0.12) + mulf32(pr, floattof32(0.45)));
        drawPyramid(floattov16(0.16), 0, h, 8, 24, 8);
    } else if (p->stage == 2) {
        if (p->food == 0) {
            int k;
            drawPyramid(floattov16(0.65), 0, floattov16(0.9), 6, 20, 7);
            for (k = 0; k < p->count; k++) {
                glPushMatrix();
                glTranslatef32(floattof32(0.32) * (k - 1), floattof32(0.55) + (k & 1) * floattof32(0.14),
                               floattof32(0.42));
                glScalef32(2400, 2400, 2400);
                drawBayaShape();
                glPopMatrix(1);
            }
        } else {
            drawPyramid(floattov16(0.34), 0, floattov16(0.7), 8, 24, 8);
            drawBox(floattov16(0.1), floattov16(0.22), floattov16(0.1), 20, 8, 24);
        }
    }
    glPopMatrix(1);
}

/* Tierra oscura de un lugar de siembra */
static void drawPlot(const Plant *p)
{
    const v16 s = (v16)SPOT_HALF;
    const v16 e = (v16)(SPOT_HALF + floattof32(0.15));
    if (culled(p->x, p->z, 2)) return;
    fogFor(p->x, p->z);

    glPushMatrix();
    glTranslatef32(p->x, 0, p->z);
    glBegin(GL_QUADS);
    setColor(17, 12, 7);
    glVertex3v16(-e, floattov16(0.03), -e); glVertex3v16(e, floattov16(0.03), -e);
    glVertex3v16(e, floattov16(0.03), e);   glVertex3v16(-e, floattov16(0.03), e);
    setColor(8, 5, 3);
    glVertex3v16(-s, floattov16(0.06), -s); glVertex3v16(s, floattov16(0.06), -s);
    glVertex3v16(s, floattov16(0.06), s);   glVertex3v16(-s, floattov16(0.06), s);
    glEnd();
    glPopMatrix(1);
}


static void drawMarket(void)
{
    if (culled(MKT_X, MKT_Z, 4)) return;
    fogFor(MKT_X, MKT_Z);

    glPushMatrix();
    glTranslatef32(MKT_X, 0, MKT_Z);

    drawBox(floattov16(1.6), floattov16(2.0), floattov16(1.3), 6, 20, 22);
    drawPyramid(floattov16(1.9), floattov16(2.0), floattov16(3.0), 30, 26, 6);

    /* panel de venta en la cara este: se ilumina al vender */
    glBegin(GL_QUADS);
    if (saleFlash > 0) setColor(31, 31, 20);
    else               setColor(31, 18, 3);
    glVertex3v16(floattov16(1.64), floattov16(0.6), floattov16(-0.7));
    glVertex3v16(floattov16(1.64), floattov16(0.6), floattov16(0.7));
    glVertex3v16(floattov16(1.64), floattov16(1.8), floattov16(0.7));
    glVertex3v16(floattov16(1.64), floattov16(1.8), floattov16(-0.7));
    setColor(2, 2, 3);                             /* ranura */
    glVertex3v16(floattov16(1.68), floattov16(1.0), floattov16(-0.45));
    glVertex3v16(floattov16(1.68), floattov16(1.0), floattov16(0.45));
    glVertex3v16(floattov16(1.68), floattov16(1.3), floattov16(0.45));
    glVertex3v16(floattov16(1.68), floattov16(1.3), floattov16(-0.45));
    glEnd();

    glPopMatrix(1);
}

static void drawHouse(void)
{
    if (culled(HOUSE_X, HOUSE_Z, 4)) return;
    fogFor(HOUSE_X, HOUSE_Z);

    glPushMatrix();
    glTranslatef32(HOUSE_X, 0, HOUSE_Z);

    drawBox(floattov16(1.8), floattov16(1.8), floattov16(1.5), 24, 20, 14);
    drawPyramid(floattov16(2.1), floattov16(1.8), floattov16(3.0), 26, 8, 6);

    /* puerta en la cara sur (+z) */
    glBegin(GL_QUADS);
    setColor(10, 6, 3);
    glVertex3v16(floattov16(-0.45), 0, floattov16(1.54));
    glVertex3v16(floattov16(0.45), 0, floattov16(1.54));
    glVertex3v16(floattov16(0.45), floattov16(1.3), floattov16(1.54));
    glVertex3v16(floattov16(-0.45), floattov16(1.3), floattov16(1.54));
    glEnd();

    glPopMatrix(1);
}


/* Base cuadrada de una parcela + poste con boton verde (amarillo al activarlo) */
static void drawPad(int i)
{
    f32 cx = I2F(plotCX[i]), cz = I2F(plotCZ[i]);
    const v16 o = (v16)I2F(PAD_HALF);
    const v16 n = (v16)(I2F(PAD_HALF) - floattof32(0.3));
    int lit = (menuPlot == i || nearPlot == i);

    glPushMatrix();
    glTranslatef32(cx, 0, cz);
    glBegin(GL_QUADS);
    setColor(13, 9, 5);
    glVertex3v16(-o, floattov16(0.03), -o); glVertex3v16(o, floattov16(0.03), -o);
    glVertex3v16(o, floattov16(0.03), o);   glVertex3v16(-o, floattov16(0.03), o);
    setColor(plotType[i] == PLOT_CORRAL ? 14 : 24, plotType[i] == PLOT_CORRAL ? 22 : 20,
             plotType[i] == PLOT_CORRAL ? 10 : 13);
    glVertex3v16(-n, floattov16(0.05), -n); glVertex3v16(n, floattov16(0.05), -n);
    glVertex3v16(n, floattov16(0.05), n);   glVertex3v16(-n, floattov16(0.05), n);
    glEnd();

    glTranslatef32(0, 0, -BTN_DZ);                       /* poste del boton */
    if (plotType[i] == PLOT_GARDEN) {                    /* depositador: tubo con anillos verdes */
        drawBox(floattov16(0.34), floattov16(1.3), floattov16(0.34), 11, 12, 14);
        glTranslatef32(0, floattof32(0.7), 0);
        drawBox(floattov16(0.4), floattov16(0.12), floattov16(0.4), 8, 29, 10);
        glTranslatef32(0, floattof32(0.4), 0);
        drawBox(floattov16(0.4), floattov16(0.12), floattov16(0.4), 8, 29, 10);
        glTranslatef32(0, floattof32(0.6), 0);
        drawBox(floattov16(0.2), floattov16(0.14), floattov16(0.2), lit ? 31 : 6, lit ? 29 : 27, lit ? 6 : 8);
    } else {
        drawBox(floattov16(0.12), floattov16(0.8), floattov16(0.12), 12, 12, 14);
        glTranslatef32(0, floattof32(0.8), 0);
        if (lit) drawBox(floattov16(0.22), floattov16(0.14), floattov16(0.22), 31, 29, 6);
        else     drawBox(floattov16(0.22), floattov16(0.14), floattov16(0.22), 6, 27, 8);
    }
    glPopMatrix(1);
}

/* Un lado de la barrera de energia: panel translucido (along = 1: a lo largo de x) */
static void drawBarrierSide(int cx, int cz, int along)
{
    const v16 h = (v16)I2F(PAD_HALF);
    const v16 top = floattov16(2.3);
    f32 fx = I2F(cx), fz = I2F(cz);

    if (culled(fx, fz, PAD_HALF + 1)) return;
    glPushMatrix();
    glTranslatef32(fx, 0, fz);
    glBegin(GL_QUADS);
    setColor(4, 16, 17);
    if (along) { glVertex3v16(-h, 0, 0); glVertex3v16(h, 0, 0); }
    else       { glVertex3v16(0, 0, -h); glVertex3v16(0, 0, h); }
    setColor(9, 24, 25);
    if (along) { glVertex3v16(h, top, 0); glVertex3v16(-h, top, 0); }
    else       { glVertex3v16(0, top, h); glVertex3v16(0, top, -h); }
    glEnd();
    glPopMatrix(1);
}

/* Pilar brillante en una esquina del corral */
static void drawBarrierPost(int x, int z)
{
    glPushMatrix();
    glTranslatef32(I2F(x), 0, I2F(z));
    drawBox(floattov16(0.2), floattov16(2.5), floattov16(0.2), 9, 11, 12);
    glTranslatef32(0, floattof32(0.3), 0);
    drawBox(floattov16(0.23), floattov16(1.9), floattov16(0.07), 22, 31, 8);   /* franja de neon */
    glPopMatrix(1);
}

/* Corral: pilares en las esquinas y paredes de energia (translucidas) */
static void drawCorral(int i)
{
    int cx = plotCX[i], cz = plotCZ[i];
    int h = PAD_HALF;

    fogFor(I2F(cx), I2F(cz));
    drawBarrierPost(cx - h, cz - h);
    drawBarrierPost(cx + h, cz - h);
    drawBarrierPost(cx - h, cz + h);
    drawBarrierPost(cx + h, cz + h);

    if (plotUp[i] & UP_COLLECTOR) {                      /* tanque del recolector */
        glPushMatrix();
        glTranslatef32(I2F(cx - h + 1), 0, I2F(cz - h + 1));
        drawBox(floattov16(0.45), floattov16(0.9), floattov16(0.45), 10, 22, 26);
        glPopMatrix(1);
    }
    if (plotUp[i] & UP_FEEDER) {                         /* alimentador */
        glPushMatrix();
        glTranslatef32(I2F(cx + h - 1), 0, I2F(cz - h + 1));
        drawBox(floattov16(0.4), floattov16(1.3), floattov16(0.4), 27, 16, 6);
        glPopMatrix(1);
    }

    glPolyFmt(POLY_ALPHA(9) | POLY_CULL_NONE | POLY_ID(2));
    drawBarrierSide(cx, cz - h, 1);
    drawBarrierSide(cx, cz + h, 1);
    drawBarrierSide(cx - h, cz, 0);
    drawBarrierSide(cx + h, cz, 0);
    glPolyFmt(POLY_ALPHA(31) | POLY_CULL_NONE | POLY_ID(1));
}

/* Silo: torre de seis lados con techo */
static void drawSilo(int i)
{
    const v16 y1 = floattov16(3.6);
    const v16 y2 = floattov16(4.7);
    int k, j;

    glPushMatrix();
    glTranslatef32(I2F(plotCX[i]), 0, I2F(plotCZ[i]));
    glScalef32(floattof32(1.7), 4096, floattof32(1.7));

    glBegin(GL_QUADS);
    for (k = 0; k < 6; k++) {
        j = (k + 1) % 6;
        setColor(20 - (k & 1) * 3, 22 - (k & 1) * 3, 25 - (k & 1) * 3);
        glVertex3v16(HX[k], 0, HZ[k]); glVertex3v16(HX[j], 0, HZ[j]);
        glVertex3v16(HX[j], y1, HZ[j]); glVertex3v16(HX[k], y1, HZ[k]);
    }
    glEnd();
    glBegin(GL_TRIANGLES);
    for (k = 0; k < 6; k++) {
        j = (k + 1) % 6;
        setColor(27 - (k & 1) * 3, 8, 6);
        glVertex3v16(HX[k], y1, HZ[k]); glVertex3v16(HX[j], y1, HZ[j]);
        glVertex3v16(0, y2, 0);
    }
    glEnd();
    glPopMatrix(1);
}

/* Todo lo de una parcela */
static void drawPlotStructure(int i)
{
    f32 cx = I2F(plotCX[i]), cz = I2F(plotCZ[i]);
    if (culled(cx, cz, 8)) return;
    fogFor(cx, cz);
    drawPad(i);
    if (plotType[i] == PLOT_CORRAL)      drawCorral(i);
    else if (plotType[i] == PLOT_SILO)   drawSilo(i);
}

/*
 * Aspiradora que se ve en la esquina inferior derecha (en espacio de camara).
 * La boquilla se agranda y se achica al tragar algo y al disparar.
 */
static void drawViewmodel(int vac)
{
    int savedLight = lightK;
    if (lightK < 22) lightK = 22;                        /* la aspiradora no se apaga de noche */
    int bob = vac ? (sinLerp((tick * 2600) & 0x7FFF) >> 6) : 0;
    f32 sc = 4096;
    f32 recoil = 0;

    if (nozAbsorb > 0) {
        int ph = (ABSORB_FRAMES - nozAbsorb) * ANG(180) / ABSORB_FRAMES;
        sc += mulf32(sinLerp(ph), floattof32(0.45));
    }
    if (nozFire > 0) {
        int ph = (FIRE_FRAMES - nozFire) * ANG(180) / FIRE_FRAMES;
        sc += mulf32(sinLerp(ph), floattof32(0.30));
        recoil = mulf32(sinLerp(ph), floattof32(0.10));
    }

    glPushMatrix();
    glTranslatef32(floattof32(0.42), floattof32(-0.45) + bob, floattof32(-1.0) + recoil);
    glRotateYi(ANG(6));

    /* cuerpo */
    drawBox(floattov16(0.07), floattov16(0.08), floattov16(0.45), 10, 11, 13);

    /* boquilla: se ilumina al aspirar y cambia de tamano */
    glPushMatrix();
    glTranslatef32(0, floattof32(0.04), floattof32(-0.45));
    glScalef32(sc, sc, sc);
    glTranslatef32(0, floattof32(-0.05), 0);
    if (vac) drawBox(floattov16(0.10), floattov16(0.10), floattov16(0.06), 10, 26, 31);
    else     drawBox(floattov16(0.10), floattov16(0.10), floattov16(0.06), 6, 10, 18);
    glPopMatrix(1);

    glPopMatrix(1);
    lightK = savedLight;
}

/* Mira en el centro de la pantalla */
static void drawCrosshair(void)
{
    const v16 L = floattov16(0.03);
    const v16 T = floattov16(0.004);
    const v16 Z = floattov16(-0.5);

    glColor(RGB15(31, 31, 31));
    glBegin(GL_QUADS);
    glVertex3v16(-L, -T, Z); glVertex3v16(L, -T, Z);
    glVertex3v16(L, T, Z);   glVertex3v16(-L, T, Z);
    glVertex3v16(-T, -L, Z); glVertex3v16(T, -L, Z);
    glVertex3v16(T, L, Z);   glVertex3v16(-T, L, Z);
    glEnd();
}

/* ------------------------------------------------------------------ */
/* Texturas del cielo: 512x64, 64 colores, comprimidas con RLE (pares cuenta,indice).
 * Una mitad del circulo usa la textura y la otra su espejo, asi no hay costura. */
static const u8 SKY_DAY_RLE[8698] = {3,58,89,59,4,54,3,51,1,54,1,52,2,51,1,46,3,45,1,46,1,51,1,53,1,57,1,58,2,59,1,55,8,59,1,60,18,62,2,61,4,59,7,60,2,61,2,55,1,53,1,30,1,4,1,2,4,1,18,0,1,1,1,3,1,30,1,41,1,55,1,54,1,59,51,62,35,63,1,55,4,48,1,41,1,30,1,5,1,4,1,3,2,2,8,1,10,2,3,3,1,4,1,6,1,5,1,35,1,61,1,60,25,62,1,60,1,54,1,51,4,50,4,48,1,50,2,54,2,59,1,61,33,62,1,61,4,60,115,59,1,58,5,59,5,60,4,59,2,58,4,59,3,60,4,59,2,58,3,59,4,60,4,59,2,58,3,59,4,60,4,59,1,58,1,60,3,59,6,60,4,58,5,60,4,58,4,60,4,58,5,60,1,59,2,57,2,54,1,53,1,51,1,57,1,52,1,54,3,57,1,53,1,51,3,46,1,45,1,46,2,51,2,53,1,57,1,58,20,59,2,60,1,59,1,54,1,60,9,63,2,62,1,61,3,63,1,60,1,41,1,5,1,2,4,1,23,0,1,2,1,30,1,48,1,57,1,60,74,62,1,61,1,62,1,60,1,48,1,36,1,35,1,30,3,5,1,4,6,3,6,2,10,3,8,4,1,6,2,30,1,41,1,48,1,63,2,60,26,62,1,60,1,59,4,57,2,58,1,59,24,62,1,61,8,60,1,59,3,58,17,59,3,60,4,59,2,58,3,59,4,60,5,59,4,60,4,59,4,60,5,59,4,60,4,59,4,60,5,59,4,60,5,59,3,60,5,59,4,60,5,59,3,60,5,59,4,60,5,59,3,60,8,59,15,58,3,59,10,58,3,59,10,58,3,59,9,58,1,60,2,59,1,60,35,58,3,57,3,54,3,57,1,58,3,57,1,53,1,51,1,46,5,45,1,46,1,51,1,53,1,57,1,58,7,60,11,59,1,55,1,62,1,63,1,60,1,41,1,35,1,30,3,5,1,4,5,3,1,4,3,5,1,3,4,2,3,1,23,0,1,1,1,5,1,36,1,50,3,54,1,61,69,62,1,61,1,58,1,41,1,5,1,4,8,3,6,4,15,6,2,4,5,6,1,30,1,35,1,55,3,63,1,60,14,62,1,63,1,62,1,60,1,58,2,57,2,58,3,57,1,58,2,60,2,54,5,60,1,62,4,61,1,60,1,61,1,60,6,61,23,59,1,60,1,58,2,59,1,60,3,58,4,60,2,58,1,60,3,59,10,58,3,59,94,58,1,59,3,57,1,54,1,57,7,54,4,57,9,54,4,57,8,54,5,57,8,54,5,57,25,54,5,57,4,54,3,57,1,56,2,57,5,54,10,57,1,56,1,53,1,51,1,47,1,46,2,45,1,46,1,51,1,53,1,58,1,57,5,58,10,60,1,52,1,50,1,36,1,5,1,3,1,2,1,1,10,0,4,1,7,2,8,1,15,0,3,1,1,5,1,41,1,51,1,60,1,54,1,59,68,62,2,61,1,60,1,50,1,36,1,35,8,30,1,6,16,4,5,6,1,30,1,35,1,37,1,41,1,48,1,60,2,63,1,59,1,55,1,60,4,62,2,60,3,62,3,60,2,61,3,60,1,58,2,56,3,53,3,57,1,59,3,58,8,59,3,54,1,55,2,54,2,55,12,59,18,60,13,58,1,57,7,54,1,57,1,54,3,57,7,54,5,57,4,54,4,57,4,54,5,57,4,54,4,57,4,54,5,57,4,54,4,57,5,54,4,57,4,54,4,57,5,54,4,57,4,54,4,57,5,54,4,57,1,54,69,57,1,54,40,57,1,54,1,55,1,58,1,57,2,56,3,51,3,53,2,56,3,54,5,57,4,58,1,53,1,50,1,30,1,3,28,2,8,1,11,0,4,1,1,2,1,5,1,36,1,50,2,63,1,59,1,60,1,61,3,59,1,60,1,61,58,62,1,63,4,60,1,62,9,63,1,59,1,35,2,30,7,35,6,30,2,35,1,37,1,41,1,48,1,58,4,63,1,60,1,58,4,57,4,56,8,53,2,51,5,53,1,51,3,53,1,54,2,57,1,58,19,63,1,58,4,54,3,58,3,60,10,58,1,60,9,58,3,57,12,54,3,57,1,54,3,57,1,54,3,57,1,54,96,57,2,54,81,57,3,54,4,57,4,54,28,57,3,56,1,52,10,54,1,57,1,53,1,52,1,30,2,4,7,6,9,4,5,3,13,2,7,1,11,0,1,1,1,2,1,5,1,30,1,48,1,54,6,63,1,61,3,59,3,62,8,61,22,62,1,60,1,62,13,60,3,58,2,60,2,58,1,57,1,56,5,57,1,58,4,57,2,53,1,57,3,63,3,60,1,58,5,60,6,63,1,58,1,57,1,53,21,45,1,46,3,51,1,53,1,57,2,53,2,52,1,60,3,63,1,62,1,48,1,41,1,35,2,30,3,5,2,4,4,3,3,5,2,30,1,35,1,41,1,48,1,59,3,63,1,60,2,57,1,54,2,57,3,58,1,57,5,54,4,57,11,54,22,57,1,54,96,57,1,54,1,57,2,54,1,57,76,54,5,57,2,54,2,52,1,56,3,57,4,52,3,54,2,52,8,54,8,57,1,54,5,57,1,54,4,57,6,54,1,52,1,56,2,50,1,37,1,30,2,6,4,4,6,6,1,4,5,6,1,4,1,6,17,4,7,3,5,2,3,1,3,0,1,1,3,3,1,4,1,5,2,30,1,36,1,48,1,63,2,60,1,61,1,60,1,61,7,63,1,62,1,59,1,60,1,61,9,62,4,60,7,58,3,57,1,58,1,56,4,57,10,53,2,51,1,53,6,46,14,45,1,46,2,51,2,47,1,53,4,51,6,45,1,40,11,45,1,46,2,51,3,53,1,56,2,58,1,60,2,59,1,55,1,54,1,61,2,63,1,54,1,41,1,32,1,30,1,5,1,3,1,2,2,1,16,0,2,1,1,2,1,3,1,5,2,30,1,36,1,50,2,63,1,58,1,52,2,54,1,52,7,54,2,51,1,54,8,57,1,54,14,57,108,54,2,52,2,56,2,52,2,56,1,53,1,54,2,52,1,56,1,57,3,56,2,57,2,56,2,57,3,56,1,57,3,56,1,57,3,56,2,57,2,56,2,57,3,56,1,57,3,56,2,57,2,56,2,57,2,56,2,57,3,56,1,57,3,56,2,57,2,56,2,57,3,56,1,57,1,56,2,52,1,54,13,52,2,53,11,52,2,56,5,52,9,54,3,57,3,54,3,57,2,54,8,57,1,55,1,54,1,45,1,37,2,30,4,6,8,4,1,6,19,4,9,6,7,4,3,3,1,2,1,1,6,0,1,1,1,2,1,5,1,35,1,48,2,63,1,60,1,48,2,41,2,36,2,41,1,54,2,63,1,62,2,59,1,60,9,62,4,60,3,58,2,57,1,53,2,57,1,53,1,51,7,53,7,51,3,46,38,45,1,46,5,53,2,57,1,58,3,60,2,62,1,60,1,59,1,60,2,59,1,55,1,59,1,63,1,60,1,41,1,30,1,5,1,3,1,2,1,1,28,0,1,1,1,2,1,3,1,5,1,30,1,36,1,50,1,60,1,63,1,61,1,54,4,50,1,51,1,57,2,63,1,54,1,53,1,56,2,57,1,54,3,57,1,54,3,57,7,54,1,57,110,56,8,52,2,53,67,52,3,53,1,56,21,52,3,53,2,56,1,53,3,52,1,53,11,56,1,57,8,54,9,57,1,54,1,57,1,58,2,60,1,50,1,41,1,37,1,35,3,30,6,6,32,4,3,6,3,4,1,3,2,2,2,1,6,0,1,1,1,4,2,5,1,4,1,3,1,2,2,1,1,0,2,1,1,2,1,5,1,30,1,41,1,61,1,63,1,59,13,62,5,58,1,57,1,58,3,57,3,58,16,57,1,56,2,57,2,56,4,53,1,46,17,45,2,46,2,51,2,53,3,57,2,58,4,60,1,61,3,55,2,52,2,54,3,52,1,54,1,58,1,63,1,48,1,30,1,5,1,2,1,1,4,0,2,1,25,0,4,1,1,0,1,1,1,2,1,4,3,5,2,3,4,2,1,3,1,5,1,30,1,41,1,48,1,51,1,57,7,54,1,57,8,56,2,52,1,53,172,52,1,56,11,53,4,51,2,53,4,51,16,53,6,51,14,52,2,56,1,53,3,52,4,56,1,52,14,54,1,58,1,60,2,63,1,60,1,57,1,54,2,48,3,41,1,35,2,30,1,5,1,6,2,3,16,4,2,6,7,4,3,6,2,4,2,3,4,2,7,1,3,2,11,1,1,2,1,5,1,35,1,50,1,61,20,62,20,63,1,62,1,60,1,58,1,57,1,56,1,53,2,51,2,46,10,45,1,51,6,53,1,57,3,58,1,60,5,62,1,61,2,54,2,55,1,61,10,63,1,62,1,55,1,35,1,5,1,3,1,2,6,1,27,0,6,1,2,2,5,1,5,0,3,1,1,4,1,35,1,48,1,50,1,52,7,56,1,53,119,52,3,51,4,53,3,51,3,53,3,51,4,53,3,51,3,53,3,51,4,53,3,51,3,53,3,51,4,53,3,51,2,53,4,51,3,53,4,51,3,53,18,51,3,53,5,51,4,53,11,51,8,53,1,51,15,52,3,56,2,57,1,53,12,54,5,57,2,58,1,53,1,48,1,30,2,5,2,3,3,2,1,3,11,4,2,6,2,4,12,6,10,4,5,3,14,4,2,3,1,30,1,50,1,60,12,62,28,63,2,60,3,57,1,53,4,51,2,53,2,57,1,56,5,58,1,61,1,60,5,61,10,62,3,61,1,55,1,63,1,54,1,41,2,30,5,5,3,30,1,5,1,2,1,1,3,2,5,1,1,0,28,1,11,2,6,3,1,4,1,6,1,5,1,37,1,50,1,52,1,53,4,56,9,52,1,51,2,53,2,51,3,53,3,51,102,53,118,51,2,53,2,52,1,51,1,52,1,51,11,52,1,53,9,56,9,54,1,51,1,50,1,37,1,5,1,4,4,3,14,4,15,6,14,4,6,6,5,4,2,6,3,30,1,35,1,41,1,60,1,55,13,62,30,63,7,60,1,61,13,62,3,61,5,59,1,60,1,59,1,60,1,61,1,60,3,62,1,52,1,48,1,30,1,3,1,1,7,0,1,1,6,2,23,1,5,2,9,3,8,4,4,6,1,4,2,6,2,30,1,41,1,52,3,50,3,52,1,53,5,52,1,51,3,53,235,51,2,50,6,51,1,53,2,56,1,53,10,52,1,53,2,56,1,53,3,51,6,57,2,52,1,51,1,48,1,41,1,37,1,35,4,30,7,6,12,4,16,6,13,4,4,3,1,6,1,41,1,60,3,63,1,62,1,61,13,62,36,63,9,62,3,61,2,59,1,61,10,63,1,60,1,61,1,55,1,52,1,50,1,48,1,36,1,5,4,1,2,0,3,1,10,2,11,1,4,2,3,3,6,4,18,6,4,4,1,6,1,30,1,37,1,41,1,52,1,58,1,57,1,50,5,51,2,53,124,51,35,49,1,50,16,49,1,50,59,49,1,51,1,49,5,51,5,50,1,47,5,46,2,47,5,51,1,53,3,51,7,52,3,56,2,53,1,52,3,56,1,57,1,56,2,58,3,60,1,58,1,57,2,50,4,41,1,37,3,35,6,30,4,6,6,4,25,6,1,5,1,30,1,41,1,54,1,55,2,61,17,62,32,63,8,62,1,61,3,60,4,63,1,59,1,48,1,36,2,30,3,5,1,4,9,3,10,2,2,3,13,2,4,3,4,4,23,6,4,4,4,6,2,30,1,37,1,48,2,53,2,51,2,53,19,51,112,49,2,50,16,49,1,50,97,49,1,50,4,49,3,50,1,51,1,49,2,47,1,46,11,45,2,46,3,47,1,51,1,53,2,56,1,53,5,52,1,53,3,56,4,52,1,57,4,54,1,57,2,58,2,60,1,62,6,63,1,62,1,60,1,50,2,41,2,35,5,30,2,6,19,4,1,6,1,35,1,41,1,48,2,63,3,61,19,62,32,63,5,62,1,61,1,59,1,60,3,63,1,55,1,41,2,30,1,5,1,3,1,2,1,1,10,0,5,1,4,2,8,3,6,2,4,3,4,4,23,6,4,4,5,6,2,30,1,35,1,37,1,46,1,51,3,56,20,51,8,49,1,50,16,49,1,50,156,49,43,47,24,49,1,47,1,46,5,45,3,40,2,45,1,42,2,45,1,46,1,47,6,51,8,52,1,56,1,57,2,56,1,57,9,54,1,52,1,57,1,56,4,57,1,58,2,60,3,63,1,62,2,58,1,45,1,35,9,30,2,6,7,30,1,35,1,41,1,55,1,59,1,60,2,59,3,60,21,62,26,63,7,62,1,61,1,60,2,63,1,60,1,41,1,30,1,5,1,3,1,2,1,1,4,0,13,1,6,2,13,3,5,4,20,6,5,4,5,6,2,30,1,35,1,37,1,41,1,48,1,50,1,52,3,56,1,53,2,51,1,50,12,51,127,49,90,47,17,46,17,47,7,49,1,50,1,49,2,51,2,49,1,47,4,46,10,45,2,46,1,47,9,51,3,53,1,56,1,52,2,53,3,56,1,57,1,54,1,55,1,54,1,57,1,54,11,57,1,54,1,59,5,63,1,60,9,58,1,59,1,62,3,63,1,60,2,54,1,55,1,54,4,59,4,60,49,62,1,61,1,58,1,63,1,41,1,30,1,4,1,2,12,1,4,2,7,3,19,4,13,6,7,4,5,6,3,30,2,35,1,37,1,41,1,48,1,51,4,56,1,52,2,51,3,50,2,51,1,50,1,51,1,50,3,51,1,50,4,49,3,50,13,49,115,47,111,46,15,47,6,49,7,47,1,49,1,50,1,49,1,52,2,53,1,51,1,50,3,47,2,46,12,45,3,46,2,45,2,46,5,47,5,51,3,53,3,57,6,56,2,52,1,57,1,54,1,52,7,54,1,55,2,57,4,58,1,59,1,55,12,59,48,62,1,58,1,54,1,41,1,5,1,2,3,1,6,2,5,3,3,4,38,6,2,4,3,6,4,30,2,35,1,37,1,41,1,48,1,51,1,56,3,58,3,56,2,53,3,51,2,50,2,51,5,50,1,49,1,47,3,49,5,47,8,49,13,47,158,46,60,44,8,46,9,47,2,46,1,44,1,45,2,46,8,45,5,40,5,45,2,46,1,47,2,49,5,51,8,47,9,46,2,45,6,46,1,47,3,51,2,53,2,51,2,46,4,45,4,46,4,51,1,53,3,56,9,58,8,59,9,60,37,62,1,60,1,61,1,50,1,30,1,3,1,1,3,2,3,3,3,4,12,6,13,4,3,6,1,4,13,6,2,4,4,6,1,30,1,37,2,48,1,53,1,56,4,58,1,56,1,57,6,51,1,50,8,51,3,50,1,51,1,58,1,60,1,58,2,60,2,56,1,52,1,53,1,52,2,56,2,58,1,56,1,53,1,49,14,47,115,46,123,44,1,46,2,47,2,46,5,45,1,42,1,45,5,40,9,37,2,40,1,42,5,45,1,46,2,47,3,51,2,52,2,53,1,56,2,53,2,56,6,52,9,53,1,52,4,51,1,46,11,45,2,46,3,51,2,53,4,56,2,57,1,56,3,57,9,54,13,59,28,62,3,60,1,55,1,35,2,5,1,6,17,4,10,6,4,30,19,6,3,30,1,35,1,41,1,48,1,56,1,52,4,53,7,51,3,53,9,51,2,49,1,53,1,56,1,49,1,36,2,30,2,5,1,4,7,3,2,5,2,30,1,35,1,44,1,53,1,47,10,44,5,46,235,44,2,46,1,47,7,46,3,44,1,45,1,42,2,40,17,37,4,40,5,45,1,46,2,47,5,51,12,52,1,56,2,52,1,56,1,52,2,57,5,51,3,53,7,51,6,53,2,51,1,54,1,57,2,54,9,57,3,54,41,59,1,58,1,60,1,63,1,58,1,48,1,41,1,37,2,35,12,30,3,35,1,36,3,41,1,44,1,48,1,50,1,51,1,57,3,58,1,52,1,48,6,41,3,37,1,36,2,37,3,41,1,48,1,50,1,53,1,56,2,58,1,56,3,52,12,51,8,49,1,50,1,47,1,49,1,51,1,41,1,30,1,5,1,3,1,2,1,1,15,0,1,1,1,3,1,5,1,32,1,41,1,46,1,49,4,56,2,53,1,49,1,46,115,44,111,43,13,44,8,46,2,47,2,46,4,44,1,43,4,42,1,45,2,43,1,42,3,43,1,45,1,42,4,40,9,37,2,40,3,45,2,46,1,47,1,50,1,51,2,50,4,51,8,52,4,56,1,52,4,57,9,54,3,57,1,56,5,57,15,54,43,59,1,55,1,59,1,60,1,62,16,63,4,60,3,58,1,57,1,54,6,57,3,58,4,57,5,58,3,57,1,53,2,52,17,51,3,49,1,47,3,49,1,47,4,49,1,51,1,41,1,30,1,3,1,2,6,1,16,0,1,1,1,2,1,3,1,4,4,5,2,30,1,32,1,36,1,44,1,46,2,43,1,44,234,43,6,44,2,43,7,44,2,46,4,44,6,46,3,44,4,45,14,40,5,45,1,46,1,45,2,46,1,47,1,51,3,47,7,51,12,52,11,54,5,57,26,54,26,59,9,54,5,52,1,54,2,57,2,54,2,57,14,54,1,57,12,52,1,51,1,52,17,51,8,49,1,53,1,56,1,58,1,56,1,53,1,50,1,48,1,44,1,41,1,35,1,30,1,3,5,2,5,1,25,0,1,1,1,2,1,3,1,5,1,35,1,41,1,42,2,43,2,42,106,43,107,42,18,43,1,42,1,43,2,44,1,46,2,47,6,49,1,47,12,44,5,43,6,45,3,42,18,45,7,46,4,50,11,51,7,52,1,51,1,57,7,54,7,57,1,58,1,56,1,52,23,54,2,52,23,54,3,52,1,57,4,52,4,57,2,54,5,57,2,54,20,52,13,51,9,49,1,47,2,49,1,52,1,53,1,43,1,35,1,30,2,5,1,4,4,3,1,2,2,1,4,2,13,1,6,2,14,3,2,2,1,3,1,32,1,39,1,41,207,42,9,40,16,42,1,40,1,44,1,47,1,44,1,41,1,36,1,35,6,30,1,32,1,35,1,41,1,44,1,49,1,47,1,44,1,43,7,44,2,43,4,44,3,43,6,42,7,45,2,44,7,46,5,47,2,49,1,47,11,50,8,51,14,52,3,57,8,54,17,52,2,54,3,52,3,54,22,52,3,54,1,52,5,54,1,57,20,52,16,51,10,49,3,47,1,49,2,53,1,52,1,44,1,30,1,5,1,3,2,1,5,0,4,1,10,2,4,3,6,4,14,6,6,4,1,6,1,32,1,39,1,40,109,42,102,40,1,39,19,40,2,42,1,35,1,30,1,5,1,3,2,2,2,1,5,0,1,1,1,2,1,3,1,5,1,30,1,36,1,42,2,44,3,43,1,47,2,53,1,47,1,44,4,43,2,42,2,41,3,42,2,43,6,45,4,44,2,47,15,49,2,47,3,50,2,49,9,51,25,52,16,57,6,52,16,54,7,57,27,52,12,51,15,49,1,47,1,49,1,53,2,56,1,49,1,41,1,36,1,32,1,30,1,4,2,1,1,0,5,1,5,2,4,3,5,4,23,6,3,4,3,6,2,30,1,35,1,37,1,41,111,40,112,39,1,42,7,44,1,42,1,37,1,30,1,5,1,2,7,1,10,0,1,2,7,3,1,5,1,30,1,32,1,41,2,44,3,47,3,49,1,53,1,52,1,49,1,47,3,44,2,46,1,44,5,46,2,47,13,49,2,47,4,46,12,45,5,46,2,47,1,50,2,51,6,52,4,51,64,52,9,51,2,50,2,49,3,51,21,49,2,47,1,53,1,50,1,41,2,30,1,5,1,3,2,2,4,1,4,2,4,3,4,4,26,6,2,4,4,6,3,30,1,35,1,36,1,39,3,42,2,39,1,40,2,39,1,41,8,39,4,40,98,39,1,38,3,39,2,38,101,39,1,40,1,37,1,32,2,30,7,5,1,2,7,1,22,0,1,1,1,3,9,5,2,30,1,36,1,44,1,49,1,47,3,44,1,46,1,47,1,46,17,47,6,49,2,47,1,46,1,45,3,44,4,45,1,40,2,45,1,40,6,45,1,46,2,47,3,50,6,51,2,52,2,51,12,52,9,51,1,47,3,51,5,52,8,51,11,52,2,51,6,50,2,47,3,46,6,47,17,49,10,47,1,46,1,44,1,36,1,30,1,5,1,3,1,2,1,1,3,2,3,3,3,4,33,6,2,4,3,6,1,30,1,35,1,36,2,39,1,42,1,43,2,42,1,40,117,39,108,38,1,37,1,36,1,30,1,5,1,3,3,2,9,1,9,0,3,1,17,0,5,1,6,0,1,1,1,3,1,5,1,32,1,41,1,44,1,47,1,49,1,47,1,46,2,44,4,46,11,47,4,49,2,47,2,49,2,47,3,46,4,45,16,40,2,43,3,45,1,44,1,45,4,46,9,47,2,46,3,45,1,44,6,45,1,46,1,47,1,50,5,51,12,50,3,47,1,49,1,47,1,46,1,47,2,46,5,44,2,45,2,44,1,46,3,47,12,49,18,47,1,44,1,41,1,30,1,3,2,2,3,3,7,4,6,6,2,4,1,3,1,4,24,6,1,5,2,30,1,32,1,36,1,39,1,42,3,40,10,39,20,38,1,39,16,38,1,39,16,38,1,39,88,38,1,37,3,38,1,37,5,38,1,37,1,38,1,37,55,38,6,37,3,38,2,37,1,30,1,4,1,3,3,4,2,3,5,2,13,1,2,2,5,1,13,0,9,1,4,0,1,1,1,5,3,30,1,35,1,41,1,46,1,47,17,44,9,47,6,46,1,45,1,44,1,43,1,45,4,40,24,37,8,40,1,42,2,45,1,43,3,45,2,46,1,44,1,47,2,46,10,45,1,44,3,46,5,44,2,45,7,44,4,46,3,47,6,49,14,47,3,48,7,47,1,48,1,46,1,47,1,53,1,35,1,30,3,5,8,30,3,35,1,36,1,37,1,30,1,6,2,3,3,4,8,6,11,30,2,35,1,36,1,37,1,40,3,42,1,40,6,39,20,38,2,37,2,38,1,37,4,38,1,37,3,38,1,37,3,38,2,37,6,38,1,37,9,38,1,37,16,38,1,37,7,38,1,37,8,38,1,37,15,38,2,37,2,38,1,37,4,38,1,37,3,38,1,37,3,38,11,37,1,38,12,37,1,38,12,37,3,36,3,37,4,36,5,37,5,38,4,37,4,38,4,37,1,36,4,38,4,37,4,38,4,37,5,38,4,37,5,38,4,37,2,38,3,36,1,35,2,30,4,6,1,4,5,3,8,4,13,3,6,2,6,1,1,0,2,1,5,2,5,1,5,0,1,1,1,2,1,4,1,30,1,35,2,41,8,42,8,40,7,42,7,40,3,42,7,40,37,37,8,40,4,42,4,45,9,44,4,46,4,44,7,46,12,47,2,49,7,47,1,49,2,56,1,49,1,44,1,43,1,42,2,41,1,43,1,41,1,35,1,30,1,5,5,3,11,5,8,30,3,35,1,36,1,37,2,39,3,41,4,42,4,43,2,42,2,39,1,40,1,39,2,38,6,39,9,38,5,37,3,38,3,37,1,38,3,37,2,38,3,37,1,38,7,37,1,38,7,37,1,38,4,37,1,38,39,37,1,38,9,37,1,38,5,37,1,38,3,37,1,38,7,37,2,38,28,37,1,36,1,37,4,36,1,37,42,36,2,37,2,36,2,37,2,36,3,37,6,36,1,37,1,36,2,37,1,36,7,37,5,36,1,37,1,36,1,37,1,38,1,37,1,36,2,35,1,34,3,30,6,6,3,4,17,6,5,4,3,3,10,2,6,1,8,0,1,2,1,14,1,36,1,40,3,43,1,42,2,41,1,42,1,40,1,42,10,40,60,37,9,40,4,42,1,43,1,42,1,45,2,43,1,45,7,44,8,46,2,48,1,46,8,47,1,44,1,48,2,46,5,44,1,42,1,44,1,47,1,36,1,30,2,5,1,4,7,3,1,2,7,1,7,2,2,3,1,4,1,6,1,5,1,35,1,44,1,42,2,43,2,44,2,43,3,42,3,40,11,39,2,38,1,39,1,38,1,39,5,38,1,39,1,38,1,39,4,38,2,37,11,38,3,37,1,36,3,37,2,36,16,37,1,36,1,37,1,36,3,37,6,36,2,37,66,36,2,37,34,36,17,35,61,36,1,37,1,36,1,37,4,38,1,36,2,35,1,32,4,30,26,6,3,4,7,3,6,2,6,1,3,0,1,1,1,5,2,35,1,37,1,41,2,47,1,44,23,42,24,40,1,37,1,40,1,42,1,45,1,42,4,40,3,45,6,40,2,37,4,40,3,42,1,41,1,42,6,43,11,44,1,47,2,46,2,44,1,48,3,44,1,46,13,44,2,43,4,42,2,40,4,37,1,35,1,5,1,3,2,2,6,3,4,2,3,3,4,4,4,6,3,30,2,35,1,37,1,43,1,44,1,40,17,39,3,38,5,39,2,38,3,39,4,38,2,37,2,38,1,36,3,37,136,36,1,35,4,36,13,35,4,34,9,35,1,34,46,35,29,36,2,38,3,36,1,35,2,30,1,5,4,6,1,4,26,6,8,4,3,3,3,2,5,1,2,2,1,3,1,5,1,30,1,39,1,43,1,39,9,41,14,42,1,43,4,42,4,43,3,42,3,43,2,42,2,41,1,42,1,43,1,47,1,41,1,30,2,5,4,3,1,4,1,5,1,30,1,42,4,47,2,49,1,47,1,44,1,42,3,41,1,44,1,49,1,56,1,49,4,47,1,44,1,43,12,44,1,43,6,42,4,41,4,42,1,41,1,42,1,41,4,42,1,41,1,40,4,39,6,37,1,34,7,30,1,5,2,4,9,6,4,30,1,35,1,36,18,39,5,38,1,39,7,38,59,36,104,35,4,34,1,35,1,34,1,35,24,34,1,35,1,34,1,35,6,34,1,35,15,34,6,35,1,34,31,35,10,36,1,35,4,36,1,35,1,32,3,30,1,5,37,6,2,4,2,3,2,2,2,1,3,0,1,1,1,2,1,5,1,35,1,36,3,39,1,42,1,43,2,42,1,43,2,42,1,41,12,39,8,41,5,42,2,41,1,42,2,49,1,39,1,35,1,30,1,3,1,2,9,1,1,4,2,5,2,4,1,5,1,30,1,5,2,3,3,2,1,3,1,4,1,5,1,30,1,35,1,34,1,35,1,36,1,39,1,41,7,42,3,41,2,42,4,41,1,42,1,43,1,44,6,47,5,44,1,43,2,42,2,40,1,38,4,37,1,36,1,37,1,36,2,37,1,35,4,37,1,36,1,37,1,35,1,36,2,35,1,34,1,35,4,36,1,35,3,36,1,38,3,39,2,38,9,39,4,38,6,36,6,37,30,36,3,35,2,36,31,35,63,34,17,35,30,34,46,33,45,34,5,32,4,34,4,35,3,36,2,35,1,34,2,32,5,30,2,5,22,6,2,4,2,6,8,4,3,3,1,2,1,1,1,2,1,30,3,36,1,35,1,33,1,32,2,30,1,32,1,33,1,35,2,39,2,42,2,39,2,38,20,39,1,35,1,30,1,5,1,3,32,2,1,3,1,4,1,30,1,36,1,38,5,39,1,38,1,39,1,36,6,39,1,36,1,35,1,32,3,30,11,5,4,30,1,34,1,35,3,36,10,35,5,36,1,38,42,36,16,35,1,34,11,35,68,34,1,33,47,34,2,33,3,34,1,33,1,34,1,33,1,34,25,33,21,32,5,33,1,32,10,33,1,32,9,33,1,34,6,33,29,34,2,33,2,32,7,30,2,32,10,34,3,35,2,34,3,35,11,34,1,35,3,34,1,32,26,30,1,5,1,4,1,3,1,2,3,1,2,0,2,1,1,2,2,5,2,30,1,35,22,36,1,32,1,5,2,6,13,4,2,6,6,4,4,6,4,5,2,30,1,32,1,34,2,35,3,36,6,35,1,36,1,35,1,32,2,30,1,5,1,4,1,3,1,2,3,1,14,0,2,1,1,2,1,3,1,4,1,5,1,30,1,32,1,35,5,36,9,38,11,36,2,35,2,36,19,35,1,34,1,35,2,34,4,35,37,34,4,33,2,34,3,33,5,34,3,33,1,34,109,33,14,32,2,31,6,32,12,31,24,32,7,33,2,32,27,33,1,34,1,33,13,34,1,33,4,34,7,33,38,34,4,35,3,34,1,32,1,5,1,3,15,2,1,1,1,2,1,14,2,34,13,35,1,36,6,35,1,36,1,38,2,36,1,34,1,32,9,30,1,5,6,6,1,5,1,30,1,32,1,34,1,35,1,36,6,39,3,38,9,36,1,35,1,33,1,30,1,5,1,3,2,2,7,1,20,0,1,1,1,2,1,3,1,14,15,30,1,34,2,35,40,34,1,33,1,34,1,33,1,34,52,33,4,32,1,31,86,32,3,31,1,32,2,31,2,32,1,31,1,32,1,31,1,32,63,31,1,32,3,31,10,32,4,33,3,32,5,33,4,32,75,33,1,32,2,5,11,6,3,5,3,30,1,32,1,33,28,34,2,36,1,35,5,34,1,33,1,32,7,30,2,14,7,5,4,14,2,30,1,14,6,5,1,4,1,2,4,1,4,2,9,1,4,0,15,1,13,2,1,3,1,5,1,32,2,33,6,34,4,33,4,34,49,33,15,32,1,31,5,32,2,31,5,32,1,31,1,32,114,31,46,29,41,31,1,32,1,31,23,33,4,31,1,33,5,31,1,33,5,32,37,33,1,32,43,33,1,32,1,30,3,5,1,4,5,3,6,2,13,1,18,2,4,3,13,2,18,3,3,4,1,6,2,5,3,30,1,32,31,33,5,32,3,33,7,31,1,33,2,31,1,32,134,31,34,29,1,28,7,29,1,28,8,29,3,28,3,29,3,28,28,29,2,31,4,29,96,31,44,33,1,31,1,30,1,5,2,4,6,3,23,4,9,6,11,4,1,3,7,4,13,6,5,4,2,6,1,4,1,6,2,30,1,29,2,31,4,33,73,31,3,29,1,31,14,29,1,31,93,29,111,28,1,29,125,31,5,30,3,5,6,6,1,4,56,6,4,5,5,30,1,29,57,31,6,29,1,28,3,29,127,28,1,27,20,28,65,27,1,28,2,27,95,28,3,31,4,28,5,29,3,31,1,29,4,31,1,29,40,31,2,29,1,30,1,5,1,4,4,3,6,4,21,6,6,4,8,3,2,4,1,5,1,14,3,30,6,29,14,31,7,28,1,31,1,29,17,28,1,29,81,28,113,27,1,25,27,27,1,25,50,27,21,28,22,27,95,28,5,25,4,14,3,5,22,6,15,5,1,14,1,25,69,28,2,27,1,28,141,27,107,26,35,27,1,26,2,27,2,26,36,27,2,28,1,27,1,28,14,27,3,25,7,14,4,25,8,27,15,28,1,27,1,28,2,27,17,28,1,27,19,25,2,27,18,28,7,27,3,28,46,27,4,25,10,14,1,25,27,27,1,26,1,27,3,26,2,27,13,26,3,27,92,26,107,24,1,26,2,24,1,26,2,24,2,26,1,24,17,26,1,25,35,26,1,27,5,26,1,27,3,26,1,27,2,26,2,25,3,14,14,5,3,4,6,3,4,4,12,5,2,14,1,25,107,27,4,26,1,27,14,26,2,25,6,14,6,25,33,26,12,24,1,26,8,24,1,26,88,24,111,23,5,24,1,26,3,24,1,23,5,14,1,21,1,24,8,26,9,24,1,26,1,24,2,26,5,24,27,26,1,24,2,25,20,14,14,25,7,14,4,25,9,26,22,25,8,26,1,27,29,26,1,24,1,25,2,21,1,14,2,25,70,26,3,24,1,26,22,24,1,23,6,24,10,23,2,24,8,23,1,24,197,23,1,21,2,14,4,5,6,3,3,5,6,14,2,21,4,23,2,24,4,23,2,24,7,23,15,24,3,23,9,24,27,26,1,24,4,23,20,26,2,24,4,25,18,14,2,25,3,24,2,26,2,24,2,26,2,24,6,26,1,24,14,26,1,24,1,21,10,14,1,21,2,24,9,26,7,24,1,23,3,14,7,5,3,14,1,25,16,24,4,23,3,24,5,23,3,24,141,23,9,21,2,22,13,21,1,22,39,21,1,22,42,21,1,22,5,21,1,23,1,21,5,14,2,5,1,14,12,5,3,14,2,21,21,23,5,24,7,23,3,24,4,23,2,24,11,23,2,21,12,14,2,5,4,3,3,2,3,3,1,5,1,14,8,21,7,23,31,24,2,26,10,24,1,26,2,24,16,23,7,24,5,23,1,21,4,14,9,5,1,14,10,5,2,14,1,21,55,23,4,21,1,22,2,21,1,23,1,22,3,23,7,21,2,22,28,21,1,22,69,21,3,22,1,20,134,22,6,21,4,22,2,21,8,14,17,5,7,14,1,16,1,21,2,14,8,5,30,3,2,4,5,5,1,14,1,21,25,23,3,21,9,14,9,5,1,14,2,21,23,23,1,22,3,23,1,21,1,14,11,5,8,14,6,21,11,23,165,22,133,20,15,22,1,21,2,14,25,5,5,4,7,5,11,4,2,5,1,4,4,5,8,14,14,5,4,14,1,21,22,22,1,23,3,21,21,14,2,21,102,22,128,20,15,19,2,18,11,19,2,18,75,19,2,18,16,19,24,20,1,22,2,20,13,22,17,21,15,14,3,5,7,14,1,16,127,22,2,20,18,22,39,20,4,19,5,20,2,19,3,20,6,19,2,18,41,19,1,18,22,19,1,18,6,19,1,18,7,19,2,18,15,19,7,18,8,19,4,18,4,19,9,18,3,19,5,18,4,19,5,18,4,19,5,18,3,19,6,18,3,19,26,18,4,19,9,18,17,19,9,18,5,19,2,18,3,19,3,18,2,19,4,20,5,19,4,20,2,18,4,20,3,18,1,19,1,18,4,20,2,18,1,19,1,18,13,20,1,22,2,20,2,22,1,20,1,22,5,20,1,22,70,20,2,19,53,20,4,19,13,20,1,18,2,20,4,19,8,20,4,19,1,18,9,19,4,18,4,19,6,18,3,19,1,20,5,18,1,19,13,18,6,19,4,18,1,19,5,18,7,19,4,18,2,19,2,18,4,19,8,18,2,19,5,18,5,19,2,18,3,19,13,18,3,19,5,18,4,19,5,18,3,19,5,18,149,17,1,18,6,19,6,18,30,19,4,18,152,19,1,18,10,19,5,18,3,19,10,18,4,17,4,18,4,17,7,18,116,17,1,16,19,15,1,16,29,15,1,16,12,15,1,16,33,15,1,17,11,15,2,17,11,15,1,17,1,15,38,17,1,18,1,19,27,18,1,19,82,18,1,19,79,18,43,17,1,15,1,17,1,15,5,17,63,15,1,16,29,15,1,16,12,15,1,16,154,15,204,17,154,15,1,12,1,11,3,15,3,12,2,15,1,11,2,12,2,15,2,12,2,11,3,15,4,11,4,15,2,11,3,15,3,11,5,15,1,11,4,15,3,11,9,15,1,11,6,15,1,11,5,15,1,11,4,15,3,11,4,15,2,11,4,15,3,11,4,15,2,11,3,15,3,11,5,15,2,11,3,15,3,11,77,15,2,16,7,15,4,17,1,15,4,17,3,15,32,17,2,15,4,17,1,15,10,17,2,15,5,17,4,15,3,17,1,15,2,17,2,15,6,17,2,15,1,17,1,15,3,17,7,15,3,17,2,15,1,17,21,15,1,16,69,15,1,12,2,15,2,12,3,15,4,12,13,15,1,11,4,15,3,11,13,15,2,11,3,15,4,11,12,15,2,11,4,15,3,11,13,15,1,11,4,15,3,11,13,15,2,12,2,13,3,7,2,12,1,11,1,12,1,7,1,12,1,11,2,7,1,8,103,12,1,15,3,12,1,15,8,12,4,13,1,12,3,11,10,12,3,11,5,12,4,11,5,12,3,11,1,12,4,11,3,12,1,13,1,12,3,11,1,12,11,11,4,12,1,13,1,12,3,15,5,13,9,12,8,15,2,12,1,15,3,12,6,15,1,12,2,13,4,15,3,12,2,13,4,15,2,13,2,12,4,15,2,13,2,12,5,15,2,12,2,13,1,12,3,15,2,13,3,12,4,15,2,13,2,12,5,15,2,12,4,13,1,12,2,15,1,13,2,12,1,15,2,12,4,13,2,12,1,15,6,12,1,13,2,12,2,15,6,13,1,12,8,11,5,12,4,11,5,12,3,11,5,12,4,11,10,12,2,13,3,12,2,13,3,7,3,12,1,13,8,7,1,12,4,7,2,12,1,7,2,8,98,12,2,11,1,12,3,13,7,12,1,7,2,13,111,12,1,10,4,7,1,13,8,12,9,7,1,13,3,12,1,13,4,7,4,12,3,7,1,13,3,12,1,13,1,7,4,12,3,7,4,12,2,7,12,12,4,7,8,12,1,13,8,12,4,13,1,10,1,13,1,7,1,13,1,12,3,10,2,13,6,12,1,10,6,13,3,12,9,13,4,12,4,13,4,12,1,13,4,12,3,13,3,12,2,13,4,12,4,13,8,12,5,13,8,12,5,13,4,12,1,13,4,12,3,13,3,12,6,13,1,7,8,12,1,13,4,7,4,12,4,7,1,13,3,12,1,13,4,7,4,12,9,7,4,12,6,7,1,13,1,12,2,11,1,7,1,13,3,7,1,13,1,7,4,12,3,13,1,12,2,11,2,13,100,12,2,7,1,13,5,12,1,7,3,8,3,7,3,12,5,7,2,12,1,7,1,8,2,7,2,12,4,7,3,12,1,7,1,8,3,7,1,8,3,7,1,8,2,7,1,12,1,7,1,8,3,7,1,8,3,7,1,8,3,7,2,8,1,7,1,12,1,7,1,8,3,7,1,8,3,7,1,8,2,7,1,12,2,8,3,7,1,8,3,7,1,8,3,7,1,8,2,7,1,12,1,7,1,8,3,7,1,8,3,7,1,8,3,7,1,8,2,7,1,12,1,7,1,8,1,13,255,12,32,12,1,11,1,12,4,7,2,12,1,7,1,8,2,7,2,12,90,7,1,12,2,7,3,8,5,7,1,8,2,9,4,8,4,7,3,8,3,7,4,8,2,7,4,8,3,7,3,8,2,7,3,8,1,7,3,8,1,7,3,8,1,7,3,8,2,7,3,8,1,7,3,8,1,7,3,8,1,7,4,8,1,7,3,8,1,7,3,8,1,7,3,8,2,7,3,8,1,7,3,8,1,7,3,8,1,7,3,8,2,7,3,8,1,7,3,8,1,7,4,8,255,7,33,7,4,8,3,7,3,8,3,7,89,8,1,7,255,8,255,8,255,8,255,8,255,8,255,8,6,8};
static const u16 SKY_DAY_PAL[256] = {0xFFFD,0xFFDA,0xFFB7,0xFF93,0xFF71,0xF770,0xFF50,0xDB8D,0xDB8D,0xD78D,0xDB6D,0xDB6D,0xDB6D,0xDB6D,0xE36D,0xDB6D,0xDB6D,0xDB6D,0xDB6D,0xDB6D,0xDB6C,0xDF6C,0xDB6C,0xDF4B,0xDF4B,0xE34B,0xDF4B,0xE32A,0xE329,0xE729,0xEB09,0xE308,0xE708,0xE707,0xE6E6,0xE6E6,0xE6E5,0xEAC4,0xE6C4,0xE6C4,0xEAC4,0xEAC4,0xEAC4,0xEAC3,0xEAA3,0xEAA3,0xEAA3,0xE6A3,0xEAA3,0xE6A3,0xE6A3,0xE6A3,0xE6A3,0xE6A2,0xE682,0xE682,0xE6A2,0xE682,0xE682,0xE682,0xE682,0xE682,0xE682,0xE682,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000};
static const u8 SKY_NIGHT_RLE[15782] = {1,61,91,62,4,60,3,59,1,62,1,60,2,56,1,54,3,51,1,54,1,56,1,58,1,60,1,61,12,62,29,60,1,62,3,60,2,62,1,56,1,7,1,5,24,3,1,5,1,6,1,40,1,58,8,60,1,63,1,62,70,60,1,62,5,63,1,62,1,60,1,58,1,56,1,54,2,51,1,40,1,7,1,6,2,5,2,4,9,3,2,4,4,3,7,4,1,5,1,6,1,15,28,60,1,62,1,60,5,56,2,54,1,56,1,58,2,60,1,62,1,61,34,60,120,62,1,60,91,62,2,61,2,60,2,58,6,60,1,56,1,55,1,54,3,51,1,54,2,55,1,56,1,58,1,60,21,62,1,61,4,60,2,62,2,63,2,62,1,60,1,59,3,58,1,59,3,60,1,59,1,40,1,6,1,3,1,2,3,3,1,2,19,3,3,2,1,4,1,6,1,46,4,60,1,59,1,60,1,63,1,13,1,40,1,63,67,60,2,62,1,51,1,40,1,29,1,7,2,6,7,5,1,4,5,3,19,4,1,5,1,6,1,7,1,40,1,54,1,60,1,62,27,60,2,62,2,60,1,61,4,62,24,60,2,61,1,60,1,61,5,60,1,62,4,61,1,60,122,62,6,61,6,60,2,61,2,60,4,61,2,60,1,61,1,60,3,61,2,60,4,61,4,60,3,61,2,60,4,61,4,60,3,61,2,60,4,61,6,60,5,61,1,60,9,61,4,60,3,61,17,60,1,63,1,60,1,59,1,56,1,55,3,51,1,46,1,47,2,51,1,55,1,58,1,60,2,61,6,60,11,61,1,60,2,62,1,56,1,42,1,29,1,7,3,6,7,5,3,6,1,4,1,2,4,3,26,2,1,5,1,29,1,56,1,58,3,59,1,60,1,51,1,56,66,60,1,59,1,60,1,46,1,5,1,4,2,3,4,2,2,3,6,4,13,5,6,4,3,5,1,6,1,13,1,58,2,62,1,60,2,59,12,60,3,59,3,60,1,59,7,60,4,59,2,60,3,59,13,60,23,61,2,60,2,63,1,60,1,61,1,60,1,61,6,60,7,61,1,60,4,61,2,60,5,61,2,60,5,61,4,60,4,61,4,60,5,61,4,60,4,61,4,60,5,61,4,60,4,61,5,60,4,61,4,60,4,61,5,60,4,61,4,60,4,61,5,60,5,61,1,60,1,61,1,60,1,61,1,60,7,61,4,60,5,61,1,63,1,62,2,61,5,60,7,61,5,60,8,61,4,60,26,61,4,60,7,61,1,60,1,59,2,60,5,61,1,60,1,59,1,60,1,56,1,36,3,60,1,61,1,60,1,59,1,58,1,56,1,55,1,53,2,51,1,54,1,56,1,58,18,59,1,56,1,36,1,6,1,5,1,4,1,2,12,1,3,2,6,3,25,2,1,1,1,5,1,40,1,56,1,61,1,60,2,58,1,59,4,58,1,56,63,58,1,60,1,55,1,36,1,15,1,13,5,7,2,6,1,5,18,4,2,5,1,6,1,7,1,29,1,36,1,46,1,54,1,59,2,62,1,59,14,58,2,59,1,58,1,56,1,58,2,59,2,58,1,56,2,58,1,59,1,60,1,58,7,56,2,58,2,56,3,59,1,58,2,59,2,58,1,59,11,60,16,59,1,56,1,62,1,36,1,7,1,62,1,56,2,59,4,60,2,59,2,60,7,61,1,60,1,61,4,60,6,61,5,60,4,61,4,60,4,61,5,60,4,61,4,60,4,61,5,60,4,61,4,60,5,61,4,60,4,61,4,60,5,61,4,60,4,61,4,60,5,61,5,60,1,59,19,60,1,63,1,6,1,40,1,63,4,60,2,63,7,60,1,62,27,60,3,61,5,60,1,61,6,60,4,59,5,60,2,59,2,58,8,60,1,61,1,62,1,56,1,29,6,60,5,59,1,58,3,56,3,58,4,59,9,58,1,56,1,55,1,7,1,3,2,2,2,3,4,4,19,3,25,2,1,6,1,29,1,51,1,59,1,61,1,59,1,58,2,56,1,57,1,56,1,63,1,58,40,56,2,58,10,56,3,58,4,56,1,58,4,59,9,62,1,59,1,36,1,13,1,12,7,13,6,7,1,13,1,29,1,36,1,40,1,51,1,60,4,62,2,59,2,58,1,59,1,58,2,56,2,58,6,56,2,55,2,56,1,58,2,56,2,58,1,56,4,58,1,59,1,61,5,62,2,61,7,59,2,61,3,62,1,60,2,59,3,58,6,59,11,58,2,59,6,58,1,59,1,51,1,36,1,60,1,59,10,60,1,61,1,60,2,61,107,60,1,61,1,60,2,59,15,61,1,60,1,51,1,58,1,60,3,61,1,62,1,46,1,51,1,62,4,61,1,60,1,63,1,6,1,40,1,63,1,60,24,61,2,59,2,61,1,60,1,61,2,59,5,61,2,59,2,61,2,59,5,61,2,59,1,62,1,63,10,61,1,62,1,63,5,61,5,58,5,59,4,58,12,59,1,56,1,55,1,7,22,4,8,3,3,2,2,3,18,2,1,1,1,3,1,4,1,6,1,12,1,42,1,51,1,56,2,59,1,62,1,6,1,51,1,60,50,56,4,58,1,56,2,58,1,56,2,58,2,59,3,58,8,56,1,60,1,62,2,60,1,61,1,60,1,59,4,60,2,61,1,60,4,62,1,60,1,58,1,55,2,51,2,46,2,47,6,51,1,47,6,46,1,47,2,51,3,54,4,56,2,59,1,61,2,62,1,59,1,56,1,47,1,40,1,29,2,7,3,6,6,5,4,6,1,7,1,15,1,36,1,46,1,54,1,59,2,62,1,60,1,61,3,59,3,58,7,59,1,61,1,59,2,61,7,59,1,62,1,63,2,59,11,58,2,59,3,61,1,59,5,61,1,59,2,61,2,59,92,61,2,59,1,61,4,59,1,61,2,59,2,61,2,59,2,61,2,59,3,61,1,59,1,62,2,61,3,59,1,62,1,36,1,40,1,62,1,59,1,61,1,59,3,61,1,56,1,59,2,61,2,59,2,61,2,59,3,61,1,59,3,61,1,59,3,61,2,59,2,61,2,59,1,61,3,59,3,61,2,59,2,61,2,59,1,61,2,59,4,58,4,59,2,58,1,62,1,40,1,13,1,62,1,58,6,59,1,58,1,59,1,61,3,59,3,61,10,59,3,58,1,59,1,61,4,59,6,61,1,59,1,58,1,55,1,54,1,15,1,6,1,5,41,4,6,3,5,2,2,1,1,2,4,5,3,6,1,29,1,47,1,58,1,60,1,59,2,55,1,56,2,58,5,59,1,58,5,55,7,56,1,55,1,54,1,55,9,56,1,58,2,56,1,57,2,56,1,55,1,56,4,55,4,54,3,55,1,54,1,53,8,51,1,47,5,46,1,42,3,46,1,47,2,51,2,53,2,51,2,54,3,53,1,51,2,46,1,40,3,36,1,39,2,40,1,42,5,46,1,47,5,51,1,54,1,55,1,56,1,55,1,58,1,56,1,58,2,56,1,58,1,59,1,60,1,61,1,51,1,40,1,13,2,6,1,5,1,4,1,3,1,2,16,1,1,2,1,3,1,4,1,5,2,6,1,7,1,36,1,51,7,59,1,61,5,62,1,61,4,59,1,58,8,59,2,58,12,59,3,61,2,59,7,61,2,59,93,61,1,57,1,58,1,62,1,59,1,58,1,57,3,58,1,57,2,58,1,59,1,58,1,59,1,58,1,59,2,58,1,59,3,58,1,59,1,58,1,59,2,58,1,62,1,61,1,58,3,59,2,58,3,59,1,58,1,59,1,58,1,59,1,58,1,56,1,58,1,59,2,58,2,59,2,58,1,59,1,58,1,59,1,58,1,59,1,58,1,59,1,58,1,59,1,58,1,59,2,58,1,59,3,58,1,59,1,58,1,59,1,58,1,59,5,58,1,55,3,56,4,57,2,56,1,59,1,40,1,36,1,59,1,56,6,57,3,58,1,59,1,58,1,59,11,58,1,57,5,56,1,57,4,56,8,57,2,56,1,58,1,56,1,46,1,29,1,7,1,6,2,5,49,4,1,3,1,2,5,1,2,2,1,4,1,6,1,13,1,46,1,56,1,58,1,54,1,47,1,40,2,36,1,29,1,36,1,40,1,46,1,57,1,59,1,58,2,54,1,55,13,54,3,55,3,56,2,58,1,55,2,54,2,55,2,54,2,55,1,54,1,53,4,54,2,53,5,51,2,47,3,51,2,47,3,46,2,42,7,40,1,42,5,40,2,42,1,40,2,42,3,46,1,47,2,51,4,54,7,55,2,54,1,55,1,56,1,54,1,55,2,54,1,58,1,59,1,55,1,40,1,7,1,6,1,5,1,3,1,2,4,1,20,2,5,1,1,3,1,4,1,6,1,7,1,36,1,51,2,58,1,55,1,53,1,51,1,47,3,51,1,53,1,59,1,61,1,58,2,57,1,58,5,56,1,57,4,56,7,58,6,59,3,58,101,59,2,58,1,55,1,6,1,51,1,58,1,57,4,58,18,59,2,58,14,59,1,63,30,59,1,58,1,56,1,55,1,56,1,55,1,57,9,59,1,58,1,61,1,62,1,58,7,59,1,57,1,56,1,55,1,56,1,57,4,59,25,55,5,54,1,55,1,57,2,59,1,58,1,51,1,42,1,36,1,13,1,7,2,6,4,5,41,4,1,3,6,2,3,1,1,2,1,5,1,6,2,5,1,4,1,3,4,2,1,3,1,4,1,5,1,7,1,40,1,54,1,58,1,54,16,53,7,54,1,53,1,54,1,53,19,54,2,55,3,54,1,53,1,51,2,46,9,40,1,42,4,46,1,47,1,51,2,53,4,54,2,55,1,54,1,55,3,54,2,53,3,51,2,54,2,53,2,54,2,55,1,58,1,56,1,42,1,7,1,5,1,4,4,1,30,2,4,1,1,3,1,5,2,6,2,5,5,4,2,5,1,6,1,39,1,53,1,54,17,55,2,59,3,58,2,59,1,58,1,56,1,58,23,59,2,58,77,59,2,58,1,51,1,58,28,59,2,58,8,59,1,61,1,51,1,7,1,58,17,59,15,55,3,54,3,56,8,55,1,54,13,55,1,57,3,59,7,58,2,59,2,58,1,55,1,54,1,55,1,59,2,58,4,55,1,58,4,55,9,54,1,55,1,57,1,58,3,59,1,57,1,54,1,47,1,46,1,40,2,36,1,15,1,7,1,6,1,5,34,4,4,3,10,2,3,1,7,2,1,1,1,2,1,3,1,5,1,13,1,51,1,53,41,51,2,53,3,54,2,53,3,51,1,47,5,46,2,47,2,51,1,52,2,53,3,54,2,53,3,54,5,51,1,53,3,54,1,51,1,53,1,55,1,59,1,61,1,59,2,57,1,56,1,57,1,59,1,61,1,59,1,51,1,15,1,6,1,4,3,1,39,2,13,1,1,4,1,15,1,51,1,55,1,59,7,55,1,57,1,58,3,59,3,58,4,59,1,58,3,59,1,58,23,59,1,58,2,62,1,58,41,59,1,58,34,59,2,55,1,59,4,57,3,55,1,57,2,55,1,57,2,55,4,57,3,55,1,57,1,55,1,57,3,55,2,57,1,55,2,59,8,55,1,57,1,53,1,13,1,7,1,54,1,56,6,55,5,57,2,55,1,57,5,55,1,54,24,55,1,54,14,55,7,57,8,55,2,54,6,55,5,54,1,55,5,54,7,53,2,51,1,52,1,53,3,54,1,55,1,46,1,7,1,6,1,5,1,4,5,3,52,4,5,3,1,2,1,6,14,51,28,47,3,51,1,53,6,54,7,53,2,51,1,53,21,51,1,55,1,47,1,36,1,7,2,6,3,5,4,6,1,5,1,2,2,1,19,2,10,1,13,2,3,3,1,2,8,3,1,4,1,6,1,36,7,54,12,55,1,57,1,56,2,55,1,57,3,55,22,57,1,55,1,60,2,7,1,60,1,55,39,57,1,55,1,61,1,57,1,55,31,57,1,55,26,57,1,59,1,61,2,57,1,55,1,61,1,47,1,40,1,59,8,57,1,59,1,62,1,59,21,57,1,61,1,59,48,57,2,54,1,55,2,57,2,55,12,54,5,53,3,51,10,53,2,54,1,36,1,5,1,4,10,3,49,4,1,5,2,6,1,7,1,15,1,40,1,54,1,51,13,47,30,46,5,47,4,51,13,47,7,46,6,47,2,51,1,54,1,46,1,6,1,5,1,2,11,1,5,2,19,1,7,2,7,3,2,4,1,3,13,4,1,5,1,6,1,7,1,36,2,55,1,54,1,55,8,54,1,55,1,57,3,54,35,57,1,59,2,46,1,59,40,57,1,59,1,40,1,51,1,59,32,57,1,55,25,57,1,51,1,36,3,57,1,53,1,5,1,29,1,59,1,54,1,57,1,55,1,59,2,57,6,55,3,57,2,55,2,57,2,55,2,57,2,55,3,57,2,55,1,57,1,59,1,36,1,46,1,59,1,54,2,55,5,57,4,55,5,57,20,55,11,57,2,54,2,55,2,54,2,53,2,54,4,53,10,54,1,53,1,51,2,53,2,54,2,53,5,52,3,54,1,46,1,39,1,29,1,12,1,7,3,6,3,5,5,4,9,3,31,4,2,3,2,2,1,5,1,36,1,59,1,57,1,54,1,51,66,46,1,47,1,52,1,53,2,54,2,55,3,53,1,51,2,47,2,46,1,40,1,29,1,5,7,1,14,2,7,1,5,2,5,3,24,4,3,3,1,4,1,6,1,29,1,42,1,54,1,57,1,55,4,54,1,57,1,54,2,53,1,54,1,55,5,57,2,54,29,57,1,59,6,57,2,59,2,57,2,55,36,57,1,55,1,61,1,6,1,36,1,61,1,55,31,57,4,55,1,54,20,55,1,57,1,46,1,13,1,57,2,55,1,51,1,36,1,61,1,53,1,54,1,55,1,54,1,40,1,53,1,55,2,54,1,53,2,54,1,55,3,54,1,55,2,54,1,55,2,54,1,53,1,55,1,54,1,55,1,53,2,54,1,55,2,54,1,61,1,6,1,15,1,59,1,55,1,57,2,54,3,55,3,54,1,55,1,54,4,55,2,54,2,55,3,54,1,55,3,54,1,55,10,54,3,55,5,53,1,52,3,53,1,52,1,51,2,52,1,51,2,47,2,46,3,47,2,51,3,52,1,51,2,52,8,51,2,47,3,51,2,47,2,46,1,47,1,51,2,53,1,54,1,55,2,54,2,51,1,47,1,40,2,39,1,36,1,29,1,15,1,13,1,12,5,7,1,6,1,5,3,4,6,3,24,4,2,5,1,6,1,40,1,47,1,43,1,42,1,43,17,46,32,42,8,46,1,43,1,42,1,43,1,46,1,47,1,52,2,53,1,46,1,40,1,29,1,12,1,7,2,6,7,5,3,4,1,3,1,1,25,2,4,3,26,4,5,3,1,4,2,5,1,6,1,7,1,36,1,47,1,55,1,53,6,51,12,52,6,53,13,55,1,54,8,55,1,54,1,55,1,53,1,47,4,55,1,54,5,55,1,54,1,53,1,54,36,55,1,54,1,62,1,57,33,55,2,53,23,54,1,53,1,55,1,59,1,53,1,54,1,53,1,55,1,59,1,54,3,55,1,53,1,7,1,51,1,55,1,54,2,55,3,54,2,55,2,54,2,55,2,54,2,55,3,54,1,55,3,54,1,53,2,52,1,61,1,55,1,57,1,6,1,29,1,57,5,52,4,53,4,52,4,53,21,54,1,55,1,54,3,55,1,54,3,55,1,54,5,53,2,52,1,46,1,43,1,46,6,42,4,46,3,47,3,51,2,47,6,51,5,47,7,46,2,47,3,51,2,52,5,53,3,54,1,47,1,40,1,36,1,15,3,7,3,6,1,5,20,3,1,5,1,12,1,36,1,43,1,52,1,54,1,46,1,42,1,46,19,43,32,42,5,43,3,42,1,47,2,52,1,46,1,36,1,7,1,6,2,5,1,3,1,2,2,1,3,0,10,1,19,2,4,3,26,4,5,3,2,4,2,5,1,6,1,7,1,12,1,36,1,43,1,52,1,55,1,57,1,54,1,51,1,47,5,51,3,52,3,51,1,52,3,53,2,52,1,53,1,54,2,53,3,54,1,55,18,54,1,53,3,54,1,53,1,57,1,40,1,7,1,57,1,53,47,54,1,55,1,53,1,54,1,55,32,54,27,55,1,54,4,55,2,54,4,55,1,61,25,55,3,53,1,51,1,52,1,54,1,47,1,51,25,53,1,52,1,59,1,6,1,13,1,59,4,53,1,54,4,55,15,53,2,54,2,51,3,47,2,46,2,42,7,40,1,43,1,46,2,47,4,51,4,47,16,46,10,43,1,46,2,47,1,51,4,52,1,53,1,52,1,40,1,13,2,7,8,6,1,5,6,6,1,7,1,13,1,40,1,52,1,47,1,46,1,42,1,40,3,42,19,40,6,42,22,40,4,42,1,40,1,42,3,40,1,46,1,52,1,51,1,36,1,7,1,6,1,4,1,2,1,1,2,0,17,1,15,2,5,3,20,4,8,3,2,4,2,5,2,6,1,7,1,29,1,39,1,43,1,49,1,54,1,55,1,54,1,53,1,51,14,47,3,51,1,52,3,53,2,52,8,53,25,55,1,59,85,55,31,54,1,53,1,54,1,59,4,54,2,53,7,54,23,53,1,54,18,53,1,52,16,47,1,51,4,54,13,52,10,51,3,52,1,51,2,47,5,46,2,42,1,43,5,46,1,47,4,46,6,47,10,46,7,43,11,42,1,46,1,49,2,51,6,52,6,51,1,49,1,51,2,52,1,47,1,46,12,42,50,40,1,46,1,47,1,36,1,6,1,5,1,2,1,1,1,0,12,1,6,2,22,3,3,4,4,3,5,4,4,3,2,2,3,3,2,4,2,5,3,6,1,7,1,13,1,29,1,40,1,43,1,47,2,52,2,53,1,52,1,49,2,47,4,46,4,47,1,46,4,47,1,49,1,47,3,49,7,51,1,47,5,51,4,52,24,54,2,53,85,54,32,53,1,52,1,29,16,53,9,52,2,51,46,52,4,53,8,49,4,51,1,49,16,47,1,49,2,47,2,46,2,47,4,46,1,44,6,46,17,47,4,46,2,43,1,42,1,43,12,42,1,40,1,42,78,40,1,46,1,36,1,6,1,2,1,0,4,1,1,2,1,1,5,2,9,3,21,4,2,3,10,4,2,3,1,2,1,4,2,5,3,6,2,7,1,13,1,33,1,39,1,43,1,47,3,49,1,51,1,49,1,47,2,46,1,43,1,42,3,43,3,46,6,43,6,46,1,47,7,46,12,47,4,49,77,53,1,52,33,53,31,52,1,54,1,46,1,6,1,51,1,53,9,52,2,47,11,49,1,47,1,49,1,59,1,49,2,47,2,49,3,47,20,49,1,52,1,54,20,49,4,51,3,47,5,46,1,49,1,51,1,52,1,49,6,47,2,46,1,43,2,42,7,40,3,42,1,43,7,46,1,43,8,46,2,43,2,46,5,43,11,46,2,43,2,42,5,43,2,42,6,43,4,42,29,40,39,39,1,46,1,7,1,2,1,0,2,1,3,2,4,3,7,4,10,3,7,2,18,3,3,2,1,3,1,4,1,5,1,6,1,29,1,42,1,46,1,47,2,51,1,49,2,47,1,46,2,43,1,42,4,40,5,42,3,43,3,42,1,43,1,47,1,49,1,51,1,52,1,49,2,47,1,46,3,43,1,46,1,49,1,51,4,49,5,46,9,47,1,51,1,49,2,51,76,52,1,54,1,59,5,52,2,53,26,52,1,49,31,52,1,53,1,61,9,52,1,51,1,49,1,48,4,49,2,47,1,46,1,47,3,49,1,47,1,49,1,40,1,7,1,49,2,47,5,49,19,47,1,49,1,40,1,36,1,49,14,47,1,48,4,49,1,46,1,47,1,49,1,52,1,51,1,49,7,47,6,46,3,43,3,42,2,40,1,39,4,36,4,29,2,36,1,39,1,40,3,42,1,40,4,42,1,43,5,42,25,40,9,42,1,40,4,42,2,43,1,42,11,40,3,39,9,40,13,39,31,36,1,40,1,13,1,6,1,5,1,4,2,3,15,2,3,3,4,4,3,5,4,6,2,5,4,4,1,5,1,4,4,3,4,4,4,5,1,6,1,7,1,12,1,33,1,42,1,47,1,46,3,40,1,39,2,40,1,41,11,40,3,42,3,40,1,43,1,47,1,49,1,43,1,29,1,7,2,6,10,5,2,6,1,7,1,29,1,40,2,49,3,47,1,46,1,45,7,46,5,47,1,49,72,52,1,53,1,42,1,15,1,54,4,52,1,46,1,51,26,52,5,49,27,52,1,49,1,47,9,52,5,49,2,52,1,49,1,52,2,49,2,52,2,49,1,52,1,40,1,6,1,52,3,49,3,52,20,49,1,53,1,40,1,7,1,54,30,49,1,48,1,45,8,46,1,43,5,46,1,43,1,42,1,40,3,39,1,37,13,36,2,39,5,40,6,42,17,40,3,39,1,41,7,40,2,41,8,40,4,41,5,40,57,39,1,42,1,46,1,42,1,39,1,29,1,13,3,7,10,6,3,7,1,13,1,15,1,29,2,36,1,37,1,40,1,42,1,43,2,46,1,44,1,46,1,43,1,40,3,36,2,39,1,33,1,29,1,26,2,15,2,29,1,36,1,37,1,40,1,42,1,43,2,46,1,44,1,43,1,42,1,40,1,39,15,40,4,42,4,40,1,43,1,47,1,36,1,7,1,6,1,4,1,2,1,1,14,0,2,1,1,4,1,5,1,7,1,36,1,40,1,46,1,47,1,49,5,52,1,49,2,46,1,45,1,47,3,49,71,52,1,49,1,55,1,36,1,6,1,55,1,49,1,52,1,49,1,54,1,7,1,40,1,53,1,49,24,52,1,47,49,49,1,52,1,5,1,40,1,53,5,49,1,52,1,59,28,49,1,52,1,55,20,49,3,46,5,47,4,46,1,44,8,43,1,42,3,43,1,44,1,45,2,46,5,44,1,42,4,43,1,42,2,43,1,42,1,40,1,41,1,40,1,39,1,37,7,36,2,39,1,41,2,40,3,42,2,40,3,41,17,39,2,37,3,39,1,37,2,36,3,37,72,36,1,39,4,40,11,42,1,40,1,42,2,40,5,39,7,36,6,39,8,40,1,41,1,40,4,39,1,37,5,39,2,40,2,39,9,40,2,39,4,40,1,42,1,43,1,47,1,33,1,6,1,3,1,1,3,0,16,1,3,0,1,1,1,3,1,4,4,5,2,6,1,7,1,8,1,33,1,42,1,47,1,48,8,49,1,47,67,49,1,48,1,53,1,59,1,48,4,49,1,52,30,49,1,47,47,49,1,46,8,49,1,47,29,49,1,47,20,49,1,46,2,44,1,49,3,47,1,48,8,44,5,43,8,42,2,43,2,44,1,43,6,42,2,43,3,42,3,40,1,41,11,39,2,41,3,42,2,40,1,41,4,40,3,41,8,39,4,37,3,39,4,37,83,36,3,33,1,36,2,33,17,36,1,37,3,36,2,37,7,36,17,39,4,41,2,39,1,40,2,43,2,45,1,42,1,40,1,41,1,40,1,39,1,13,1,6,1,3,2,0,24,1,9,0,1,1,1,2,1,4,1,5,1,12,1,40,1,43,3,48,1,46,2,48,1,46,1,47,67,49,1,47,1,46,5,49,1,47,78,49,1,50,50,49,1,48,2,47,2,44,4,45,1,43,3,44,1,45,1,44,3,43,1,44,2,45,1,44,2,42,1,43,1,44,2,47,6,49,1,48,1,44,2,42,3,41,2,40,4,42,2,43,1,44,1,43,5,42,1,45,3,42,5,40,2,42,5,40,3,42,1,40,1,42,3,40,2,41,2,40,4,41,4,39,11,37,16,36,8,33,58,36,4,33,29,36,13,37,9,39,2,37,1,39,1,42,1,43,1,39,1,13,2,6,2,5,2,4,2,3,1,1,2,0,6,1,4,0,14,1,11,2,4,1,1,2,1,7,1,41,1,42,1,44,1,43,5,45,37,49,1,52,1,50,63,49,7,48,3,45,1,48,2,45,1,48,2,45,4,48,3,45,1,48,2,45,2,48,2,45,2,48,2,45,2,48,3,45,2,48,2,45,2,48,2,45,1,49,1,48,2,45,3,48,2,45,2,48,2,45,2,48,2,45,2,48,4,45,25,48,3,45,5,43,3,42,1,43,1,44,3,45,4,44,8,45,1,44,1,48,1,49,1,43,1,39,1,29,1,12,1,7,4,6,2,7,1,8,1,29,1,41,1,48,1,47,1,45,1,43,4,41,2,40,3,41,1,40,1,41,1,40,1,42,1,40,1,6,1,40,1,43,1,42,2,40,3,42,1,40,2,41,3,40,4,41,2,40,3,41,6,39,2,37,1,36,5,37,13,36,3,33,10,36,72,33,8,36,1,33,17,36,15,37,1,36,1,37,2,36,1,37,1,39,1,41,1,40,1,42,1,39,1,7,1,5,1,3,1,1,9,0,12,1,12,2,11,3,3,2,1,1,2,2,1,4,1,7,1,41,1,42,1,45,2,44,6,45,1,44,34,45,1,36,1,43,1,48,54,45,1,43,7,45,1,43,2,45,1,42,1,43,2,45,3,43,1,45,1,43,2,45,2,43,4,45,3,43,1,45,1,43,3,45,1,43,3,45,1,43,3,45,2,43,3,45,1,43,3,45,1,50,1,36,1,6,1,50,1,43,4,45,1,43,3,45,1,43,3,45,1,43,3,45,4,43,25,45,8,43,3,45,2,43,2,44,1,43,11,42,1,43,1,41,1,13,1,6,1,5,1,3,2,1,7,0,1,1,1,2,1,4,1,5,1,6,1,15,1,39,2,41,3,39,1,41,1,42,1,44,1,42,1,41,4,39,1,36,1,39,2,41,2,39,2,41,11,39,2,37,4,36,9,33,4,36,16,33,98,29,23,33,1,29,1,33,1,37,1,41,2,42,1,41,1,36,1,13,1,7,1,6,1,4,6,0,10,1,8,2,6,3,1,2,1,3,4,2,6,3,3,2,2,1,2,2,1,4,1,5,2,6,1,7,1,37,2,42,5,43,1,44,1,43,3,44,3,43,2,42,4,44,3,43,1,44,1,43,2,44,2,43,16,44,1,48,1,5,1,36,1,48,1,43,51,44,1,45,1,43,1,52,1,48,1,43,1,45,3,44,1,43,1,42,2,43,1,42,42,45,1,44,1,42,8,45,2,50,54,45,1,49,1,50,5,48,1,45,1,43,1,37,1,6,1,5,1,1,17,0,1,1,2,4,4,3,1,4,1,5,1,6,1,7,1,33,2,42,2,43,1,45,2,43,1,44,2,42,2,41,1,37,1,33,9,36,17,33,3,36,2,37,1,36,1,37,1,36,4,37,4,36,8,33,93,29,7,33,2,29,11,33,1,29,1,37,2,41,1,29,1,7,1,6,1,5,1,4,1,2,1,1,4,0,7,1,9,2,1,3,3,2,1,3,4,2,12,3,2,2,1,1,1,3,1,4,3,5,1,6,1,7,1,12,1,33,1,41,1,45,1,49,1,48,2,45,2,43,1,44,1,43,1,44,7,45,4,43,30,45,1,54,1,48,54,45,1,50,1,6,1,36,1,50,2,45,2,43,1,45,1,41,1,42,1,44,1,43,2,42,1,44,2,42,38,44,1,45,7,44,1,45,2,36,1,45,5,44,1,43,43,44,2,42,1,43,1,36,1,7,2,6,4,5,1,6,1,5,1,4,31,0,1,3,8,5,2,6,1,7,1,15,1,37,2,41,1,37,2,33,1,29,1,30,1,33,1,29,1,30,2,33,21,29,2,33,3,36,1,37,1,36,3,37,2,36,1,37,5,36,2,33,11,29,2,26,1,29,13,26,13,29,26,26,9,29,2,30,33,29,1,33,1,41,1,33,1,6,1,5,1,2,1,1,3,0,3,1,13,2,1,3,1,2,1,3,2,2,14,3,4,2,3,1,1,2,1,3,1,5,1,6,1,8,1,33,1,39,1,41,1,43,2,45,1,42,3,41,4,42,3,43,43,44,1,42,55,44,1,45,1,36,1,42,1,45,1,44,1,42,2,50,2,42,3,43,1,42,1,50,1,5,1,7,1,50,1,42,44,43,1,42,1,52,1,6,1,7,1,52,1,42,4,43,1,50,1,45,33,43,2,42,6,43,1,42,1,39,1,29,1,6,1,4,1,1,52,0,1,1,1,4,1,6,1,7,1,36,1,41,2,39,1,37,1,33,1,30,2,29,5,30,19,29,2,30,1,33,1,30,3,33,3,36,1,37,2,36,1,33,2,36,10,33,2,30,2,33,18,29,1,30,2,33,6,29,17,26,8,29,2,30,5,33,2,30,2,33,2,30,33,29,1,39,1,7,1,2,3,0,9,1,3,2,1,3,2,4,10,2,13,1,2,2,1,3,1,4,2,5,2,6,1,7,1,29,1,41,1,44,1,42,9,41,1,42,2,41,1,42,1,41,8,42,1,43,1,42,1,43,5,42,1,44,1,43,1,42,1,43,5,42,1,43,4,42,1,41,2,42,2,43,1,42,1,43,5,42,1,43,2,42,1,43,1,42,1,41,2,42,2,43,1,42,1,43,5,42,2,43,1,42,1,43,1,42,1,41,2,42,2,43,1,42,1,43,5,42,2,43,1,42,2,43,3,42,4,43,5,42,2,43,1,42,1,43,4,42,2,43,1,45,1,44,1,42,1,41,1,50,2,7,1,50,1,42,4,43,1,42,2,41,1,42,2,43,2,42,3,43,1,42,7,43,2,42,3,43,1,42,26,41,1,50,1,45,6,41,1,7,1,36,1,42,40,41,1,39,1,37,1,6,11,1,48,0,1,4,2,6,1,7,1,8,1,29,2,39,1,37,2,30,3,33,8,30,1,29,2,30,16,29,1,30,4,33,2,36,1,37,1,36,2,33,1,29,4,30,12,29,1,30,1,29,2,30,10,33,1,36,2,30,3,29,1,30,6,29,4,30,3,29,1,30,3,29,2,30,2,33,6,30,4,33,1,30,6,29,6,26,15,29,2,26,1,15,1,26,7,29,1,38,1,44,1,7,7,5,4,6,3,7,1,13,1,15,1,33,1,7,1,3,4,1,3,2,1,3,2,4,4,5,9,6,1,7,1,12,1,15,1,30,1,37,1,41,1,42,1,45,1,43,2,41,1,39,8,41,6,42,26,41,1,42,81,41,1,42,2,29,1,42,37,41,2,39,5,41,3,39,9,41,1,39,6,41,1,42,1,6,1,29,1,42,37,41,3,39,1,41,1,39,1,13,1,6,1,5,1,4,2,3,1,2,7,1,6,2,17,1,28,0,1,2,1,4,1,6,1,7,1,37,1,33,3,29,1,30,16,33,3,30,2,33,5,30,1,29,1,30,3,33,4,36,1,37,1,36,1,38,3,33,3,30,2,29,3,26,6,15,1,29,1,26,2,29,3,30,5,33,1,29,2,30,1,33,1,30,1,33,1,36,4,33,7,30,13,29,4,26,4,29,5,26,22,15,1,29,1,37,2,39,1,37,1,36,2,33,1,36,1,33,1,37,1,33,1,8,1,6,1,5,1,4,3,3,1,4,1,5,5,6,5,5,1,6,1,7,3,6,4,7,1,12,1,15,1,29,1,37,1,39,3,41,1,42,11,41,1,39,3,37,2,38,4,39,1,38,9,39,112,41,2,42,35,41,3,39,1,38,5,39,1,38,4,37,12,39,4,41,1,45,1,41,1,39,2,41,1,39,10,41,1,39,29,41,1,42,1,41,1,36,1,26,1,13,2,7,1,6,2,5,1,4,1,3,1,2,6,1,20,2,6,1,22,0,1,1,1,5,1,29,1,37,1,30,2,29,2,26,1,29,5,30,6,33,1,35,1,33,1,38,3,33,4,30,3,33,2,36,1,33,8,30,13,29,2,26,2,15,1,27,5,26,13,29,1,30,1,33,5,30,8,29,6,26,18,15,8,13,6,15,3,26,1,29,1,33,1,39,1,26,1,7,1,6,1,5,1,4,5,3,1,4,1,3,17,0,1,2,1,4,1,5,1,12,1,42,1,41,3,39,2,38,2,37,1,35,1,33,6,30,2,33,2,30,4,33,1,36,3,38,1,37,1,38,3,37,1,38,13,39,5,41,2,39,34,41,3,39,3,41,5,39,3,41,4,39,5,41,3,39,12,41,1,39,1,41,3,39,4,41,3,39,5,41,1,39,2,41,1,39,8,41,4,39,24,41,5,39,2,41,5,39,1,38,1,36,1,38,1,36,1,35,4,36,2,38,2,37,2,36,1,37,1,38,13,39,1,38,3,39,1,41,4,39,2,41,2,39,7,41,1,39,5,41,1,39,2,41,1,39,11,41,7,39,7,41,1,39,1,35,1,26,1,8,1,7,2,6,2,5,1,3,4,1,15,2,2,1,2,2,14,1,13,0,1,5,1,8,1,12,1,13,1,29,2,38,1,30,1,26,1,15,1,26,2,15,3,26,5,15,1,26,3,15,1,26,1,15,15,26,1,15,5,26,1,15,1,26,1,27,4,26,1,15,1,26,1,38,2,39,1,38,3,33,2,38,1,33,1,26,5,15,1,26,1,15,4,26,1,15,44,13,4,15,2,26,2,29,4,30,1,7,1,5,1,1,12,0,9,1,1,2,2,5,2,6,1,7,1,12,1,29,1,39,1,41,1,33,2,29,1,27,7,29,7,30,5,33,1,36,4,33,1,36,1,38,3,37,1,38,1,37,2,39,2,38,19,39,8,41,2,39,17,41,84,39,1,41,2,39,4,41,4,39,3,41,1,39,5,41,3,39,1,38,3,37,1,35,4,30,7,33,1,35,1,36,3,33,1,35,2,37,2,39,1,37,1,38,1,37,1,38,1,37,3,38,1,37,1,38,6,39,2,37,4,39,3,41,1,39,3,41,2,39,7,41,1,39,8,41,15,39,2,38,2,37,1,38,1,39,4,41,1,37,1,15,1,7,1,6,1,5,1,4,1,2,8,1,16,2,1,1,4,2,12,1,6,0,2,1,1,2,1,4,1,6,1,7,1,27,1,36,1,26,40,13,2,12,1,13,1,15,1,30,1,26,1,6,2,5,4,3,1,5,1,6,1,7,1,29,1,33,3,30,3,33,1,27,1,15,2,13,1,15,1,26,2,30,1,26,3,13,28,12,1,8,8,12,3,13,2,15,3,26,2,29,1,27,1,33,1,8,3,6,1,7,3,6,1,4,1,2,1,1,1,3,1,4,2,5,4,4,2,5,2,6,1,7,1,12,1,36,1,37,2,38,1,33,1,30,1,26,2,15,5,26,4,27,9,29,4,30,9,33,4,38,1,36,6,38,1,35,1,38,5,39,1,37,1,38,1,37,1,39,3,41,2,39,8,41,2,39,5,41,5,39,4,41,11,39,1,38,4,39,1,38,3,39,1,38,3,39,1,38,12,39,1,38,8,39,1,38,1,39,2,38,4,39,2,38,1,39,2,38,12,39,1,38,7,39,2,38,24,39,2,38,4,39,1,38,2,35,1,33,2,29,2,30,13,29,1,32,2,33,1,35,2,38,1,35,1,38,1,35,1,38,3,35,1,33,1,35,3,38,3,33,1,35,4,38,24,39,1,38,2,39,2,38,8,39,1,38,1,39,2,38,4,37,3,38,1,37,2,38,3,39,1,38,1,30,1,8,1,7,1,6,2,5,2,4,2,2,26,1,5,2,6,1,8,0,1,2,1,6,1,15,1,26,4,13,4,15,2,13,28,12,1,13,2,30,1,15,1,12,1,6,1,2,10,0,1,4,1,5,3,4,1,5,1,6,1,5,1,3,1,2,2,1,1,2,1,3,1,4,1,5,1,6,3,7,1,12,2,13,1,12,5,8,2,12,7,8,2,12,1,13,1,15,1,26,1,27,9,30,1,33,3,30,1,27,3,26,3,15,4,26,1,27,1,33,3,38,4,33,1,30,1,12,1,7,1,12,1,27,2,30,1,29,2,27,1,30,1,35,1,38,1,35,1,38,1,35,1,30,1,15,4,13,5,15,8,26,10,27,3,29,9,30,6,33,1,35,2,33,1,35,1,38,2,35,2,38,1,37,1,38,1,39,3,38,1,39,2,38,7,39,1,38,19,39,2,38,1,37,1,38,1,37,3,38,17,37,5,38,34,37,18,38,1,39,1,38,1,39,8,38,11,39,1,38,1,39,5,38,1,35,2,33,5,30,1,27,4,26,8,27,2,30,1,32,3,33,3,32,1,33,2,32,2,33,2,35,3,33,3,30,3,33,1,35,12,39,1,38,4,39,16,38,4,39,3,38,2,35,1,30,1,27,1,15,3,12,1,15,1,27,2,30,1,33,2,30,1,35,4,39,1,38,1,35,1,27,1,12,3,7,2,6,4,5,9,4,2,5,1,4,1,3,2,2,18,1,6,0,1,6,1,39,1,30,1,26,1,15,1,8,5,7,1,13,2,30,1,29,1,26,1,15,18,12,4,8,1,13,1,7,1,5,1,4,1,1,30,0,2,1,1,2,1,3,1,6,1,13,10,12,1,13,1,15,1,26,2,27,1,15,1,12,1,7,4,6,9,5,3,6,2,7,1,12,1,26,1,30,2,33,1,29,1,26,4,15,2,13,2,15,4,13,2,15,15,13,9,15,3,26,3,15,5,26,1,15,1,26,2,27,1,26,5,27,4,30,2,29,7,30,7,33,1,35,3,33,1,35,4,38,3,35,3,38,4,39,3,38,1,39,5,38,8,39,6,38,1,39,78,38,2,39,11,38,2,39,2,38,4,39,2,38,2,39,4,38,2,33,3,32,5,30,12,27,4,30,5,32,3,30,4,33,2,30,2,32,2,30,4,35,17,38,1,35,2,33,1,32,1,33,1,32,2,33,2,35,3,33,2,35,1,33,2,30,2,33,2,38,1,35,1,33,1,27,1,15,1,12,6,7,1,12,1,13,1,27,4,30,5,27,2,30,1,32,1,35,3,38,1,35,1,33,1,32,1,30,2,27,3,26,1,15,3,26,2,27,1,26,1,13,4,7,8,6,3,5,6,6,2,5,4,6,1,5,1,4,1,2,1,1,6,0,1,1,1,3,1,5,2,6,1,7,1,15,1,13,1,12,1,8,3,12,7,8,2,12,6,8,1,13,1,7,1,5,1,3,1,4,1,2,8,1,1,0,11,1,2,2,1,3,1,4,4,5,2,6,3,7,5,8,4,12,1,15,2,27,1,12,2,6,1,5,1,4,1,2,1,1,19,0,1,1,1,3,1,4,1,5,1,6,1,8,1,32,1,33,1,26,6,15,6,26,1,15,1,13,8,12,10,13,1,15,3,13,8,15,7,26,1,15,2,26,2,27,1,26,5,27,2,30,2,27,4,29,12,30,1,33,2,35,1,33,1,35,1,33,3,35,1,38,1,39,4,38,3,39,6,38,2,39,1,38,3,39,5,38,1,39,22,38,2,35,68,38,1,35,7,38,4,35,2,33,3,35,1,33,1,35,2,33,1,32,8,30,1,27,8,26,1,28,1,30,2,27,1,31,5,33,2,32,6,33,2,35,2,33,4,35,13,38,2,35,2,32,1,33,3,32,1,30,1,32,2,30,1,29,7,30,1,32,1,30,4,27,5,26,1,27,4,26,2,15,2,27,4,26,7,27,1,26,7,15,8,26,6,15,2,26,1,27,7,30,2,32,10,30,1,35,1,12,1,4,1,1,17,0,1,6,1,30,5,8,3,7,6,8,3,7,3,8,1,7,1,13,2,26,1,15,1,8,2,7,6,6,3,5,1,4,1,2,3,3,1,4,2,5,1,7,1,12,1,17,1,30,1,33,1,35,1,33,2,35,1,33,1,30,1,27,1,26,2,13,1,26,2,27,2,30,1,27,2,30,1,13,1,6,1,5,1,1,31,0,1,3,1,6,7,7,6,6,2,7,5,12,16,13,1,15,2,13,11,15,2,26,2,15,2,26,1,15,2,26,1,27,2,26,6,27,3,30,2,32,3,30,1,32,1,33,2,32,4,33,4,35,3,38,1,35,13,38,2,35,8,38,1,35,2,38,1,35,3,38,91,35,4,38,7,35,5,33,1,35,2,32,1,30,1,32,7,30,5,27,3,26,1,27,4,30,4,32,4,30,4,32,4,35,1,32,1,33,4,35,4,38,13,35,1,32,4,27,1,32,3,30,1,27,3,30,4,32,1,30,1,27,2,26,2,15,8,13,1,14,7,13,1,17,1,15,2,26,4,27,6,26,3,15,4,26,1,17,12,13,2,12,1,13,8,12,7,8,1,13,1,8,2,5,9,4,5,5,3,6,1,12,1,13,21,8,3,7,2,8,1,12,1,13,1,26,1,30,1,35,3,33,1,32,1,30,1,27,1,8,5,7,6,6,1,5,12,6,6,5,1,1,50,0,1,4,1,12,1,15,16,12,3,13,8,17,3,15,4,26,2,15,3,26,1,15,4,26,1,15,1,26,8,27,2,30,1,27,3,30,1,32,2,30,4,32,25,35,3,38,2,35,1,38,3,35,4,38,1,35,2,38,1,35,1,33,1,30,1,33,2,32,1,33,1,32,30,33,1,32,35,33,5,35,2,38,3,35,1,33,1,32,5,35,1,38,8,35,2,32,1,31,1,30,3,32,2,31,8,30,1,31,2,30,1,31,4,32,2,30,1,31,3,32,2,31,1,30,3,31,8,32,1,31,1,32,1,34,1,33,12,35,1,33,1,32,2,33,3,35,1,30,4,27,2,30,1,31,2,30,2,27,1,30,4,32,2,28,1,27,1,26,1,17,1,14,1,13,1,12,9,13,2,12,2,13,1,12,1,13,2,14,1,13,3,15,1,26,11,15,2,17,4,13,9,14,1,13,3,14,13,12,2,8,1,12,2,30,2,26,1,15,1,17,1,14,3,13,1,17,1,15,3,26,2,27,2,26,1,12,1,8,13,7,2,8,4,7,2,8,5,7,2,8,1,6,2,5,1,4,2,3,2,2,4,1,62,0,5,1,2,0,3,1,1,2,1,3,2,5,2,6,1,7,1,14,1,13,17,12,3,14,1,13,8,14,2,17,1,13,6,17,8,15,4,26,4,27,1,26,1,27,1,28,6,27,4,30,1,32,6,35,2,32,11,35,1,33,1,35,1,33,8,35,1,38,11,35,1,33,1,32,1,33,8,35,4,33,4,35,2,33,34,35,3,33,3,35,9,33,5,35,1,32,7,35,1,33,1,32,9,35,3,34,1,35,1,34,3,31,1,28,3,32,4,30,2,28,1,30,1,28,2,27,1,28,1,30,1,28,1,27,4,32,2,28,1,31,4,32,2,30,12,32,1,34,2,35,2,34,1,33,9,35,1,33,1,30,2,32,1,34,2,35,2,32,9,30,1,28,5,27,1,26,1,21,1,26,2,13,1,12,1,13,20,12,3,14,1,17,3,13,3,17,4,15,2,17,16,13,13,12,4,8,2,7,8,8,13,7,3,8,21,7,1,12,1,7,1,4,1,1,7,0,6,1,6,2,3,1,16,2,20,1,11,2,8,1,2,2,1,3,1,6,2,7,1,13,1,26,2,27,1,15,1,13,4,8,16,12,5,13,2,12,4,13,1,17,1,15,6,17,5,15,4,17,1,15,4,26,2,27,3,26,4,27,2,28,5,30,1,31,1,32,1,30,5,32,4,35,2,32,1,35,3,32,4,35,6,32,1,33,1,34,9,35,1,33,4,32,2,34,68,33,2,35,1,34,3,35,2,32,1,34,1,35,2,32,4,35,1,34,1,32,2,34,1,35,2,34,1,35,3,34,1,32,1,31,2,28,1,27,1,31,3,32,1,31,2,28,1,27,2,28,3,27,3,28,1,27,1,28,3,31,3,32,1,31,3,32,1,31,2,32,11,31,1,32,3,35,1,34,1,32,6,35,1,34,13,32,3,28,4,32,5,28,1,27,1,21,2,14,23,12,29,14,2,12,7,14,9,12,25,8,1,7,3,8,18,7,4,8,2,12,1,7,4,6,4,5,1,4,3,3,8,2,22,3,4,2,5,3,5,2,5,3,1,2,6,3,2,4,3,5,5,6,1,7,1,8,2,14,1,12,7,8,14,12,4,14,2,12,10,14,1,17,15,15,1,17,1,21,3,26,1,27,4,26,4,27,1,28,3,32,2,30,3,32,1,31,3,32,1,31,2,32,1,34,1,35,1,34,1,32,1,31,1,32,1,35,1,32,1,31,1,30,2,35,10,32,1,34,5,35,3,32,2,27,2,28,2,31,2,28,1,27,3,28,1,27,4,28,4,27,4,28,3,27,6,28,2,27,7,28,2,27,6,28,3,27,23,28,1,32,2,35,1,32,13,35,1,32,3,35,1,34,11,32,1,31,1,28,12,27,1,26,1,27,2,28,4,27,3,28,1,27,1,28,3,31,1,27,3,31,1,27,6,31,3,32,1,31,5,32,2,31,1,28,1,31,3,32,1,30,1,32,2,35,3,32,1,30,1,28,1,27,1,28,2,32,1,30,6,28,1,26,4,17,3,14,1,17,6,14,2,13,1,14,1,17,1,21,1,15,1,21,1,22,1,27,2,22,1,26,1,21,4,26,7,21,1,17,11,14,1,17,2,14,2,12,2,14,3,12,1,14,12,12,2,8,10,12,13,8,2,7,10,8,2,7,2,8,1,7,9,8,1,7,2,8,1,12,1,14,3,17,1,14,2,12,2,7,1,5,1,2,1,1,4,0,4,1,23,2,4,1,8,0,1,1,1,2,1,3,1,4,1,6,7,7,1,8,1,12,1,14,1,17,1,15,2,26,1,21,1,17,2,14,1,12,7,8,22,12,1,14,1,12,1,13,3,14,2,13,7,14,1,17,4,21,2,15,5,26,1,21,1,27,4,28,5,27,3,28,1,31,12,32,2,34,3,35,2,32,21,35,3,34,1,30,1,32,1,34,2,31,1,32,9,31,1,27,1,31,1,32,5,31,1,28,1,27,4,31,10,32,1,31,8,32,1,31,14,32,3,31,6,32,2,31,6,32,2,35,2,34,9,35,1,34,9,35,1,34,6,32,1,31,3,27,1,28,1,31,1,28,13,27,1,28,8,27,1,31,1,32,1,28,2,31,1,32,3,31,3,32,1,31,1,28,2,27,2,28,2,31,11,28,1,32,1,31,2,32,1,31,1,28,1,31,5,28,2,31,1,28,1,31,1,28,1,27,1,26,1,21,8,14,4,12,1,14,2,12,2,8,1,12,1,14,1,17,2,21,1,27,1,28,3,27,3,26,1,22,1,27,1,22,1,21,3,26,2,21,5,17,10,14,14,12,1,8,3,12,9,8,1,9,3,8,1,12,1,8,3,12,2,8,1,12,1,14,1,17,6,14,1,12,8,8,10,7,3,8,2,7,2,8,5,7,1,8,2,7,2,8,1,9,2,7,8,6,2,5,1,4,6,3,1,2,9,3,4,4,16,5,1,6,1,7,1,17,1,12,1,8,1,12,5,8,3,7,3,8,1,7,9,8,5,12,2,8,2,12,1,9,2,8,5,12,1,8,7,12,7,14,1,17,1,21,1,26,1,22,3,27,1,31,1,27,3,22,1,21,2,17,4,21,1,26,4,27,5,28,1,32,4,28,1,27,2,28,2,31,2,27,4,28,2,32,2,34,3,35,2,34,3,35,1,34,3,35,2,34,8,35,2,34,1,32,1,34,1,35,1,34,1,35,10,32,1,28,3,31,2,32,2,30,2,32,1,31,1,28,1,31,55,32,1,35,6,34,1,35,18,34,5,31,2,28,4,32,1,31,4,28,4,22,15,28,1,27,11,28,1,22,7,28,3,27,2,28,3,27,1,28,1,31,1,28,1,27,12,28,2,31,1,28,2,27,5,21,7,17,3,14,2,12,2,14,1,17,1,22,1,27,6,22,1,21,1,26,1,21,2,22,1,26,1,27,1,31,1,28,1,22,1,21,3,17,2,14,3,17,4,14,1,17,3,12,1,9,9,12,1,9,2,12,1,14,1,9,2,12,3,14,2,17,1,21,2,17,2,14,1,12,1,8,1,9,5,8,4,7,8,6,8,7,2,8,5,12,1,9,14,8,5,7,2,8,4,12,5,14,1,17,1,12,1,8,18,7,3,8,1,12,10,14,1,17,3,21,1,15,1,12,3,7,18,8,1,9,1,8,5,9,5,8,1,12,3,9,14,12,4,14,1,17,1,12,3,7,10,6,1,7,7,17,1,21,1,15,1,21,4,22,9,27,3,28,1,27,1,31,1,28,4,27,9,31,1,32,2,31,1,32,5,31,1,27,5,31,5,32,1,34,1,32,2,31,3,28,5,31,4,28,1,31,2,32,2,31,4,28,3,34,1,32,4,28,1,31,1,28,2,32,3,31,3,28,1,31,1,34,1,32,3,31,1,28,1,31,1,28,2,32,3,31,2,28,2,31,1,34,1,32,3,31,1,28,1,31,1,28,2,32,3,31,2,28,2,31,1,34,1,32,1,31,2,34,1,31,2,32,1,34,1,32,1,34,3,32,1,31,3,34,1,31,3,34,1,32,3,34,2,32,11,34,1,32,1,28,3,27,4,28,10,27,2,22,1,27,4,28,4,27,4,28,5,27,4,28,1,27,8,31,8,32,1,34,3,31,2,32,1,31,1,32,2,31,1,28,2,27,3,31,1,27,1,22,3,21,1,22,1,28,1,31,3,35,1,31,1,28,1,21,4,17,3,21,5,27,1,28,1,31,1,22,1,26,1,27,1,22,1,27,1,22,2,21,3,17,1,21,5,17,4,14,16,12,1,10,1,12,1,14,1,12,2,7,3,6,3,5,9,4,4,3,1,2,7,1,1,2,2,3,6,4,6,5,2,6,1,7,6,8,6,7,7,8,9,7,4,8,2,9,2,12,1,9,1,8,1,9,2,12,1,9,8,8,19,7,1,8,1,9,1,10,1,12,2,9,27,8,2,9,1,12,2,9,3,12,1,10,4,12,1,9,9,12,1,14,1,8,1,7,6,6,5,7,1,8,21,17,2,14,1,17,2,22,1,21,2,22,3,21,1,31,1,28,3,27,1,28,3,31,1,28,3,31,1,34,1,31,1,28,3,31,3,27,4,31,2,27,3,22,2,27,2,28,2,31,1,28,1,27,3,28,1,31,2,32,1,28,1,27,1,28,3,27,1,31,1,34,2,32,1,27,1,22,2,27,4,28,1,31,3,27,1,28,1,31,3,32,1,31,3,27,1,28,3,32,1,31,3,27,1,28,1,31,3,32,1,31,3,27,1,28,3,32,1,31,3,27,1,28,1,31,3,32,1,31,4,27,1,31,2,32,3,31,1,32,6,31,1,32,2,34,1,31,1,32,2,34,2,31,2,34,1,32,1,31,3,32,11,31,1,32,7,31,2,32,4,28,3,31,1,32,7,31,2,32,7,31,1,32,7,31,2,32,1,31,1,27,3,28,8,31,1,27,8,31,4,27,1,31,1,21,1,25,1,21,1,31,1,34,1,31,1,28,1,22,1,17,1,14,1,7,4,6,1,7,1,10,1,27,4,28,1,31,1,32,1,31,1,27,1,21,1,25,2,21,1,17,2,14,1,17,1,14,1,17,2,14,3,17,1,21,2,17,3,14,23,12,1,9,2,7,20,6,12,7,9,6,4,7,1,8,1,7,1,8,4,7,1,8,25,7,4,8,3,7,2,8,19,7,5,8,11,7,4,8,2,7,14,8,1,10,3,14,4,8,1,9,2,12,2,9,2,8,3,9,1,8,9,9,1,12,1,14,1,17,6,21,1,17,1,21,4,17,5,14,4,17,1,14,14,17,3,21,1,27,4,21,2,27,2,21,1,27,2,28,1,22,1,27,1,28,4,32,1,28,1,27,7,31,1,32,2,31,2,28,1,27,4,31,1,28,2,31,2,32,5,31,1,28,1,31,1,28,1,27,1,28,3,32,4,31,2,28,54,31,2,28,1,31,1,27,1,28,1,31,1,28,2,31,1,28,2,31,1,28,3,31,1,28,7,31,1,28,4,31,1,28,3,31,1,28,12,31,1,28,16,31,1,28,7,31,1,28,8,31,1,28,12,31,1,28,2,31,1,27,1,21,4,31,1,27,2,28,2,31,4,27,1,26,1,27,1,28,1,8,2,6,1,5,2,4,1,3,1,2,1,1,2,0,1,1,1,2,1,4,3,5,4,6,2,7,1,9,3,21,2,17,1,14,4,17,2,14,3,17,3,14,2,12,8,9,1,12,3,10,1,9,1,8,9,9,1,12,2,14,2,17,2,21,5,17,1,21,1,25,2,28,2,27,2,31,2,32,2,31,4,27,1,17,1,8,5,7,1,8,1,14,1,21,1,31,1,21,4,17,1,16,2,14,1,10,9,8,4,7,18,6,2,7,7,8,2,7,23,8,1,9,1,7,9,6,1,7,1,8,1,9,2,8,1,9,1,14,4,17,1,16,2,14,3,9,1,14,2,17,2,7,2,6,7,5,3,6,1,7,1,8,14,14,1,17,3,14,1,10,7,14,1,16,3,14,3,17,2,21,2,17,1,14,1,17,7,21,2,27,1,21,1,27,1,21,1,27,1,28,6,27,4,21,1,22,3,27,1,21,1,22,7,27,1,28,1,31,1,27,1,31,9,27,1,28,5,27,1,28,3,31,1,28,2,27,1,22,2,27,2,28,1,27,4,31,1,27,1,28,1,27,2,28,23,27,1,28,29,27,3,31,1,28,1,27,2,28,1,31,2,28,2,27,1,28,5,31,1,28,3,31,2,28,1,31,2,28,3,31,2,28,3,31,1,28,3,31,2,28,2,31,1,28,4,31,1,28,2,31,4,28,1,31,2,28,3,31,5,28,2,31,1,28,4,31,2,28,3,31,3,28,1,31,1,28,2,31,10,28,1,31,1,28,6,31,2,28,1,31,3,28,3,31,1,28,1,22,1,25,1,7,5,6,15,5,2,6,1,7,1,17,1,21,1,17,1,14,3,16,2,17,1,16,1,17,1,21,1,23,1,25,2,27,1,25,2,28,1,27,1,25,4,21,5,17,1,16,3,17,2,21,1,25,1,27,2,31,1,27,2,21,2,17,1,16,1,14,2,10,6,8,2,7,11,6,2,5,1,4,1,2,1,1,6,0,1,1,1,2,1,5,1,6,8,7,2,8,1,12,1,9,8,8,3,9,2,12,3,9,10,8,5,9,2,14,2,17,3,14,1,12,4,9,1,12,1,14,1,17,1,14,1,9,17,8,2,9,1,14,1,10,3,14,2,9,3,8,1,7,4,6,2,5,3,4,2,3,1,4,1,5,1,6,2,5,4,4,4,5,2,6,1,7,1,8,1,14,1,12,3,14,2,10,3,14,1,16,7,14,2,10,6,14,1,10,1,14,7,17,3,16,3,14,1,17,3,21,1,17,2,21,3,22,2,21,1,25,2,28,1,27,1,25,3,27,2,21,2,22,1,25,2,28,5,31,1,28,1,27,4,28,1,31,1,28,7,31,3,28,5,31,5,28,2,31,2,27,4,28,4,31,2,28,1,27,1,28,5,31,3,28,5,31,4,28,5,31,3,28,5,31,4,28,5,31,3,28,5,31,4,28,5,31,1,27,1,31,1,25,1,20,1,27,4,28,2,27,1,31,1,28,1,27,4,28,3,27,3,28,1,31,1,28,4,27,1,31,12,28,4,27,1,31,7,28,5,27,3,28,1,31,1,27,4,28,4,27,12,28,1,25,1,22,1,27,2,28,4,31,1,27,4,28,3,27,1,28,1,31,1,28,1,31,1,28,1,27,4,28,1,25,1,22,1,27,2,31,1,32,3,31,1,27,1,25,2,21,4,25,1,27,2,25,1,21,1,17,1,14,1,16,2,17,1,12,2,14,1,10,2,14,1,16,1,12,2,14,1,8,3,7,4,6,9,5,8,4,3,5,5,6,3,7,2,6,3,5,4,4,1,3,1,2,4,1,22,0,5,2,3,3,2,4,1,5,1,7,14,8,3,7,6,8,1,7,1,8,3,7,7,6,4,5,2,4,2,3,2,4,1,5,1,6,1,7,1,9,19,8,2,7,6,8,1,7,1,6,11,5,7,6,6,7,1,8,2,9,4,8,1,9,4,8,3,9,1,12,2,9,1,14,3,12,3,9,2,12,1,14,1,9,1,14,1,9,2,12,1,10,3,12,1,14,1,12,2,9,1,12,3,14,1,16,3,17,7,21,1,17,1,16,3,17,9,21,1,27,1,28,2,27,5,25,5,22,3,25,1,22,4,21,17,25,5,22,4,25,4,21,3,25,1,22,13,25,1,21,4,25,3,21,9,25,1,21,4,25,3,21,9,25,1,21,2,25,1,22,3,21,1,17,1,21,1,25,5,27,1,25,1,21,1,25,1,27,1,25,1,23,4,25,1,21,1,25,1,27,6,25,1,21,4,25,1,23,1,25,2,21,1,25,1,27,1,25,1,23,4,25,1,21,2,25,2,21,1,25,1,27,1,23,1,21,4,25,1,21,1,27,1,25,1,17,1,25,2,27,5,25,1,23,1,21,1,27,1,21,3,25,3,21,10,27,1,25,1,17,1,25,2,27,5,25,1,21,1,23,1,27,3,25,1,27,6,25,16,21,1,22,1,17,1,16,3,17,1,16,1,14,1,11,1,14,3,16,1,17,1,9,2,16,1,7,1,6,7,5,10,4,7,3,7,2,7,3,12,2,1,3,1,2,2,3,1,4,1,5,7,6,16,5,3,6,2,7,21,8,2,7,1,8,2,7,20,6,1,7,29,8,1,9,1,10,9,14,2,17,1,16,2,17,1,16,1,14,1,11,3,9,1,10,1,14,1,16,2,10,4,8,1,9,2,10,1,11,1,10,4,8,1,9,3,14,1,11,4,9,4,14,3,9,6,14,1,16,6,14,5,17,1,21,2,22,2,21,2,22,1,21,1,17,18,21,6,25,1,21,8,25,2,21,1,25,1,21,2,25,1,22,1,25,2,21,2,25,1,27,8,25,1,21,7,25,1,22,2,21,1,25,1,21,1,25,1,23,1,25,3,21,6,25,2,21,8,25,1,21,7,25,1,21,3,25,1,23,4,25,1,21,7,25,1,21,3,25,1,21,1,20,2,21,1,20,1,21,7,25,1,23,1,21,1,24,1,21,1,20,8,25,2,21,1,25,2,21,1,23,4,25,1,21,1,25,1,24,9,25,1,23,11,25,1,24,1,20,1,21,1,20,1,17,4,25,3,21,2,24,1,21,6,25,2,20,10,21,1,20,1,17,4,25,4,21,2,20,1,25,1,21,1,24,15,25,1,21,1,19,1,17,2,16,1,20,3,14,1,16,1,14,3,16,5,14,1,11,3,14,1,10,1,14,1,10,1,14,1,16,1,17,1,16,2,17,1,18,3,17,1,16,1,14,1,10,1,9,3,8,17,7,9,6,11,5,3,6,1,7,1,8,2,14,1,11,1,10,2,14,1,10,6,8,1,9,3,8,1,9,1,8,1,9,1,8,1,10,1,14,1,16,1,14,1,9,26,8,1,10,1,14,1,16,1,14,2,11,1,14,1,16,5,17,1,20,1,11,4,17,2,14,1,9,52,8,2,9,2,10,5,9,5,10,4,9,2,10,1,11,1,14,4,10,2,14,1,11,1,10,1,11,2,10,1,14,1,10,12,14,11,16,1,17,1,21,2,25,1,24,1,19,1,16,2,17,1,21,1,24,1,21,1,16,2,17,1,21,1,25,1,24,2,20,1,25,1,21,1,20,3,25,1,23,9,25,1,21,19,25,1,23,4,25,2,21,1,25,1,20,1,21,1,23,20,25,1,20,2,25,1,21,1,20,1,21,1,25,1,20,1,24,3,25,2,21,1,24,1,21,1,20,12,25,2,21,1,24,1,21,1,20,2,21,3,20,8,21,3,20,1,17,4,21,1,23,4,21,2,20,2,17,3,21,4,20,10,21,1,23,2,21,2,23,9,21,1,20,1,21,1,23,3,21,3,20,2,21,3,20,2,21,3,20,2,21,10,20,5,21,1,23,4,19,3,17,1,16,1,17,15,20,2,17,1,16,3,17,3,10,2,16,2,17,1,16,2,17,2,16,1,17,1,16,1,17,1,14,2,16,1,19,1,17,4,10,1,14,1,16,2,17,1,16,2,10,8,16,2,17,1,20,2,17,4,16,2,17,1,21,2,17,1,16,4,17,2,16,4,17,1,16,1,14,5,16,5,17,1,16,1,9,12,8,3,9,11,8,7,9,37,8,1,10,51,8,1,9,3,10,3,14,16,10,2,14,1,16,1,14,2,16,1,10,1,16,4,10,1,16,3,17,4,16,6,17,4,16,4,17,6,16,3,17,1,16,3,10,5,17,2,16,1,17,3,20,2,21,1,20,2,17,6,21,2,17,1,20,2,21,5,20,4,21,2,23,1,21,2,17,1,20,14,21,1,20,1,17,1,20,2,21,5,20,14,21,1,17,3,20,1,21,2,20,1,17,1,20,4,21,3,20,1,17,4,21,1,23,8,21,4,20,1,23,3,24,1,23,1,24,14,25,1,24,1,21,3,20,1,21,15,25,1,24,1,21,4,20,1,21,2,25,1,23,5,21,7,25,1,24,1,21,2,25,1,17,1,21,1,25,1,21,4,24,2,21,3,24,1,21,1,24,15,25,1,21,7,20,25,21,1,20,11,21,1,20,5,21,1,20,13,16,2,10,1,16,1,11,1,10,5,11,4,10,2,11,1,10,1,11,26,10,33,11,21,10,2,11,4,10,4,11,2,10,1,11,55,10,2,11,7,16,2,11,32,16,24,17,1,14,1,16,1,20,2,21,1,20,4,21,1,24,13,25,2,21,1,22,2,24,1,25,5,24,1,21,1,23,2,24,1,21,1,24,6,25,1,24,2,21,1,25,2,24,1,21,3,20,1,21,1,24,14,25,1,24,2,21,1,25,1,24,1,23,1,21,2,20,1,21,1,24,19,25,1,23,5,21,1,24,6,25,1,24,2,17,1,22,2,19,1,21,7,25,1,23,6,25,2,20,3,25,1,20,1,19,12,25,1,23,1,25,1,20,1,19,4,25,1,19,2,25,1,17,1,20,3,21,2,20,6,25,1,16,1,23,1,20,1,24,1,25,1,19,1,16,1,19,1,20,1,25,1,20,2,21,1,25,1,23,2,21,1,19,1,16,1,24,11,25,1,23,2,25,1,20,8,21,1,20,1,17,3,20,8,21,1,20,1,17,1,21,1,20,1,17,2,14,2,17,1,14,1,16,2,17,1,16,2,14,5,17,4,14,1,17,17,14,1,9,1,8,27,9,1,8,162,9,34,14,17,17,1,21,8,25,3,23,2,25,1,20,1,19,2,21,1,19,1,23,1,20,1,25,3,21,1,25,1,24,1,20,1,21,1,19,1,17,1,20,1,23,4,25,1,20,1,17,1,21,2,25,1,23,4,25,1,20,1,21,3,25,2,23,1,24,4,25,2,23,1,24,1,25,1,17,1,20,3,25,1,24,3,25,1,24,1,16,2,23,4,25,1,24,2,23,10,25,1,17,1,20,2,21,1,24,2,21,2,25,2,23,2,25,1,17,1,21,1,23,4,21,1,23,1,20,2,24,3,23,1,17,1,21,2,20,1,24,1,23,2,21,1,24,3,23,1,20,1,17,1,23,2,20,2,24,1,20,1,23,1,24,3,23,2,17,1,24,1,20,1,21,2,24,1,21,1,24,1,21,3,23,6,17,1,24,2,20,2,24,1,20,2,16,2,17,1,23,2,17,1,21,1,20,1,21,1,24,1,21,1,20,2,24,2,23,1,21,2,17,1,21,1,20,3,24,1,20,2,24,3,23,1,17,3,20,1,24,1,23,2,21,1,24,4,23,1,20,1,24,2,21,2,24,1,21,1,23,1,24,3,23,1,21,1,17,1,25,2,20,2,21,2,20,1,16,2,17,1,20,1,17,2,16,1,19,3,20,1,19,4,16,1,20,3,17,1,16,4,17,1,16,1,14,4,11,3,14,40,11,2,14,5,11,1,10,4,11,3,10,8,11,1,10,7,11,2,10,7,11,1,10,6,11,1,10,5,11,1,10,3,11,2,10,11,11,1,9,2,11,1,10,7,11,1,10,7,11,2,10,6,11,5,10,5,11,1,10,48,11,1,16,30,17,1,21,1,24,1,23,1,21,3,20,3,24,1,21,2,24,1,23,3,21,1,24,1,21,1,20,2,24,3,23,3,17,2,24,2,21,3,17,1,23,1,20,1,21,2,24,1,20,2,24,2,23,1,21,3,17,1,20,3,24,1,21,2,17,1,21,1,20,1,21,2,24,2,21,4,23,1,20,3,17,4,24,3,17,1,21,1,20,3,24,1,21,2,24,3,23,3,17,4,24,3,17,1,24,1,20,1,21,2,24,1,20,2,24,3,23,3,17,1,21,3,24,1,21,2,17,1,21,1,20,1,19,1,21,1,25,2,21,1,25,1,21,1,20,1,17,1,21,1,20,1,23,1,21,1,20,3,21,1,20,1,24,1,25,2,21,1,25,4,24,2,25,1,21,1,25,1,24,1,25,1,20,1,23,1,25,3,24,3,25,1,21,1,25,1,24,1,25,1,20,2,25,3,24,7,25,1,21,1,25,1,24,1,25,1,20,2,17,2,25,1,24,2,25,1,23,1,21,1,25,1,24,1,25,1,20,2,25,3,24,2,25,2,21,3,24,1,20,2,25,3,24,2,25,1,21,1,23,2,22,2,21,3,22,3,20,2,17,1,25,2,22,1,20,1,21,3,22,2,21,1,20,3,17,1,20,3,17,1,14,1,16,9,14,2,11,4,14,1,16,1,11,1,16,1,14,4,16,1,14,5,16,3,14,1,11,6,14,2,11,11,14,2,11,12,14,2,11,1,16,3,14,4,10,3,11,1,10,4,11,3,10,2,11,1,10,2,8,4,10,3,8,1,9,1,10,3,11,1,10,3,8,1,9,3,11,1,10,1,8,2,9,1,10,2,11,5,10,1,8,1,10,3,11,1,9,1,8,3,10,2,11,2,10,1,9,1,10,2,9,1,11,3,10,1,9,1,8,2,9,1,10,2,11,2,10,1,9,1,8,2,10,2,11,3,10,1,9,3,8,1,9,6,10,1,8,1,9,1,8,3,10,1,11,7,14,1,11,4,14,4,16,2,14,2,16,1,11,5,16,8,14,5,16,3,14,1,11,3,14,30,16,1,17,1,21,1,20,3,17,1,16,1,19,1,20,2,21,1,17,1,19,2,20,1,16,1,17,1,21,2,24,1,20,1,25,1,24,1,20,2,21,11,25,1,21,1,25,1,24,1,25,1,20,2,25,3,24,11,25,1,21,1,25,1,24,1,25,2,21,1,25,4,24,10,25,2,21,3,24,1,20,2,25,3,24,11,25,1,21,1,25,1,24,1,25,1,20,2,25,3,24,11,25,2,21,1,24,1,23,1,24,1,23,3,20,1,23,1,21,1,17,2,23,1,24,2,20,2,17,88,25,1,21,4,17,9,25,1,19,1,16,3,17,1,16,2,17,1,20,4,17,6,20,28,17,1,20,12,17,1,20,2,17,1,19,19,17,1,14,2,10,14,17,4,10,1,14,2,10,1,14,2,16,1,14,1,16,3,17,1,16,1,10,3,14,3,16,2,10,1,11,1,14,1,16,3,17,1,16,4,10,1,17,1,16,2,17,2,14,2,10,1,16,3,17,1,16,1,11,1,10,2,14,4,17,2,14,1,11,2,14,4,17,1,11,3,10,1,16,4,17,1,11,1,10,3,14,1,16,4,17,1,16,2,10,1,16,3,17,4,16,4,17,2,16,5,17,1,16,4,17,6,16,44,17,1,20,1,17,1,20,4,17,2,20,1,14,1,10,1,17,2,24,1,20,1,16,1,11,3,16,1,11,2,16,1,21,1,20,1,17,1,20,1,23,1,25,1,24,1,20,2,17,98,25,1,20,1,21,1,24,1,20,1,17,1,24,7,25,1,17,1,20,1,17,1,23,102,25,2,23,6,25,1,23,4,20,9,25,9,20,1,24,4,25,4,20,4,25,1,21,2,20,1,24,3,25,1,24,1,21,4,25,3,20,4,25,2,23,12,25,1,23,2,20,1,23,8,25,1,20,8,25,1,24,7,20,1,25,1,21,3,20,1,21,1,25,1,24,1,20,1,21,2,25,6,20,4,25,1,24,8,20,4,25,1,23,2,20,1,21,4,25,1,21,4,25,2,20,1,24,1,25,1,24,1,25,1,20,1,21,4,25,4,20,4,25,2,21,1,25,1,24,5,20,8,25,1,21,3,20,1,21,4,25,1,20,4,25,1,21,1,20,1,24,1,25,1,24,1,25,7,20,9,25,4,20,4,25,1,21,3,20,1,24,4,25,4,20,4,25,1,23,7,20,1,21,4,25,6,20,1,21,1,25,1,23,1,24,1,23,1,21,3,20,1,21,1,20,1,25,1,27,2,25,1,21,1,20,1,23,1,25,1,24,1,25,2,20,98,25,1,20,1,22,2,20,2,21,4,20,1,21,3,17,2,24,4,20,5,21,2,20,1,21,1,20,2,21,2,20,5,21,2,20,1,21,1,20,3,21,1,20,3,21,2,20,3,21,1,20,3,21,1,20,3,21,1,20,3,21,2,20,3,21,1,20,3,21,1,20,3,21,2,20,2,21,2,20,3,21,1,20,3,21,1,20,3,21,2,20,3,21,1,20,3,21,1,20,1,21,3,20,3,21,2,20,3,21,1,20,1,21,255,20,33,20,4,21,1,22,2,20,1,21,2,20,1,21,2,20,90,21,1,20,1,21,1,24,2,21,1,25,1,21,4,23,1,25,2,20,4,25,3,23,1,24,3,25,1,24,2,23,1,25,1,21,2,25,2,23,4,25,3,23,1,24,1,21,1,25,2,24,1,21,2,25,1,24,1,21,1,24,1,25,2,24,1,21,1,25,2,24,1,21,1,25,2,24,1,21,2,25,1,24,2,21,1,25,2,24,1,21,1,25,2,24,1,21,1,25,2,24,1,21,1,24,1,25,1,24,2,21,1,25,2,24,1,21,1,25,2,24,1,21,2,25,1,24,1,21,1,24,1,25,1,24,2,21,1,25,2,24,1,21,1,25,2,24,1,21,2,25,1,24,1,21,1,24,1,25,1,24,1,23,1,21,1,23,255,20,30,20,4,21,4,25,1,21,1,23,1,24,1,21,1,24,1,25,2,23,1,24,89,25,1,23,255,25,255,25,255,25,255,25,255,25,255,25,6,25};
static const u16 SKY_NIGHT_PAL[256] = {0xCD6A,0xC949,0xC548,0xC528,0xC128,0xBD06,0xB0C5,0xA883,0xA883,0xA483,0xA482,0xA462,0xA483,0xA483,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA062,0xA062,0xA062,0xA062,0xA062,0xA062,0xA062,0xA062,0xA062,0xA062,0x9C42,0x9C42,0x9C41,0x9C41,0x9C41,0x9C41,0x9841,0x9841,0x9841,0x9841,0x9841,0x9841,0x9841,0x9821,0x9821,0x9421,0x9421,0x9421,0x9421,0x9421,0x9420,0x9020,0x9420,0x9020,0x9000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000};

static u8  skyBuf[512 * 64];
static int skyTex[2];                     /* 0 dia, 1 noche */

static void skyDecode(const u8 *rle, int n)
{
    int i, o = 0;
    for (i = 0; i + 1 < n && o < 512 * 64; i += 2) {
        int c = rle[i];
        while (c-- > 0 && o < 512 * 64) skyBuf[o++] = rle[i + 1];
    }
    while (o < 512 * 64) skyBuf[o++] = 0;
}

static void initSky(void)
{
    vramSetBankA(VRAM_A_TEXTURE);
    vramSetBankE(VRAM_E_TEX_PALETTE);

    glGenTextures(2, skyTex);

    skyDecode(SKY_DAY_RLE, (int)sizeof(SKY_DAY_RLE));
    glBindTexture(0, skyTex[0]);
    glTexImage2D(0, 0, GL_RGB256, TEXTURE_SIZE_512, TEXTURE_SIZE_64, 0, TEXGEN_TEXCOORD, skyBuf);
    glColorTableEXT(0, 0, 256, 0, 0, SKY_DAY_PAL);

    skyDecode(SKY_NIGHT_RLE, (int)sizeof(SKY_NIGHT_RLE));
    glBindTexture(0, skyTex[1]);
    glTexImage2D(0, 0, GL_RGB256, TEXTURE_SIZE_512, TEXTURE_SIZE_64, 0, TEXGEN_TEXCOORD, skyBuf);
    glColorTableEXT(0, 0, 256, 0, 0, SKY_NIGHT_PAL);

    glBindTexture(0, 0);
}

/* ------------------------------------------------------------------ */
/* Cielo: un cilindro con la textura alrededor de la camara (sin posicion), un cono arriba,
 * y delante el sol, la luna y las estrellas. Todo antes que el mundo: el terreno lo tapa solo. */
#define SKY_R      70                     /* sol, luna y estrellas */
#define NUM_STARS  24
#define DOME_SEGS  12
#define DOME_SC    16                     /* escala: el cilindro mide 5.0 * 16 = 80 de radio */
#define DOME_Y0    (-6)                   /* altura de abajo y de arriba del cilindro, y del cenit */
#define DOME_Y1    62
#define DOME_YZ    100

/* direccion (dx,dy,dz en f32, longitud ~1) -> posicion en la vista. 0 si queda detras o muy de lado */
static int skyView(f32 dx, f32 dy, f32 dz, int yaw, int pitch, f32 *ox, f32 *oy, f32 *oz)
{
    f32 sy = sinLerp(yaw),   cy = cosLerp(yaw);
    f32 sp = sinLerp(pitch), cp = cosLerp(pitch);
    f32 x1 = mulf32(dx, cy) - mulf32(dz, sy);
    f32 z1 = mulf32(dx, sy) + mulf32(dz, cy);
    f32 y2 = mulf32(dy, cp) - mulf32(z1, sp);
    f32 z2 = mulf32(dy, sp) + mulf32(z1, cp);

    if (z2 > -1024) return 0;                          /* menos de ~75 grados del frente: se ve */
    *ox = x1 * SKY_R;  *oy = y2 * SKY_R;  *oz = z2 * SKY_R;
    return 1;
}

static void skyQuad(f32 vx, f32 vy, f32 vz, v16 hw, v16 hh, int r, int g, int b)
{
    glPushMatrix();
    glTranslatef32(vx, vy, vz);
    glColor(RGB15(r, g, b));
    glBegin(GL_QUADS);
    glVertex3v16(-hw, -hh, 0); glVertex3v16(hw, -hh, 0);
    glVertex3v16(hw, hh, 0);   glVertex3v16(-hw, hh, 0);
    glEnd();
    glPopMatrix(1);
}

/* Una capa del cilindro con su textura (dia o noche). sc = escala (el radio), tint = color de modulacion */
static void drawDomeLayer(int tex, f32 sc, int yaw, int pitch, int ps, int tr, int tg, int tb)
{
    int k;
    const v16 yb = (v16)((DOME_Y0 * 4096) / DOME_SC), yt = (v16)((DOME_Y1 * 4096) / DOME_SC);
    f32 sy = sinLerp(yaw), cy = cosLerp(yaw);

    glBindTexture(0, tex);
    glPushMatrix();
    glRotateXi(pitch);                        /* mismo giro que el mundo, sin posicion */
    glRotateYi((-yaw) & 0x7FFF);
    glScalef32(sc, sc, sc);
    glColor(RGB15(tr, tg, tb));
    glBegin(GL_QUADS);
    for (k = 0; k < DOME_SEGS; k++) {
        int a0 = k * 32768 / DOME_SEGS, a1 = (k + 1) * 32768 / DOME_SEGS;
        int u0 = (k < 6) ? k * 512 / 6 : 512 - (k - 6) * 512 / 6;
        int u1 = (k < 6) ? (k + 1) * 512 / 6 : 512 - (k + 1 - 6) * 512 / 6;
        int am = a0 + 32768 / (2 * DOME_SEGS);
        f32 zc = mulf32(sinLerp(am), sy) - mulf32(cosLerp(am), cy);   /* hacia donde mira, -1 = de frente */
        v16 x0 = (v16)(sinLerp(a0) * 5), z0 = (v16)(-cosLerp(a0) * 5);
        v16 x1 = (v16)(sinLerp(a1) * 5), z1 = (v16)(-cosLerp(a1) * 5);

        if (ps > -ANG(12) && zc > -2048) continue;                    /* fuera de la vista (si no mira arriba) */
        glTexCoord2t16(inttot16(u0), inttot16(64)); glVertex3v16(x0, yb, z0);
        glTexCoord2t16(inttot16(u1), inttot16(64)); glVertex3v16(x1, yb, z1);
        glTexCoord2t16(inttot16(u1), 0);            glVertex3v16(x1, yt, z1);
        glTexCoord2t16(inttot16(u0), 0);            glVertex3v16(x0, yt, z0);
    }
    glEnd();
    glPopMatrix(1);
}

static void drawSky(int yaw, int pitch)
{
    int i, th = (int)((long long)(clockMinutes() - 360) * 32768 / 1440);   /* 6:00 sale por un lado, 18:00 se pone */
    int ps = (pitch > 16384) ? pitch - 32768 : pitch;                       /* negativo = mirando arriba */
    f32 sx = mulf32(cosLerp(th), floattof32(0.94));
    f32 sy2 = mulf32(sinLerp(th), floattof32(0.94));
    f32 dz = floattof32(-0.34);
    f32 vx, vy, vz;

    /* cilindro: la noche siempre abajo y encima el dia, mas o menos transparente */
    glPolyFmt(POLY_ALPHA(31) | POLY_CULL_NONE | POLY_ID(4));
    drawDomeLayer(skyTex[1], I2F(DOME_SC), yaw, pitch, ps, 31, 31, 31);
    if (skyT > 0) {
        int al = (skyT >= 32) ? 31 : skyT;
        glPolyFmt(POLY_ALPHA(al) | POLY_CULL_NONE | POLY_ID(5));
        drawDomeLayer(skyTex[0], floattof32(15.8), yaw, pitch, ps, 31, skyTintG, skyTintB);
    }
    glBindTexture(0, 0);                                     /* lo demas va sin textura */
    glPolyFmt(POLY_ALPHA(31) | POLY_CULL_NONE | POLY_ID(1));

    /* cono del cenit (solo si miras hacia arriba) */
    if (ps < -ANG(5)) {
        int r = (SKY_NT_R * (32 - skyT) + SKY_DT_R * skyT) / 32;
        int g = (SKY_NT_G * (32 - skyT) + SKY_DT_G * skyT) / 32;
        int b = (SKY_NT_B * (32 - skyT) + SKY_DT_B * skyT) / 32;
        int k;
        const v16 yt = (v16)((DOME_Y1 * 4096) / DOME_SC), yz = (v16)((DOME_YZ * 4096) / DOME_SC);
        glPushMatrix();
        glRotateXi(pitch);                    /* mismo giro que el mundo, sin posicion */
        glRotateYi((-yaw) & 0x7FFF);
        glScalef32(I2F(DOME_SC), I2F(DOME_SC), I2F(DOME_SC));
        glColor(RGB15(r, g, b));
        glBegin(GL_TRIANGLES);
        for (k = 0; k < DOME_SEGS; k++) {
            int a0 = k * 32768 / DOME_SEGS, a1 = (k + 1) * 32768 / DOME_SEGS;
            glVertex3v16((v16)(sinLerp(a0) * 5), yt, (v16)(-cosLerp(a0) * 5));
            glVertex3v16((v16)(sinLerp(a1) * 5), yt, (v16)(-cosLerp(a1) * 5));
            glVertex3v16(0, yz, 0);
        }
        glEnd();
        glPopMatrix(1);
    }

    /* estrellas: solo de noche, y solo las que caen en la vista */
    if (skyT < 26) {
        int br = (26 - skyT) * 31 / 26;
        for (i = 0; i < NUM_STARS; i++) {
            unsigned h = hash2(i, 5, 91);
            int az = (int)(h & 0x7FFF);
            int el = 1200 + (int)((h >> 15) % 6800);
            f32 ce = cosLerp(el);
            int c = br - (int)((h >> 9) & 7);
            if (c < 6) c = 6;
            if (!skyView(mulf32(sinLerp(az), ce), sinLerp(el), -mulf32(cosLerp(az), ce), yaw, pitch, &vx, &vy, &vz)) continue;
            glPushMatrix();
            glTranslatef32(vx, vy, vz);
            glColor(RGB15(c, c, c));
            glBegin(GL_TRIANGLES);
            glVertex3v16(floattov16(-0.32), floattov16(-0.22), 0);
            glVertex3v16(floattov16(0.32), floattov16(-0.22), 0);
            glVertex3v16(0, floattov16(0.36), 0);
            glEnd();
            glPopMatrix(1);
        }
    }

    /* sol */
    if (sy2 > -floattof32(0.05) && skyView(sx, sy2, dz, yaw, pitch, &vx, &vy, &vz)) {
        if (sy2 < floattof32(0.3)) skyQuad(vx, vy, vz, floattov16(5.0), floattov16(5.0), 31, 17, 5);   /* alba y ocaso */
        else                       skyQuad(vx, vy, vz, floattov16(5.0), floattov16(5.0), 31, 30, 14);
    }
    /* luna: opuesta al sol */
    if (-sy2 > -floattof32(0.05) && skyView(-sx, -sy2, -dz, yaw, pitch, &vx, &vy, &vz)) {
        skyQuad(vx, vy, vz, floattov16(3.6), floattov16(3.6), 27, 28, 31);
        skyQuad(vx + I2F(1) / 2, vy + floattof32(0.6), vz + floattof32(0.4), floattov16(1.1), floattov16(1.1), 20, 21, 26);   /* un crater */
    }
}

/* Dibuja todo un cuadro en 3D (primera persona) */
static void renderScene(f32 px, f32 py, f32 pz, int yaw, int pitch, int vac)
{
    int i;

    glPolyFmt(POLY_ALPHA(31) | POLY_CULL_NONE | POLY_ID(1));
    glLoadIdentity();
    drawSky(yaw & 0x7FFF, pitch & 0x7FFF);
    glLoadIdentity();
    glRotateXi(pitch & 0x7FFF);
    glRotateYi((-yaw) & 0x7FFF);
    glTranslatef32(-px, -(EYE_H + py), -pz);

    drawTerrain();

    for (i = 0; i < numObjs; i++) {
        if (culled(objs[i].x, objs[i].z, 2)) continue;
        fogFor(objs[i].x, objs[i].z);
        if (objs[i].kind == OBJ_TREE)        drawTree(&objs[i]);
        else if (objs[i].kind == OBJ_PILLAR) drawPillar(&objs[i]);
        else                                 drawRock(&objs[i]);
    }

    for (i = 0; i < NUM_PLOTS; i++) drawPlotStructure(i);

    for (i = 0; i < MAX_PLANTS; i++) {
        if (!plants[i].active) continue;
        if (plants[i].plot >= 0) drawPlot(&plants[i]);
        drawPlant(&plants[i]);
    }

    drawMarket();
    drawHouse();

    for (i = 0; i < MAX_ITEMS; i++)  if (items[i].active)  drawItem(&items[i]);
    for (i = 0; i < MAX_SLIMES; i++) if (slimes[i].active) drawSlime(&slimes[i]);

    /* aspiradora y mira: se dibujan pegadas a la camara, sin niebla */
    fogK = 0;
    glLoadIdentity();
    drawViewmodel(vac);
    drawCrosshair();
}

/* ------------------------------------------------------------------ */
/* Inicio                                                              */
/* ------------------------------------------------------------------ */

/* Dos slimes y algo de semillas en el rancho para empezar */
static void placeStarter(void)
{
    int i;
    initSlime(&slimes[0], 0, I2F(-5), I2F(53));
    initSlime(&slimes[1], 2, I2F(6), I2F(54));
    for (i = 0; i < 3; i++) {
        spawnItem(ITEM_FOOD0,     I2F(-2 + i * 2), 0, I2F(40), 0, 0, 0);
        spawnItem(ITEM_FOOD0 + 1, I2F(-1 + i * 2), 0, I2F(42), 0, 0, 0);
    }
}

static int countAlive(void)
{
    int i, n = 0;
    for (i = 0; i < MAX_SLIMES; i++) if (slimes[i].active) n++;
    return n;
}

/* ------------------------------------------------------------------ */
/* Main                                                                */
/* ------------------------------------------------------------------ */

int main(void)
{
    f32 px = 0, pz = I2F(38);
    f32 py = 0, pvy = 0;                   /* altura absoluta de los pies y velocidad vertical */
    int grounded = 1;
    int yaw = ANG(180), pitch = ANG(10);   /* pitch positivo = mirar hacia abajo */
    int spawnTimer = 120;
    int priceTimer = 300;
    int fireTimer = 0;
    int touchFrames = 0;
    int region = 1, lastRegion = -1;
    int i;

    srand(20261127);

    lcdMainOnTop();
    videoSetMode(MODE_0_3D);
    consoleDemoInit();                 /* pantalla inferior: texto */

    glInit();
    initSky();
    glEnable(GL_ANTIALIAS | GL_TEXTURE_2D);
    glClearColor(14, 24, 31, 31);
    glClearPolyID(63);
    glClearDepth(0x7FFF);
    glViewport(0, 0, 255, 191);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(65, 256.0 / 192.0, 0.4, 120);
    glMatrixMode(GL_MODELVIEW);

    initTerrain();
    initPlots();
    for (i = 0; i < NUM_SLOTS; i++) { slots[i].item = 0; slots[i].count = 0; }
    for (i = 0; i < MAX_SLIMES; i++) slimes[i].active = 0;
    for (i = 0; i < MAX_ITEMS; i++) items[i].active = 0;
    placeStarter();

    gpx = px;
    gpz = pz;

    while (1) {
        u32 held, down;
        int u, r, vac, turn;
        touchPosition touch;

        scanKeys();
        held = keysHeld();
        down = keysDown();
        tick++;

        /* ---- camara ---- */
        turn = 0;
        if (held & KEY_Y) turn += CAM_TURN;
        if (held & KEY_A) turn -= CAM_TURN;
        yaw = (yaw + turn) & 0x7FFF;
        if (held & KEY_X) pitch -= CAM_PITCH;      /* mirar arriba */
        if (held & KEY_B) pitch += CAM_PITCH;      /* mirar abajo */
        if (pitch >  PITCH_LIM) pitch =  PITCH_LIM;
        if (pitch < -PITCH_LIM) pitch = -PITCH_LIM;

        /* ---- jugador ---- */
        u = ((held & KEY_UP) ? 1 : 0)    - ((held & KEY_DOWN) ? 1 : 0);
        r = ((held & KEY_RIGHT) ? 1 : 0) - ((held & KEY_LEFT) ? 1 : 0);
        vac = (held & KEY_R) != 0;

        if (menuPlot >= 0) { u = 0; r = 0; vac = 0; }       /* con el menu abierto te quedas quieto */

        updateEnergy((menuPlot < 0) && (held & KEY_START) != 0, (u != 0 || r != 0));
        movePlayer(&px, &pz, &py, &pvy, &grounded, u, r, yaw, (menuPlot < 0) && (held & KEY_L) != 0);
        gpx = px;
        gpz = pz;
        camFX = -sinLerp(yaw);
        camFZ = -cosLerp(yaw);

        /* ---- cargar y descargar el mundo alrededor ---- */
        {
            int cx = px >> CHUNK_SHIFT;
            int cz = pz >> CHUNK_SHIFT;
            if (cx != chunkCX || cz != chunkCZ) {
                chunkCX = cx;
                chunkCZ = cz;
                rebuildChunks(cx, cz);
            }
        }

        region = inRanchM(px, pz, 0) ? 1 : 0;
        {
            int zn = zoneAt(F2I(px), F2I(pz));
            if (zn != zone) { zone = zn; hudDirty = 1; }
        }
        if (region != lastRegion) { lastRegion = region; hudDirty = 1; }

        /* ---- boton de parcela: SELECT abre y cierra el menu ---- */
        {
            int np = (menuPlot >= 0) ? menuPlot : plotButtonNear(px, pz);
            if (np != nearPlot) { nearPlot = np; hudDirty = 1; }
            {
                int ns = (menuPlot >= 0) ? -1 : siloNear(px, pz);
                if (ns != nearSilo) { nearSilo = ns; hudDirty = 1; }
            }
            if ((down & KEY_SELECT) && menuPlot < 0 && nearSilo >= 0) {
                siloSel = (siloSel + 1) % SILO_KINDS;
                hudDirty = 1;
            } else if (down & KEY_SELECT) {
                if (menuPlot >= 0) {
                    menuPlot = -1;
                    hudDirty = 1;
                } else if (nearPlot >= 0 && (plotType[nearPlot] == PLOT_EMPTY || plotType[nearPlot] == PLOT_CORRAL)) {
                    menuPlot = nearPlot;
                    menuSel = 0;
                    noteTimer = 0;
                    hudDirty = 1;
                }
            }
        }

        /* ---- pantalla tactil: menu, elegir slot o disparar ---- */
        if (fireTimer > 0) fireTimer--;
        if (held & KEY_TOUCH) touchFrames++; else touchFrames = 0;

        /* se ignora el primer cuadro del toque: suele traer una lectura imprecisa */
        if (touchFrames >= 2) {
            touchRead(&touch);
            if (touch.px != 0 || touch.py != 0) {
                if (menuPlot >= 0) {
                    int idx = slotAtY(touch.py);
                    int isUp = (plotType[menuPlot] != PLOT_EMPTY);
                    if (idx >= 0 && idx < (isUp ? NUM_UPS : NUM_BUILDS)) {
                        if (idx != menuSel) { menuSel = idx; hudDirty = 1; }
                    } else if (touch.py >= 112 && touch.py < 136 && touchFrames == 2) {
                        int res = isUp ? tryUpgrade(menuPlot, menuSel) : tryBuy(menuPlot, menuSel);
                        if (res == 0) {
                            noteText = isUp ? "Mejora lista!" : "Construccion lista!";
                            noteTimer = 180;
                            menuPlot = -1;
                        } else if (res == 1) {
                            noteText = "No te alcanza el dinero";
                            noteTimer = 120;
                        }
                        hudDirty = 1;
                    }
                } else {
                    int idx = slotAtY(touch.py);
                    if (idx >= 0) {
                        if (idx != selSlot) { selSlot = idx; hudDirty = 1; }
                    } else if (fireTimer == 0) {
                        if (fireItem(px, py, pz, yaw, pitch)) fireTimer = FIRE_COOLDOWN;
                    }
                }
            }
        }

        /* ---- slimes, comida, plantas y aspiradora ---- */
        vacuum(px, py, pz, yaw, pitch, turn, vac);
        updateSlimes();
        updateEating();
        updateDayNight();
        updateItems();
        updateSilos();
        updateCorralUpgrades();
        siloExtract(vac);
        updatePlants();
        updateMarket();
        despawnFar();

        if (nozAbsorb > 0) nozAbsorb--;
        if (nozFire > 0) nozFire--;

        /* slimes silvestres: aparecen lejos y desaparecen al alejarte */
        if (--spawnTimer <= 0) {
            spawnTimer = 90;
            if (countAlive() < MAX_SLIMES) spawnWild();
            spawnWildHen();
        }

        /* ---- precios y mensajes ---- */
        if (--priceTimer <= 0) { priceTimer = 300; recoverPrices(); }
        if (saleMsgTimer > 0 && --saleMsgTimer == 0) hudDirty = 1;
        if (noteTimer > 0 && --noteTimer == 0) hudDirty = 1;
        if (tick % 60 == 0) hudDirty = 1;          /* contador de slimes con hambre */

        /* ---- pantalla inferior ---- */
        if (hudDirty) {
            drawHud(region);
            hudDirty = 0;
        }

        renderScene(px, py, pz, yaw, pitch, vac);

        glFlush(2);                        /* 2 = buffer W: mejor precision con distancias largas */
        swiWaitForVBlank();
    }

    return 0;
}
