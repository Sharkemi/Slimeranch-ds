/*
 * SLIME RANCH DS - prototipo 3D en PRIMERA PERSONA (version 9)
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
#define MAX_ITEMS     32                    /* comida y plorts sueltos en el mundo */
#define MAX_WILD      8                     /* slimes silvestres a la vez */
#define MAX_OBJS      200                   /* arboles y rocas cargados */
#define NUM_PLOTS     8                     /* parcelas del rancho */
#define SPOTS_PER     1                     /* un huerto = una sola planta */
#define NUM_SPOTS     (NUM_PLOTS * SPOTS_PER)
#define FIRST_WILD    NUM_SPOTS             /* de aqui en adelante: plantas silvestres */
#define MAX_PLANTS    (NUM_SPOTS + 20)
#define NUM_SLOTS     4
#define STACK_MAX     20
#define NUM_TYPES     3                     /* tipos de slime (y de plort) */
#define NUM_FOODS     2                     /* tipos de comida */

/* Identificadores de objeto (lo que cabe en la mochila) */
#define ITEM_SLIME0   0                                 /* 0..2 slimes */
#define ITEM_FOOD0    (ITEM_SLIME0 + NUM_TYPES)         /* 3..4 comidas */
#define ITEM_PLORT0   (ITEM_FOOD0 + NUM_FOODS)          /* 5..7 plorts */
#define NUM_ITEMS     (ITEM_PLORT0 + NUM_TYPES)
#define IS_SLIME(k)   ((k) < ITEM_FOOD0)
#define IS_FOOD(k)    ((k) >= ITEM_FOOD0 && (k) < ITEM_PLORT0)
#define IS_PLORT(k)   ((k) >= ITEM_PLORT0)

/* Mundo: una rejilla de alturas de 57 x 57 puntos, uno cada 4 unidades */
#define WORLD_HALF    112                   /* el mundo va de -112 a +112 */
#define CELL          4
#define GRID_N        57
#define GRID_OFF      28
#define PLAY_X        84                    /* zona jugable: las montanas empiezan fuera */
#define PLAY_ZC       4
#define PLAY_ZH       80
#define LIMIT         102                   /* tope para el jugador y los objetos */

/* Rancho: rectangulo x de -30 a 30, z de 32 a 80, puerta en el lado norte */
#define RANCH_HX      30
#define RANCH_Z0      32
#define RANCH_Z1      80
#define GATE_HALF     2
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
} Item;

typedef struct {
    int item;        /* ITEM_* */
    int count;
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
static int   skyR = 14, skyG = 24, skyB = 31;   /* color del cielo y de la niebla */
static int   lastClockTen = -1;
static int   harvestCd = 0;

/* Trozo central que esta cargado */
static int   chunkCX = 9999, chunkCZ = 9999;

/* Dinero y mercado */
static int   money = START_MONEY;
static const int basePrice[NUM_TYPES] = { 10, 14, 18 };
static int   price[NUM_TYPES] = { 10, 14, 18 };
static int   lastSale = 0, lastSaleType = 0, saleMsgTimer = 0, saleFlash = 0;

/* Animacion de la boquilla */
static int   nozAbsorb = 0;
static int   nozFire = 0;

static const char *regionName[2] = { "Pradera", "Rancho" };
static const char *zoneName[5] = { "Moss Blanket", "Rancho", "Dry Reef", "Indigo Quarry", "Ancient Ruins" };
static int zone = 0;

static const char *itemName[NUM_ITEMS] = {
    "Rosa", "Azul", "Naranja",
    "Baya", "Raiz",
    "Plort Rosa", "Plort Azul", "Plort Naranja"
};

static const int slimeCol[NUM_TYPES][3] = {
    { 31, 12, 20 },
    {  9, 17, 31 },
    { 31, 21,  5 }
};

/* Dieta: el bit f esta encendido si el slime come la comida f (0 = Baya, 1 = Raiz) */
static const int slimeDiet[NUM_TYPES] = { 3, 1, 2 };   /* Rosa: todo, Azul: Baya, Naranja: Raiz */
static const int slimeFav[NUM_TYPES]  = { 0, 0, 1 };   /* comida favorita (da 2 plorts) */

/* Parcelas: centros (2 filas de 3) y lo que hay en cada una */
static const int plotCX[NUM_PLOTS] = { -21, -7, 7, 21, -21, -7, 7, 21 };
static const int plotCZ[NUM_PLOTS] = {  58, 58, 58, 58,  72, 72, 72, 72 };
static int plotType[NUM_PLOTS];

/* Silo: guarda comida y plorts (5 clases: Baya, Raiz y los 3 plorts) */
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
 * Zonas libres: Moss Blanket (centro), el camino al rancho, el rancho, y por pasillos
 * Dry Reef (este), Indigo Quarry (oeste) y Ancient Ruins (norte). Todo lo demas es montana.
 */
static int mountDist(int x, int z)
{
    int dPlay = maxi(abs(x) - PLAY_X, abs(z - PLAY_ZC) - PLAY_ZH);
    int dMoss = rectD(x, z, -34, 34, -28, 6);               /* Moss Blanket, la pradera central */
    int dPass = rectD(x, z, -7, 7, 6, 36);                  /* camino al rancho */
    int dRanch = rectD(x, z, -(RANCH_HX + 3), RANCH_HX + 3, RANCH_Z0 - 3, RANCH_Z1 + 3);
    int dE = mini(rectD(x, z, 34, 52, -24, -12), rectD(x, z, 52, 82, -42, -2));      /* Dry Reef */
    int dW = mini(rectD(x, z, -52, -34, -24, -12), rectD(x, z, -82, -52, -42, -2));  /* Indigo Quarry */
    int dN = mini(rectD(x, z, -7, 7, -42, -28), rectD(x, z, -22, 22, -72, -42));     /* Ancient Ruins */
    int dOpen = mini(dMoss, mini(dPass, mini(dRanch, mini(dE, mini(dW, dN)))));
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
#define Z_MOSS    0
#define Z_RANCH   1
#define Z_REEF    2
#define Z_QUARRY  3
#define Z_RUINS   4
static int zoneAt(int x, int z)
{
    if (abs(x) <= RANCH_HX + 2 && z >= RANCH_Z0 - 2 && z <= RANCH_Z1 + 2) return Z_RANCH;
    if (x > 40)  return Z_REEF;
    if (x < -40) return Z_QUARRY;
    if (z < -34) return Z_RUINS;
    return Z_MOSS;
}

/* Pasillos entre zonas: ahi no se ponen arboles ni rocas para no taparlos */
static int inPassage(f32 x, f32 z)
{
    return (x > I2F(-9) && x < I2F(9) && z > I2F(2) && z < I2F(38)) ||
           (x > I2F(30) && x < I2F(56) && z > I2F(-27) && z < I2F(-9)) ||
           (x < I2F(-30) && x > I2F(-56) && z > I2F(-27) && z < I2F(-9)) ||
           (x > I2F(-9) && x < I2F(9) && z > I2F(-46) && z < I2F(-25));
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
    const f32 hx = I2F(RANCH_HX);
    const f32 z0 = I2F(RANCH_Z0);
    const f32 z1 = I2F(RANCH_Z1);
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
            int nBush = ((h >> 6) % 5 == 0) ? 1 : 0;
            int nVeg  = ((h >> 9) % 4 == 0) ? 1 : 0;
            int cx0 = a * 16 + 8, cz0 = b * 16 + 8;
            int total;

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

                if (x > I2F(100) || x < -I2F(100) || z > I2F(100) || z < -I2F(100)) continue;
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
                    if (isTree && zoneAt(F2I(x), F2I(z)) >= Z_REEF) {
                        if (zoneAt(F2I(x), F2I(z)) == Z_RUINS) o->kind = OBJ_PILLAR;   /* ruinas: columnas */
                        else { numObjs--; continue; }                                   /* arrecife y cantera: sin arboles */
                    }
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

/* Guarda un objeto en la mochila. Devuelve 1 si cupo. */
static int storeItem(int kind)
{
    int slot = findSlot(kind);
    if (slot < 0) return 0;
    if (slots[slot].count == 0) slots[slot].item = kind;
    slots[slot].count++;
    hudDirty = 1;
    return 1;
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

    lightK = NIGHT_LIGHT + (32 - NIGHT_LIGHT) * t / 32;
    skyR = 1  + (14 - 1)  * t / 32;
    skyG = 2  + (24 - 2)  * t / 32;
    skyB = 7  + (31 - 7)  * t / 32;
    warm = (t * (32 - t)) >> 3;                                   /* 0..32, maximo a media luz */
    skyR += ((28 - skyR) * warm) >> 6;
    skyG += ((14 - skyG) * warm) >> 6;
    skyB += ((8  - skyB) * warm) >> 6;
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
            iprintf("\x1b[%d;1H%c[%d] %-13s %2d/%d", row, (i == selSlot) ? '>' : ' ',
                    i + 1, itemName[slots[i].item], slots[i].count, STACK_MAX);
        else
            iprintf("\x1b[%d;1H%c[%d] ----", row, (i == selSlot) ? '>' : ' ', i + 1);
    }
    iprintf("\x1b[14;1H%s", BOX_LINE);
    iprintf("\x1b[15;1H%s", BOX_TEXT);
    iprintf("\x1b[16;1H%s", BOX_LINE);
    if (nearSilo >= 0) {                                 /* panel del silo */
        iprintf("\x1b[17;2HSILO  SELECT: elegir  R: sacar");
        for (i = 0; i < SILO_KINDS; i++)
            iprintf("\x1b[%d;1H%c%-13s %2d/%d", 18 + i, (i == siloSel) ? '>' : ' ',
                    itemName[ITEM_FOOD0 + i], siloAmt[nearSilo][i], SILO_MAX);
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
        iprintf("\x1b[22;2HMercado: Ro$%d Az$%d Na$%d", price[0], price[1], price[2]);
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
    if (!IS_FOOD(it->kind) || it->sucked || it->y > DEP_TOP) return;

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
        pushOutObstacles(&it->x, &it->z, ITEM_R, it->y, 0);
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
}

static int countWild(void)
{
    int i, n = 0;
    for (i = 0; i < MAX_SLIMES; i++)
        if (slimes[i].active && !inRanchM(slimes[i].x, slimes[i].z, 0)) n++;
    return n;
}

/* Un slime silvestre aparece lejos del jugador, fuera del rancho y en terreno suave */
/* Que slimes viven en cada zona (Rosa 0, Azul 1, Naranja 2) */
static const int zoneSlime[5][2] = { {0, 1}, {0, 0}, {2, 0}, {1, 2}, {1, 2} };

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

            if (x > I2F(90) || x < -I2F(90) || z > I2F(90) || z < -I2F(90)) continue;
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
        pushOutObstacles(&s->x, &s->z, SLIME_R, s->y, s->thrown ? 0 : OB_WALKER);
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
        ay = terrainY(s->x, s->z) + s->y;
        rem = stepToward(&s->x, &ay, &s->z, nx, ty, nz);
        s->y = ay - terrainY(s->x, s->z);
        if (s->y < 0) s->y = 0;
        s->vx = s->vy = s->vz = 0;
        s->thrown = 0;
        s->sucked = 1;

        if (rem <= NOZ_CAPTURE) {
            if (storeItem(ITEM_SLIME0 + s->type)) {
                s->active = 0;           /* cupo: se guarda en la mochila */
                s->sucked = 0;
                nozAbsorb = ABSORB_FRAMES;
            } else {
                /* no cabe: choca contigo y sale rebotando */
                bumpAway(s->x, s->z, px, pz, fx, fz, &s->vx, &s->vz);
                s->vy = BUMP_VY;
                s->thrown = 1;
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
            s->hunger = 0;                     /* sale sin hambre: no se puede farmear guardando slimes */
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

/* Puerta de madera (dos postes y un dintel) */
static void drawGate(void)
{
    f32 gz = I2F(RANCH_Z0);
    if (culled(0, gz, 4)) return;
    fogFor(0, gz);

    glPushMatrix();
    glTranslatef32(0, 0, gz);

    glPushMatrix();
    glTranslatef32(I2F(-GATE_HALF) - floattof32(0.2), 0, 0);
    drawBox(floattov16(0.2), floattov16(2.4), floattov16(0.2), 14, 9, 4);
    glPopMatrix(1);

    glPushMatrix();
    glTranslatef32(I2F(GATE_HALF) + floattof32(0.2), 0, 0);
    drawBox(floattov16(0.2), floattov16(2.4), floattov16(0.2), 14, 9, 4);
    glPopMatrix(1);

    glPushMatrix();
    glTranslatef32(0, floattof32(2.4), 0);
    drawBox(floattov16(2.4), floattov16(0.3), floattov16(0.18), 18, 12, 6);
    glPopMatrix(1);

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

/* Un tramo de cerca (dos travesanos). along = 1: a lo largo de x; 0: a lo largo de z */
static void drawFenceRunC(int cx, int cz, int half, int along, int r, int g, int b)
{
    f32 fx = I2F(cx), fz = I2F(cz);
    f32 nxp = fx, nzp = fz;                         /* punto del tramo mas cercano al jugador */
    v16 hx, hz;

    if (along) nxp = (gpx < I2F(cx - half)) ? I2F(cx - half) : ((gpx > I2F(cx + half)) ? I2F(cx + half) : gpx);
    else       nzp = (gpz < I2F(cz - half)) ? I2F(cz - half) : ((gpz > I2F(cz + half)) ? I2F(cz + half) : gpz);

    if (culled(nxp, nzp, 3) && culled(fx, fz, half)) return;
    fogFor(nxp, nzp);

    hx = along ? (v16)I2F(half) : floattov16(0.07);
    hz = along ? floattov16(0.07) : (v16)I2F(half);

    glPushMatrix();
    glTranslatef32(fx, floattof32(0.3), fz);
    drawBox(hx, floattov16(0.16), hz, r, g, b);
    glTranslatef32(0, floattof32(0.5), 0);
    drawBox(hx, floattov16(0.16), hz, r, g, b);
    glPopMatrix(1);

    /* poste en cada punta */
    glPushMatrix();
    if (along) glTranslatef32(fx - I2F(half), 0, fz);
    else       glTranslatef32(fx, 0, fz - I2F(half));
    drawBox(floattov16(0.1), floattov16(1.1), floattov16(0.1), SH(r, 80), SH(g, 80), SH(b, 80));
    glPopMatrix(1);
}

static void drawFenceRun(int cx, int cz, int half, int along)
{
    drawFenceRunC(cx, cz, half, along, 18, 12, 6);
}

/* Cerca baja alrededor del rancho (v16 llega solo a +-8, por eso en tramos de 12) */
static void drawFence(void)
{
    int k;
    for (k = 0; k < 4; k++) {
        int z = RANCH_Z0 + 6 + 12 * k;
        drawFenceRun(-RANCH_HX, z, 6, 0);
        drawFenceRun( RANCH_HX, z, 6, 0);
    }
    for (k = 0; k < 5; k++) {
        int x = -RANCH_HX + 6 + 12 * k;
        drawFenceRun(x, RANCH_Z1, 6, 1);
    }
    /* lado norte, con la puerta en medio */
    drawFenceRun(-24, RANCH_Z0, 6, 1);   /* de -30 a -18 */
    drawFenceRun(-12, RANCH_Z0, 6, 1);   /* de -18 a -6 */
    drawFenceRun(-4,  RANCH_Z0, 2, 1);   /* de -6 a -2 */
    drawFenceRun(4,   RANCH_Z0, 2, 1);   /* de 2 a 6 */
    drawFenceRun(12,  RANCH_Z0, 6, 1);
    drawFenceRun(24,  RANCH_Z0, 6, 1);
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

/* Dibuja todo un cuadro en 3D (primera persona) */
static void renderScene(f32 px, f32 py, f32 pz, int yaw, int pitch, int vac)
{
    int i;

    glPolyFmt(POLY_ALPHA(31) | POLY_CULL_NONE | POLY_ID(1));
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
    drawFence();
    drawGate();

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
    glEnable(GL_ANTIALIAS);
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
