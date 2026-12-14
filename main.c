/*
 * SLIME RANCH DS - prototipo 3D en PRIMERA PERSONA (version 71)
 *
 *  v71: sonido nuevo al volverse largo: sfx_largo.pcm (campanitas que suben con brillo; herramientas/sonidos_v71.py).
 *
 *  v70: los slimes se comen los plorts aunque esten llenos (y el plort no les quita el hambre).
 *  El amalgama saca un tentaculo: atrapa al slime que tiene cerca y lo jala para comerselo;
 *  y grune (voz grave propia) de vez en cuando.
 *
 *  v69: los menus de compra (parcela, mejoras de corral/huerto y taller) se manejan con botones
 *  como la Slimepedia: Arriba/Abajo elige, A compra, B sale; la camara no se mueve mientras.
 *
 *  v68: HUERTOS en toda la parcela: las verduras son 16 matas en 4 surcos y las frutas un arbol
 *  grande con 16 frutas en la copa (se cosecha la pieza de enfrente; con Tierra nutritiva cada una
 *  da 2). El depositador ahora es una boquilla azul como las otras, con pantallita. Afuera, la
 *  comida silvestre se cae sola (y un slime con hambre sacude el arbusto o escarba la verdura) y los
 *  silvestres ponen cara feliz aunque tengan hambre. La SD se intenta 5 veces al arrancar y, si
 *  la carpeta de trabajo no tiene lo del juego, se busca la carpeta del .nds.
 *
 *  v67: el boton de pausa va debajo del boton MAPA y el menu de pausa sale en la pantalla de ARRIBA
 *  (texto en el BG1 del motor principal, VRAM F, encima del 3D congelado y oscurecido).
 *
 *  v66: PAUSA (boton II arriba a la derecha de la pantalla de abajo): todo se congela; desde ahi
 *  se puede volver al menu principal. En la casa, la Slimepedia se cambio por el CORREO (buzon
 *  para las cartas de otros rancheros, todavia vacio). Modo tester: Slimepedia completa.
 *
 *  v65: SLIMEPEDIA. Un libro con una entrada por slime, comida, recurso y zona (se desbloquean
 *  al verlos de cerca) y 14 notas de Lupe, la ranchera de antes, dentro de las capsulas.
 *  Se abre con SELECT lejos de todo, con el boton del MAPA o en la casa. Se guarda en la partida.
 *
 *  v36: elegir otra opcion en un menu ya no traba: solo se redibujan las filas de la
 *  opcion que se deja y la que se elige (uiDyn), no el menu entero. Igual la barra de energia.
 *
 *  v35: plantilla de "menu de lista" (ListMenu, lmDraw, lmHit) para hacer menus nuevos
 *  rapido; los menus de construir y de mejoras ya la usan (se ven igual que antes).
 *
 *  v34: la pantalla de abajo ya no da tirones ni parpadea: el dibujo y el texto se preparan
 *  en la memoria durante el cuadro y se copian a la pantalla justo al empezar el VBlank,
 *  solo las filas que cambiaron. Si solo cambia texto (p. ej. al disparar), no se redibuja nada.
 *
 *  v33: el menu de inicio muestra un rincon de la pradera al azar, con slimes saltando y la
 *  camara meciendose despacio (sin aspiradora ni mira). Cada 25 s cambia de rincon.
 *
 *  v32: la pantalla de abajo tiene decorado: paneles, tarjetas, iconos, barra de energia,
 *  logo y texto de colores. Debajo del texto hay un dibujo (BG3 de 8 bits). Tres estilos
 *  (Madera, Slime, Vacaspirante) que se cambian en la casa y se guardan en slimeranch.cfg.
 *
 *  v31: los objetos (comida, plorts, gallinas) tampoco salen del corral ni del gallinero: la barrera los deja
 *  entrar disparados pero no salir; para sacarlos hay que llevarlos en la mochila.
 *  Los plorts nacen siempre dentro del corral. Salto mas contundente (sfx_salto_jugador).
 *
 *  v30: sonido de verdad. Efectos y musica salen de archivos .pcm en la carpeta
 *  slimeranch_audio de la SD (16 bits, mono, 16384 Hz; se hacen con herramientas/audio2ds.py).
 *  Los efectos se cargan a la memoria; la musica se va leyendo de la SD poco a poco.
 *  Si falta un archivo, ese sonido usa el chip como en v29 (o no suena, si es musica).
 *
 *  v29: efectos de sonido provisionales hechos con el chip de sonido de la DS
 *  (ondas cuadradas y ruido, sin archivos). Se cambiaran por WAV con maxmod.
 *
 *  v28: los slimes rebotan en las montanas (antes desaparecian), lo que disparas sale
 *  de la boquilla (misma trayectoria) y los largos son mas grandes.
 *
 *  v27: la aspiradora es el modelo 3D de Emi (vacaspirante, convertido con herramientas/obj2ds.py)
 *  y los slimes tienen la parte de abajo redonda.
 *
 *  v26: la casa choca en toda su forma (antes las esquinas se podian atravesar)
 *  y el largo pegado a la boquilla se ve de su tamano real: tapa la vista.
 *
 *  v25: slimes LARGOS (mezclas). Un slime puro que se come el plort de OTRO tipo
 *  se convierte en largo de los dos tipos (al otro no le pasa nada). Come lo de los dos, da 1 plort de cada tipo
 *  (4 si come la favorita de alguno: 2 de cada uno), es mas grande y salta alto.
 *  No cabe en la mochila: la aspiradora lo deja pegado a la boquilla y se suelta disparando.
 *  La barrera del corral es de un solo sentido: lo disparado entra pero no sale.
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
 *   Parcelas (solo en el rancho): dispara una fruta o una verdura sobre la tierra
 *   oscura para plantarla. Cuando crece, aspira para cosechar.
 *   En la pradera hay arbustos de frutas y verduras silvestres (cada zona tiene las suyas).
 *   Lo que esta dentro del rancho se queda ahi; lo que sueltes lejos, fuera
 *   del rancho, desaparece cuando te alejas mucho.
 *
 * Pantalla superior: juego en 3D. Pantalla inferior: mochila y dinero.
 *
 * Requiere devkitPro + libnds (paquete nds-dev).
 */

#include <nds.h>
#include <fat.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdarg.h>
#include <malloc.h>                    /* memalign */
#include <sys/stat.h>                  /* v68: buscar la carpeta del juego */
#include <dirent.h>
#include <unistd.h>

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

#define RANCH_MAX     80                    /* slimes que caben en el rancho (v37: 48; v60: 64; v76: 80 = 10 de cada tipo) */
#define OLD_MAX_SLIMES 76                   /* v76: los guardados de v60-v75 traian 64 + 8 + 4 lugares */
#define SAVE_SLIMES1  60                    /* v60: los guardados de antes traian 48 + 8 + 4 lugares */
#define MAX_WILD      8                     /* slimes silvestres a la vez (siempre tienen su lugar) */
#define MAX_SLIMES    (RANCH_MAX + MAX_WILD + 4)   /* +4 de margen: los que sueltas fuera del rancho */
#define MAX_ITEMS     64                    /* comida y plorts sueltos en el mundo */
#define MAX_HENS      5                     /* gallinas silvestres a la vez */
#define MAX_OBJS      340                   /* arboles y rocas cargados */
#define NUM_PLOTS     15                    /* parcelas del rancho: 8 de siempre + 3 de La Canada (v49) + 4 de El Mirador (v72) */
#define BASE_PLOTS    8                     /* las que hay desde el principio */
#define SPOTS_PER     1                     /* un huerto = una sola planta */
#define NUM_SPOTS     (NUM_PLOTS * SPOTS_PER)
#define FIRST_WILD    NUM_SPOTS             /* de aqui en adelante: plantas silvestres */
#define MAX_PLANTS    (NUM_SPOTS + 20)
#define NUM_SLOTS     4
#define STACK_MAX     (20 + upLevel[PU_PACK] * 10)     /* v56: la mochila crece con las mejoras */
#define NUM_TYPES     8                     /* tipos de slime (y de plort) */
#define T_HADA        6                     /* slime nocturno: se desvanece de dia */
#define T_AGUA        7                     /* v76: Slime de Agua: no come, filtra agua y suelta plorts solo */
#define AGUA_PLORT_T  (4 * 3600)            /* v76: un plort cada 4 horas del juego (4 min) mientras este mojado */
#define AGUA_HOME_R   I2F(40)               /* v76: busca su estanque o su poza hasta esta distancia */
#define AGUA_ALPHA    22                    /* v77: que tan transparente es el Slime de Agua (31 = nada) */
#define POND_IN       4                     /* v76: el agua del estanque mide 8 x 8 */
#define HADA_DAY_T    10                    /* skyT desde el que cuenta como de dia */
#define HADA_FADE     1800                  /* 30 s a la luz del dia y se desvanece */
#define NUM_FOODS     9                     /* comidas distintas: frutas, verduras y carnes */
/* indices de comida */
#define F_BAYA        0
#define F_RAIZ        1
#define F_GALLINA     2
#define F_MORA        3
#define F_NARANJA     4
#define F_LUNA        5
#define F_CALABAZA    6
#define F_PEPINO      7
#define F_PAVO        8
#define F_GALLO       F_PAVO               /* v42: el pavo se cambio por el gallo (mismo lugar) */
/* categorias: cada slime solo come una (la Fresa, todas) */
#define FC_FRUIT      0
#define FC_VEG        1
#define FC_MEAT       2

/* Identificadores de objeto (lo que cabe en la mochila) */
#define ITEM_SLIME0   0                                 /* 0..2 slimes */
#define ITEM_FOOD0    (ITEM_SLIME0 + NUM_TYPES)         /* 3..4 comidas */
#define ITEM_PLORT0   (ITEM_FOOD0 + NUM_FOODS)          /* 5..7 plorts */
/* v56: recursos. Se aspiran de las vetas de cada zona y se llevan al taller (mejoras del jugador) */
#define NUM_RES       6
#define R_PIEDRA      0                     /* Cantera Anil: piedras de colores */
#define R_RESINA      1                     /* Denso Verde */
#define R_CRISTAL     2                     /* la cueva (todavia no existe) */
#define R_CONCHA      3                     /* La Playa */
#define R_CORAL       4                     /* La Playa, junto al agua */
#define R_PIEZA       5                     /* Las Ruinas: piezas antiguas */
#define ITEM_RES0     (ITEM_PLORT0 + NUM_TYPES)
#define ITEM_WATER    (ITEM_RES0 + NUM_RES)  /* v57: agua del tanque (se aspira de lagos y rios) */
#define NUM_ITEMS     (ITEM_WATER + 1)
#define IS_SLIME(k)   ((k) < ITEM_FOOD0)
#define IS_FOOD(k)    ((k) >= ITEM_FOOD0 && (k) < ITEM_PLORT0)
#define IS_PLORT(k)   ((k) >= ITEM_PLORT0 && (k) < ITEM_RES0)
#define IS_RES(k)     ((k) >= ITEM_RES0 && (k) < ITEM_WATER)
#define IS_WATER(k)   ((k) == ITEM_WATER)
static const unsigned char resCol[NUM_RES][3] = {
    { 22, 10, 30 }, { 31, 19,  3 }, { 12, 29, 31 }, { 31, 25, 21 }, { 31, 10,  9 }, { 27, 23,  8 }
};
static const unsigned char foodCat[NUM_FOODS] = { FC_FRUIT, FC_VEG, FC_MEAT, FC_FRUIT, FC_FRUIT, FC_FRUIT, FC_VEG, FC_VEG, FC_MEAT };
#define FOOD_IS_FRUIT(f)  (foodCat[f] == FC_FRUIT)
#define FOOD_IS_MEAT(f)   (foodCat[f] == FC_MEAT)
#define ITEM_IS_MEAT(k)   ((k) >= ITEM_FOOD0 && (k) < ITEM_PLORT0 && FOOD_IS_MEAT((k) - ITEM_FOOD0))
/* colores de cada comida (r,g,b 0..31) */
static const unsigned char foodCol[NUM_FOODS][3] = {
    { 28,  5,  9 }, { 20,  8, 24 }, { 29, 28, 25 },
    {  6,  6, 24 }, { 31, 13,  1 }, { 22, 26, 31 },
    { 28, 19,  2 }, {  6, 21,  8 }, { 17, 10,  5 }
};

/* Mundo: una rejilla de alturas de 57 x 57 puntos, uno cada 4 unidades */
#define WORLD_HALF    160                   /* el mundo va de -160 a +160 */
#define CELL          4
#define GRID_N        81
#define GRID_OFF      40
#define PLAY_X        140                   /* zona jugable: las montanas empiezan fuera */
#define PLAY_ZC       -26
#define PLAY_ZH       150
#define LIMIT         154                   /* tope para el jugador y los objetos */

/* Rancho: rectangulo x de -50 a 52, z de 32 a 118. Se entra por la puerta (x = 0, z = 32) al pasto, con 6 parcelas.
 * Al fondo (z > 88) hay una terraza alta con la casa, la tienda y 2 parcelas.
 * Entre los dos hay un escalon: infranqueable a la izquierda, una escalera (rampa) a la derecha. */
#define RANCH_X0      (-50)
#define RANCH_X1      52
#define RANCH_Z0      32
#define RANCH_Z1      118
/* v49: ampliaciones del rancho. La Canada: un valle al este, se entra por un paso desde el pasto.
 * El terreno siempre esta abierto; mientras no la compras, un porton cierra el paso. */
#define CAN_X0        74
#define CAN_X1        106
#define CAN_Z0        48
#define CAN_Z1        88
#define CAN_GZ0       64                    /* el paso: de z 64 a 72, de x 52 a 74 */
#define CAN_GZ1       72
#define CAN_PRICE     2000
#define CAN_SIGN_X    I2F(51)               /* el letrero, dentro del rancho junto al porton */
#define CAN_SIGN_Z    I2F(61)
#define EXP_CANADA    1                     /* bits de expOpen */
/* v72: la salida de La Canada al Denso Verde (al este, cerrada hasta comprar La Canada) */
#define CEX_Z0        76
#define CEX_Z1        84
#define CEX_X1        132                   /* hasta donde llega el pasillo entre las montanas */
/* v72: EL MIRADOR. Una ampliacion al oeste, entre el rancho y el mar: 4 parcelas y una loma alta
 * con un mirador de madera. Desde arriba se ve todo el mapa. Tiene su salida a La Playa. */
#define MIR_X0        (-98)
#define MIR_X1        (-68)
#define MIR_Z0        50
#define MIR_Z1        112
#define MIR_GZ0       64                    /* el paso desde el rancho: de z 64 a 72, de x -68 a -50 */
#define MIR_GZ1       72
#define MEX_Z0        64                    /* la salida a La Playa (en linea con el paso) */
#define MEX_Z1        72
#define MEX_X0        (-112)                /* hasta donde llega el pasillo hacia la arena */
#define MIR_PRICE     5000
#define MIR_SIGN_X    I2F(-49)              /* el letrero, dentro del rancho junto al porton */
#define MIR_SIGN_Z    I2F(61)
#define MIR_HILL_H    6                     /* la loma: arriba plana, con una rampa al este */
#define MIR_HILL_Z0   96
#define MIR_HILL_Z1   108
#define MIR_TOP_X1    (-88)                 /* la parte plana va de x -101 a -88 */
#define MIR_RAMP_X1   (-68)                 /* la rampa baja hasta x -68 */
#define MIR_LOOK_X    (-95)                 /* el mirador de madera */
#define MIR_LOOK_Z    102
#define EXP_MIRADOR   2
#define EXP_ALL       (EXP_CANADA | EXP_MIRADOR)
static int expOpen = 0;                     /* ampliaciones compradas (se guarda) */
#define TERRACE_H     I2F(4)                /* altura de la terraza sobre el pasto */
#define GATE_HALF     7                     /* ancho del paso entre las montanas */
#define EXIT_X        (-8)                  /* v83: la salida a las praderas (antes en x 0): mas a la izquierda, como el original */
#define WALL_M        3                     /* el muro invisible esta al pie de la montana */
#define FENCE_T       floattof32(0.35)      /* medio grosor de la cerca */
#define FENCE_H       floattof32(1.15)      /* lo bajo que vuela algo para chocar con ella */

/* Rancho: mercado, casa y parcelas */
/* v82: DISPOSICION COMO EL ORIGINAL (dibujo de Emi 2026-12-13): la casa en medio de la terraza del sur
 * con una escalera enfrente; el mercado a un lado de la casa (oeste); las mejoras al pie de la escalera;
 * arriba (norte) 2 parcelas al oeste y 4 al este; 2 parcelas en la terraza al este de la casa. */
#define MKT_X         I2F(-38)               /* v85: un poco mas cerca de la casa (v83: -44 pegadito a la pared) */
#define MKT_Z         I2F(103)
#define MKT_R         floattof32(0.8)               /* v43b: el mercado es mas chico (a la altura de la boquilla) */
#define HOUSE_X       I2F(-10)               /* v83: mas a la izquierda, como el dibujo de Emi (v82: 2; antes 15) */
#define HOUSE_Z       I2F(106)               /* v48: mas atras, lejos del borde de la subida */
#define HOUSE_R       floattof32(5.1)
#define HOUSE_HX      floattof32(5.8)       /* v47: caja que cubre la cupula (para no poner pasto adentro) */
#define HOUSE_HZ      floattof32(5.8)
/* v56: el taller (mejoras del jugador). v57: a la derecha de la casa (del lado contrario al mercado),
 * como una consola de alta tecnologia con los colores del mercado. Mira al sur (-z). */
#define TALLER_X      floattof32(1.5)        /* v82: al pie de la escalera, a su lado (v83: con la escalera en x -10) */
#define TALLER_Z      I2F(80)
#define TPOD_X        (TALLER_X + floattof32(1.55))    /* la boquilla del deposito de recursos */
#define TPOD_Z        TALLER_Z
#define RES_MAX       999
#define TALLER_MID  (NUM_PLOTS * 2)                        /* su boquilla compite por el modelo completo como las maquinas */
#define MF_GARDEN0  (TALLER_MID + 1)                       /* depositador del huerto de la parcela i: MF_GARDEN0 + i */
#define MF_IDS      (MF_GARDEN0 + NUM_PLOTS)
static unsigned char machState[MF_IDS];                   /* v79: 0 = no esta cerca; cerca: 2 = completa, si no 1 = simple (a menos de MACH_SIMPLE) o 3 = de lejos */
/* v85: el mercado gira 55 grados hacia +x: mira a la escalera, por donde llegas a vender (Emi) */
#define MKT_SIN       floattof32(0.819)           /* sin 55 */
#define MKT_COS       floattof32(0.574)           /* cos 55 */
#define SELL_X        (MKT_X + mulf32(MKT_SIN, floattof32(0.6)))   /* anillo verde de venta: en la cara de enfrente */
#define SELL_Z        (MKT_Z - mulf32(MKT_COS, floattof32(0.6)))
#define MKT_ROT       ((ANG(270) - ANG(55)) & 0x7FFF)   /* v73: el modelo mira hacia -x; 270 = hacia -z; v85: -55 = hacia la escalera */
/* v73: la subida a la casa: camino de piedra, pasto con flores y un pozo */
#define PATH_X        EXIT_X                      /* el camino de tierra de la salida a la escalera */
#define STAIR_X0      (-16)                       /* v82: la escalera a la casa: solo de x -16 a -4 (v83; el resto es escalon) */
#define STAIR_X1      (-4)
#define STAIR_N       8                           /* v83: escalones de madera (cada uno 1.5 de fondo y 0.5 de alto) */
#define TERRACE_DECO  0                           /* v83: 0 = sin pozo, arbol, banca, cajas ni jardineras (Emi los quito) */
#define IN_STAIR(x)   ((x) >= STAIR_X0 && (x) <= STAIR_X1)
#define WELL_X        I2F(-38)                    /* v82: al oeste, junto al mercado (antes 38) */
#define WELL_Z        I2F(112)
#define WELL_R        floattof32(1.25)
/* v74: decoracion de la parte alta, a la derecha del mercado. Es provisional: ese lado se guarda
 * para el lugar de intercambios (con los rancheros), y entonces se acomoda o se quita. */
#define DECO_TREE_X   (-46)                       /* arbol de sombra (v82: al oeste) */
#define DECO_TREE_Z   114
#define BENCH_X       I2F(-45)                     /* banca bajo el arbol, mirando hacia la subida */
#define BENCH_Z       I2F(110)
#define CRATE_X       I2F(-28)                     /* cajas y barril junto al mercado */
#define CRATE_Z       I2F(104)
#define SELL_R        floattof32(0.95)
#define SELL_Y0       floattof32(0.35)
#define SELL_Y1       floattof32(1.9)
#define SPOT_HALF     floattof32(2.0)       /* medio ancho del cuadro de siembra */
#define PAD_HALF      6                     /* la parcela mide 12 x 12 (3 x 3 celdas del terreno) */
#define BTN_DZ        floattof32(5.8)       /* el boton esta al norte de la parcela (v85: o al sur, ver plotFl) */
/* v85: hacia donde mira cada parcela (boton, alimentador y recolector). Las 6 del pasto miran al sur,
 * hacia la casa y donde empiezas (pedido de Emi); las demas al norte como antes. 1 = norte, -1 = sur.
 * Lo que este del lado del frente se calcula como cz - plotFl(p) * distancia (girado 180 grados). */
static int plotFl(int p) { return p <= 5 ? -1 : 1; }
#define BTN_R         floattof32(3.5)       /* distancia para poder activarlo */

/* Parcelas: que hay construido */
#define PLOT_EMPTY    0
#define PLOT_CORRAL   1
#define PLOT_GARDEN   2
#define PLOT_SILO     3
#define PLOT_COOP     4
#define PLOT_POND     5                     /* v76: estanque (para los Slimes de Agua) */
#define NUM_BUILDS    5
#define START_MONEY   250

/* Cultivos */
#define GARDEN_GROW   (2 * HOUR_FRAMES)     /* v60: recien sembrado tarda 2 horas del juego (con irrigador 1) en dar la primera cosecha */
#define GARDEN_REGROW 1200                  /* (ya no se usa para rebrotar: v60 se llena completo cada manana) */
#define GARDEN_CAP    10                    /* v60: cosecha de cada dia (con Tierra nutritiva: el doble). Antes 5 */
#define GARDEN_SPOTS  16                    /* v68: el huerto ocupa toda la parcela: 16 matas (4 x 4) o 16 frutas en el arbol */
#define GTREE_SC      floattof32(1.8)       /* v68: el arbol del huerto, tan grande como los de afuera */
#define GROW_PLOT     1200                  /* cuadros que tarda en crecer una parcela */
#define BERRY_MAX     3
/* v75: la fruta silvestre cuelga de los arboles en las zonas que tienen (Llanuras, Denso Verde y palmeras de La Playa).
 * En la Cantera y Las Ruinas no hay arboles: ahi sigue en arbustos. Una planta "de arbol" tiene plot = PLANT_TREE. */
#define PLANT_TREE    (-2)
#define TREE_FRUITS   6
#define TREE_VAR      0x880                 /* arbol redondo (tipo 2) de tamano medio */
#define FRUIT_MAX(p)  ((p)->plot == PLANT_TREE ? TREE_FRUITS : BERRY_MAX)
#define BERRY_REGROW  600
#define WILD_REGROW   2400
#define HARV_R        I2F(4)                /* alcance para cosechar */
#define HARVEST_CD    14

#define PLAYER_SPEED  floattof32(0.12)
#define SPRINT_SPEED  floattof32(0.20)       /* corriendo */
#define ENERGY_BASE   900
#define ENERGY_MAX    (ENERGY_BASE + upLevel[PU_ENERGY] * 300)   /* v56: mejora de energia */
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
/* multiplicador de salto de cada tipo (4096 = normal); los saltarines futuros usan mas */
#define HOP_SPEED     floattof32(0.07)

/* Aspiradora */
#define VAC_RANGE     I2F(5)
#define VAC_CONE      floattof32(0.6)       /* coseno del semi-angulo (~53 grados) */
#define VAC_PULL      floattof32(0.16)      /* velocidad de succion hacia la boquilla */
#define NOZ_X         floattof32(0.34)      /* punta de la boquilla, en espacio de camara (aspiradora grande, como en la referencia) */
#define NOZ_Y         floattof32(-0.34)
#define NOZ_Z         floattof32(-1.70)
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
#define HUNGER_AGIT   4500                  /* 75%: con tanta hambre se agitan */
#define HUNGER_TICK   11                    /* v60: el hambre sube 1 cada 11 cuadros: les vuelve a dar hambre a las ~6 horas del juego */

/* Carga y descarga del mundo */
#define CHUNK_SHIFT   16                    /* trozos de 16 x 16 unidades */
#define CHUNK_R       2                     /* se cargan 5 x 5 trozos alrededor del jugador */
#define ACTIVE_R      64                    /* mas lejos, lo del rancho se congela */
#define DESPAWN_R     46                    /* mas lejos, lo de afuera desaparece */
#define DRAW_R        32                    /* distancia maxima de dibujo */
#define FOG_D0SQ      441                   /* v82: la niebla empieza a 21 unidades (antes 18): menos deslavado */
#define FOG_D1SQ      1156                  /* y es total a 34 */

#define CAM_TURN      260
#define CAM_PITCH     140                   /* mirar arriba/abajo */
#define PITCH_LIM     ANG(55)

/* Zona tactil de los slots: cada uno ocupa 16 px de alto, desde y = 40 */
#define TOUCH_Y0      44                    /* la tarjeta del slot 1 (fila 6) */
#define TOUCH_H       16

/* Marco del boton de disparo en la pantalla inferior (30 caracteres) */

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
    int fade;        /* cuadros de dia que lleva (solo las Hadas) */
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
    int thrown;      /* 1 si lo disparaste: vuela sobre las barreras hasta que se detiene */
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
#define OBJ_VEIN 3                   /* v56: veta de recursos (var: bits 0..2 recurso, 8.. clave del trozo) */
#define VEIN_RES(o)    ((o)->var & 7)
#define VEIN_KEY(o)    ((o)->var >> 8)
typedef struct {
    f32 x, z, gy, r;
    int kind;
    int var;
} Obj;

/* Planta: parcela del rancho (plot >= 0) o arbusto/verdura silvestre (plot = -1) */
typedef struct {
    int active;
    f32 x, z, gy;
    int food;        /* indice de comida (F_*): fruta = arbusto, verdura = planta con raiz */
    int stage;       /* 0 vacia, 1 creciendo, 2 lista */
    int count;       /* bayas disponibles */
    int timer;
    int plot;
} Plant;

static Slime slimes[MAX_SLIMES];
/* v61: solo para verse (no se guardan): susto, aplastado al caer, encogido al soltar plort, mirarte */
static unsigned char scaredT[MAX_SLIMES], landT[MAX_SLIMES], wasAir[MAX_SLIMES], plortPop[MAX_SLIMES], lookOn[MAX_SLIMES];
static unsigned short faceYaw[MAX_SLIMES];
static Item  items[MAX_ITEMS];
static Slot  slots[NUM_SLOTS];
static Obj   objs[MAX_OBJS];
static int   numObjs = 0;
static Plant plants[MAX_PLANTS];
static int coopStock[NUM_PLOTS];                       /* v60: gallinas esperando en el nido del gallinero */

/* v63: GORDOS. Un slime gigante en cada zona lejana: le disparas su comida, se infla y al llenarse
 * revienta en plorts y recursos. Donde estaba queda un teletransportador de ida y vuelta al rancho.
 * En el rancho hay 3 plataformas apagadas que se encienden con cada Gordo. */
#define NUM_GORDOS    3
typedef struct {
    short x, z;            /* donde vive (claro sin arboles, plano) */
    unsigned char type;    /* tipo de slime */
    unsigned char need;    /* comida para llenarse (la favorita cuenta 2) */
    unsigned char res;     /* recurso que suelta al reventar */
    unsigned char zone;
    short padX, padZ;      /* su plataforma en el rancho */
    const char *what;      /* lo que come, para el aviso */
} GordoDef;
static const GordoDef gordoDef[NUM_GORDOS] = {
    { 108,  -39, 2, 30, R_RESINA, 2 /*Z_MOSS*/,  6, 74, "verduras" },     /* Ambar, Denso Verde */
    { -58, -114, 3, 20, R_PIEDRA, 3 /*Z_QUARRY*/, 12, 74, "carne" },        /* Lava, Cantera Anil */
    {  96, -136, 5, 40, R_PIEZA,  4 /*Z_RUINS*/, 18, 74, "frutas" },       /* Antiguo, Las Ruinas */
};
#define GORDO_SCALE   floattof32(3.0)       /* el modelo del slime x3 (y crece hasta x3.75 al llenarse) */
#define GORDO_CLEAR   7                     /* radio del claro sin arboles ni vetas */
#define GORDO_PLORTS  14                    /* plorts al reventar */
#define GORDO_RES     4                     /* recursos al reventar */
#define TP_R          floattof32(0.95)      /* pisar la plataforma a menos de esto: te lleva */
static int gordoFed[NUM_GORDOS];            /* cuanto ha comido */
static int gordoDone = 0;                   /* bits: ya revento (su teletransportador funciona) */
static int gordoEatT[NUM_GORDOS], gordoBurstT[NUM_GORDOS], gordoNear = -1, tpNear = -1;

/* v64: CAPSULAS escondidas en rincones del mapa (pegadas a los riscos, en la cueva, en las orillas).
 * Al acercarte se abren: dinero y recursos. Mas adelante tambien traeran notas para la Slimepedia. */
#define NUM_CAPS      14
#define CAP_OPEN_R    floattof32(1.3)       /* a esta distancia se abre */
typedef struct { short x, z; short money; signed char res, nres; } CapDef;
static const CapDef capDef[NUM_CAPS] = {
    {  -86,  144, 250, R_PIEDRA,  2 },      /* Llanuras: rincon del suroeste */
    {   48,    4, 150, -1,        0 },      /* Llanuras: junto al camino, detras de las rocas */
    {  -84,    8, 200, R_CONCHA,  2 },      /* Llanuras: al pie del risco de la playa */
    {  144,  -54, 300, R_RESINA,  4 },      /* Denso Verde: el borde este */
    {    6,  144, 250, R_RESINA,  3 },      /* Denso Verde: el fondo del sur */
    {  144,  102, 350, R_RESINA,  3 },      /* Denso Verde: la esquina del sureste */
    {   72, -146, 300, R_PIEDRA,  4 },      /* Cantera: el fondo del norte */
    {  -52, -146, 300, R_PIEDRA,  4 },      /* Cantera: la esquina del noroeste */
    {   34, -139, 400, R_CRISTAL, 4 },      /* dentro de la Cueva Anil */
    {  106, -146, 450, R_PIEZA,   4 },      /* Ruinas: el fondo */
    {  144,  -90, 400, R_PIEZA,   3 },      /* Ruinas: el borde este */
    { -100, -114, 300, R_CORAL,   3 },      /* Playa: el norte */
    { -120,  144, 350, R_CORAL,   3 },      /* Playa: la esquina del sur */
    { -100,   16, 250, R_CONCHA,  4 },      /* Playa: pegada al risco */
};
static int capsOpen = 0;                    /* bits: las que ya abriste */
static int capPop = -1, capPopT = 0;        /* la que se acaba de abrir (para la animacion) */
static int lavaCool = 0;                    /* v64: el Lava no te quema en cada cuadro */
static int capsCount(void);
static void pediaUnlock(int id, int loud);   /* v65 */
static int amalFlee(const Slime *s, f32 *fx, f32 *fz);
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
/* v56: mejoras del jugador (se compran en el taller con dinero y recursos) */
#define NUM_PUP       6
#define PU_PACK       0                     /* mochila: 20, 30, 40, 50 de cada cosa */
#define PU_ENERGY     1                     /* energia: +300 por nivel */
#define PU_BOOTS      2                     /* botas: +12% de velocidad por nivel */
#define PU_JET        3                     /* jetpack: 1 = vuela, 2 = gasta menos */
#define PU_HEALTH     4                     /* v57: vida: 100, 150, 200, 250 */
#define PU_TANK       5                     /* v57: tanque de agua: 25 o 50 */
#define HP_MAX        (100 + upLevel[PU_HEALTH] * 50)
#define TANK_CAP      (upLevel[PU_TANK] >= 2 ? 50 : 25)
static int   upLevel[NUM_PUP];
static int   resStore[NUM_RES];             /* lo que hay en el deposito del taller */
static int nearTaller = 0, tallerOpen = 0, tallerSel = 0, tallerFlash = 0;
static const char *const pupName[NUM_PUP] = { "Mochila", "Energia", "Botas", "Jetpack", "Vida", "Tanque agua" };
static const unsigned char pupMax[NUM_PUP] = { 3, 3, 2, 2, 3, 2 };
static const unsigned char pupOrder[NUM_PUP] = { PU_PACK, PU_ENERGY, PU_HEALTH, PU_BOOTS, PU_JET, PU_TANK };   /* orden en el menu */
typedef struct { int money; signed char r1, n1, r2, n2; } PupCost;
static const PupCost pupCost[NUM_PUP][3] = {
    { {  400, R_RESINA, 5, -1, 0 },      { 1200, R_RESINA, 8, R_CONCHA, 5 }, { 3000, R_PIEDRA, 10, R_PIEZA, 6 } },   /* mochila */
    { {  300, R_PIEDRA, 5, -1, 0 },      { 1000, R_PIEDRA, 8, R_CORAL, 4 },  { 2500, R_PIEZA, 6, R_RESINA, 8 } },    /* energia */
    { {  500, R_CONCHA, 5, -1, 0 },      { 1500, R_CORAL, 6, R_RESINA, 6 },  { 0, -1, 0, -1, 0 } },                  /* botas */
    { {  700, R_PIEDRA, 5, R_RESINA, 5 }, { 1800, R_CORAL, 6, R_PIEZA, 6 },  { 0, -1, 0, -1, 0 } },                 /* jetpack (v60: antes 2000 y 4000) */
    { {  600, R_RESINA, 6, R_PIEDRA, 4 }, { 1800, R_CRISTAL, 4, R_PIEZA, 6 }, { 4000, R_CRISTAL, 8, R_CORAL, 8 } }, /* vida */
    { {  800, R_CORAL, 6, R_CONCHA, 6 },  { 2500, R_CRISTAL, 4, R_PIEDRA, 6 }, { 0, -1, 0, -1, 0 } }                 /* tanque */
};

static int   hp = 100, hurtFlash = 0, hurtCalm = 0;   /* v57: vida (los amalgama muerden) */
static f32   knockX = 0, knockZ = 0;                    /* empujon de la mordida */
static int   energy = ENERGY_BASE, energyCool = 0, tired = 0, sprintNow = 0;

/* Dia y noche: 10 minutos reales = 24 horas del juego; empieza a las 9:00 */
#define DAY_FRAMES    86400                 /* v60: 1 hora del juego = 1 minuto real (antes 36000: 25 s por hora) */
#define HOUR_FRAMES   (DAY_FRAMES / 24)
#define NIGHT_LIGHT   10                    /* luz de noche (de 32) */
static int   dayClock = DAY_FRAMES * 9 / 24;
static int   lightK = 32;                   /* 10..32: que tan iluminado esta todo */
static int   skyT = 32;                          /* 0 noche .. 32 dia pleno */
static int   skyTintG = 31, skyTintB = 31;
/* colores (0..31) del horizonte y del cenit de las texturas del cielo */
#define SKY_D_R FOG_D_R                     /* niebla de dia: el menta del horizonte (Emi eligio dejarlo como antes) */
#define SKY_D_G FOG_D_G
#define SKY_D_B FOG_D_B
#ifndef FOG_D_R
#define FOG_D_R 13
#define FOG_D_G 28
#define FOG_D_B 22
#endif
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
static const int basePrice[NUM_TYPES] = { 14, 14, 18, 30, 26, 34, 40, 30 };   /* v76: Agua 30 */   /* v60: Fresa 10 -> 14 */
static int   price[NUM_TYPES] = { 14, 14, 18, 30, 26, 34, 40, 30 };
static int   soldToday[NUM_TYPES];          /* v50: plorts vendidos hoy (bajan el precio de manana) */
static int   lastSale = 0, lastSaleType = 0, saleMsgTimer = 0, saleFlash = 0;

/* Animacion de la boquilla */
static int   nozAbsorb = 0;
static int   nozFire = 0;

static const char *regionName[2] = { "Pradera", "Rancho" };
/* v47: nombres de Emi. La \xA4 es la "n con tilde" en la letra de la DS */
static const char *zoneName[6] = { "Llanuras Slime", "Rancho", "Denso Verde", "Cantera A\xA4il", "Las Ruinas", "La Playa" };
static int zone = 0;

static const char *itemName[NUM_ITEMS] = {
    "Slime Fresa", "Slime Arandano", "Slime Ambar", "Slime Lava", "Slime Limon", "Slime Antiguo", "Slime Hada", "Slime Agua",
    "Baya", "Raiz", "Gallina", "Mora", "Naranja", "Luna", "Calabaza", "Pepino", "Gallo",
    "Plort Fresa", "Plort Arandano", "Plort Ambar", "Plort Lava", "Plort Limon", "Plort Antiguo", "Plort Hada", "Plort Agua",
    "Piedra de color", "Resina", "Cristal", "Concha", "Coral", "Pieza antigua", "Agua"
};
static const unsigned char stoneCols[4][3] = { { 22, 10, 30 }, { 8, 26, 30 }, { 31, 26, 6 }, { 31, 9, 14 } };
static const char *resShort[NUM_RES] = { "Piedra", "Resina", "Crist.", "Concha", "Coral", "Pieza" };
static const char *plortShort[NUM_TYPES] = { "Fresa", "Arand", "Ambar", "Lava", "Limon", "Antig", "Hada", "Agua" };
static const char *foodShort[NUM_FOODS] = { "Baya", "Raiz", "Gall", "Mora", "Nara", "Luna", "Cala", "Pepi", "Gallo" };

static const u8 slimeEdgeG[8] = { 1, 2, 3, 4, 5, 6, 6, 2 };   /* v82: grupo de contorno de cada tipo (Antiguo y Hada comparten morado; Agua con el azul). El 7 es para lo lejano */
static const int slimeCol[NUM_TYPES][3] = {
    { 31, 12, 20 },   /* Fresa (rosa) */
    {  9, 17, 31 },   /* Arandano */
    { 31, 21,  5 },   /* Ambar */
    { 24,  3,  2 },   /* Lava */
    { 24, 30,  4 },   /* Limon */
    { 14, 10, 20 },   /* Antiguo */
    { 23, 21, 31 },   /* Hada (brilla de noche) */
    {  9, 26, 30 }    /* v76: Agua (celeste) */
};

/* Dieta: cada slime come UNA categoria (fruta, verdura o carne); la Fresa (-1) come de todo.
 * Su comida FAVORITA es un item concreto: da 2 plorts; cualquier otra de su categoria da 1. */
static const signed char slimeCat[NUM_TYPES] = { -1, FC_FRUIT, FC_VEG, FC_MEAT, FC_VEG, FC_FRUIT, FC_FRUIT, -2 };   /* v76: -2 = no come nada (Agua) */
static const signed char slimeFav[NUM_TYPES] = { -1, F_MORA, F_CALABAZA, F_PAVO, F_PEPINO, F_NARANJA, F_LUNA, -1 };
static int slimeJump[NUM_TYPES] = { 4096, 4096, 4096, 8192, 8192, 8192, 6963, 3277 };   /* v76: el Agua da saltitos */   /* Lava, Limon y Antiguo saltan alto (x2); la Hada vuela (x1.7 y cae despacio) */   /* comida favorita (da 2 plorts) */

/* ---- Slimes LARGOS (mezcla de dos tipos) ----
 * Un largo se guarda en el mismo campo "type" del slime: 0..6 son los tipos puros y
 * LARGO0.. son las 21 parejas posibles (a < b). Asi el Slime no cambia de tamano y
 * las partidas guardadas de la v24 se siguen cargando igual. */
#define NUM_PAIRS     (NUM_TYPES * (NUM_TYPES - 1) / 2)   /* 21 combinaciones */
#define LARGO0        NUM_TYPES
#define NUM_SKINDS    (NUM_TYPES + NUM_PAIRS)           /* tipos puros + largos */
#define IS_LARGO(t)   ((t) >= LARGO0 && (t) < NUM_SKINDS)
/* v57: Slime amalgama: lo que sale si un largo se come un tercer plort. Come slimes, muerde,
 * se disuelve en el agua. Diseno propio: morado lodoso y verde enfermo, varios ojos que brillan y puas. */
#define T_AMAL        NUM_SKINDS
#define NUM_STYPES    (NUM_SKINDS + 1)
#define IS_AMAL(t)    ((t) == T_AMAL)
#define AMAL_SCALE    floattof32(1.45)
#define AMAL_MAX      6                     /* nunca hay mas que estos (al comer se pueden dividir) */
#define AMAL_SEEK     I2F(10)               /* busca slimes hasta aqui */
#define AMAL_HUNT     I2F(8)                /* y a ti hasta aqui */
#define AMAL_BITE     15                    /* dano de una mordida */
#define AMAL_HOLD     240                   /* 4 s pegado a la boquilla y empieza a morderte */
#define AMAL_SHOT_CALM 150                  /* v58: cuadros sin morder despues de dispararlo */
#define AMAL_LIFE     3600                  /* v60: un amalgama dura 1 minuto y se disuelve solo */
#define AMAL_FLEE     I2F(7)                /* v58: a esta distancia los slimes huyen del amalgama */
#define LARGO_R       floattof32(0.80)      /* radio de choque: ocupa mas lugar */
#define LARGO_H       floattof32(1.20)
#define LARGO_JUMP    8192                  /* todos los largos saltan alto (x2): necesitan muros altos */
#define LARGO_SCALE   floattof32(1.30)      /* tamano de dibujo: casi el doble que un slime normal (0.75) */
static unsigned char pairA[NUM_PAIRS], pairB[NUM_PAIRS];
static int heldLargo = -1;                  /* largo pegado a la boquilla (indice en slimes) o -1 */

static void initPairs(void)
{
    int a, b, k = 0;
    for (a = 0; a < NUM_TYPES; a++)
        for (b = a + 1; b < NUM_TYPES; b++) { pairA[k] = (unsigned char)a; pairB[k] = (unsigned char)b; k++; }
}

/* Tipo de slime (puro o largo) de la mezcla de a y b */
static int largoType(int a, int b)
{
    int k;
    if (a == b) return a;
    if (a > b) { int t = a; a = b; b = t; }
    for (k = 0; k < NUM_PAIRS; k++)
        if (pairA[k] == a && pairB[k] == b) return LARGO0 + k;
    return a;
}

/* Las dos partes de un slime: para uno puro, las dos son el mismo tipo */
static int partA(int t) { return IS_LARGO(t) ? pairA[t - LARGO0] : t; }
static int partB(int t) { return IS_LARGO(t) ? pairB[t - LARGO0] : t; }
static int hasPart(int t, int p) { return partA(t) == p || partB(t) == p; }
static int slimeJumpOf(int t)
{
    int j;
    if (IS_AMAL(t)) return 6963;
    if (!IS_LARGO(t)) return slimeJump[t];
    j = slimeJump[partA(t)];
    if (slimeJump[partB(t)] > j) j = slimeJump[partB(t)];
    return (j < LARGO_JUMP) ? LARGO_JUMP : j;
}
static int slimePid(int t, int i)                         /* v82: ID de contorno: grupo del color + algo distinto por slime */
{
    int g = IS_AMAL(t) ? 6 : slimeEdgeG[partA(t)];
    return g * 8 + (i & 7);
}
static f32 slimeRad(int t) { return (IS_LARGO(t) || IS_AMAL(t)) ? LARGO_R : SLIME_R; }
static f32 slimeHgt(int t) { return (IS_LARGO(t) || IS_AMAL(t)) ? LARGO_H : SLIME_H; }

/* Nombre corto de un slime ("Fresa", "Arandano"...): itemName sin el "Slime " */
static const char *typeShort(int t) { return itemName[ITEM_SLIME0 + t] + 6; }

/* Parcelas: centros (2 filas de 3) y lo que hay en cada una */
/* Parcelas como en el mapa del rancho: 2 a la derecha y 4 (2x2) a la izquierda en el pasto, y 2 en la terraza del fondo junto a la casa */
/* (centros = 2 mod 4 para que cada parcela cubra celdas completas del terreno y no se pelee con el suelo) */
static const int plotCX[NUM_PLOTS] = { -34, -34, 18, 34, 18, 34, 18, 34, 82, 82, 98, -90, -76, -90, -76 };   /* v82: como el original (antes 34,34,-14,-30,...) */   /* 8..10: La Canada, 11..14: El Mirador */
static const int plotCZ[NUM_PLOTS] = { 46, 62, 46, 46, 62, 62, 102, 102, 58, 78, 70, 57, 57, 79, 79 };
#define MIR_PLOT0       11
#define PLOT_EXP(i)     ((i) < BASE_PLOTS ? 0 : (i) < MIR_PLOT0 ? EXP_CANADA : EXP_MIRADOR)   /* que ampliacion la trae */
#define PLOT_LOCKED(i)  (PLOT_EXP(i) && !(expOpen & PLOT_EXP(i)))
static int plotType[NUM_PLOTS];

/* Silo: guarda comida y plorts (9 comidas + 7 plorts) */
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
#define NUM_UPS        5                  /* mejoras del corral (bits 1..16) */
#define UP_IRRIG       32                 /* irrigador: el huerto crece al doble de rapido */
#define UP_SOIL        64                 /* tierra nutriente: el doble de cosecha */
#define ACT_IRRIG      5
#define ACT_SOIL       6
#define ACT_DELCROP    7                  /* quitar el cultivo */
#define ACT_DEMOLISH   8                  /* demoler la parcela */
#define NUM_ACTS       9
#define UP_COLLECTOR   1
#define UP_FEEDER      2
#define UP_WALLS       4                  /* muros altos: frenan a los que saltan mucho */
#define UP_NIGHT       16                 /* luz lunar: las Hadas se quedan de dia */
#define UP_ROOF        8                  /* techo: frena tambien a los que vuelan */
#define BARRIER_H      floattof32(2.3)    /* altura normal de la barrera */
#define WALLS_H        floattof32(6.0)    /* v50: igual que el dibujo */
#define COOP_FRAMES    1500               /* cada cuanto una pareja de gallinas cria */
#define COOP_MAX       6
#define COOP_STOCK     40                 /* v60: gallinas que caben en el nido de la casita */
#define FEED_FRAMES    240                /* el alimentador suelta comida cada 4 s (si hay hambre) */
static int plotUp[NUM_PLOTS];

/* v53: Alimentador y Recolector. Van por fuera del lado norte del corral (el del boton), pegados a los
 * pilares de las esquinas (Emi): el alimentador junto al pilar oeste y el recolector junto al este. Miran hacia afuera.
 * Se ven como el mercado (pieza azul abajo, crema arriba, boquilla verde) y tienen un boton arriba/al frente. */
#define MACH_HZ      floattof32(0.54)                      /* medio fondo (el modelo de Emi) */
#define FEED_HX      floattof32(0.58)                      /* medio ancho del alimentador: una boquilla */
#define COL_HX       floattof32(1.16)                      /* medio ancho del recolector: dos boquillas juntas */
#define NOZ_DX       floattof32(0.58)                      /* las boquillas del recolector, a cada lado */
#define MACH_GAP     floattof32(0.3)                       /* espacio entre el pilar de la esquina y la maquina */
#define MACH_FULL    20                                    /* v79: TODAS las boquillas a menos de esto van con el modelo de Emi (si caben) */
#define MACH_NEAR    floattof32(2.4)                       /* a esta distancia del frente la maquina te responde */
#define MACH_LOD     20                                    /* de mas lejos: v78: una caja gris con los aros verdes */
#define FEED_MAX     50
#define COL_MAX      50
#define COL_EVERY    1200                                  /* el recolector pasa solo cada 20 s */
#define PULL_SPEED   floattof32(0.12)                      /* que tan rapido viajan los plorts al recolector */
static int feedKind[NUM_PLOTS], feedAmt[NUM_PLOTS];        /* alimentador: una sola comida (cuando hay) */
static int colKind[NUM_PLOTS][2], colAmt[NUM_PLOTS][2];    /* recolector: un tipo de plort por boquilla */
static int nearMach = -1, nearMachK = 0;                   /* parcela*2 + (0 alimentador, 1 recolector); boquilla a la que apuntas */
static int machTimer = 0, machWarnCd = 0;
static int machFlash[NUM_PLOTS][2];                        /* el boton brilla un rato al apretarlo */
static signed char pullTo[MAX_ITEMS];                      /* plort que va jalando un recolector: su parcela + 1 */
static f32 machX(int p, int m);
static f32 machZ(int p);
static int hasMach(int p, int m);
static int machNear(f32 px, f32 pz);
static void machButton(int nm);
static void machExtract(int vac);
static const char *upName[NUM_ACTS] = { "Recolector", "Alimentador", "Muros altos", "Techo", "Luz lunar", "Irrigador", "Tierra nutr.", "Quitar crop", "Demoler" };
static const int   upCost[NUM_ACTS] = { 500, 250, 350, 425, 500, 500, 350, 10, 100 };   /* v50: muros 350, techo 425, luz lunar 500 (Emi) */
static const char *upDesc[NUM_ACTS] = { "Junta los plorts del corral.", "Da de comer solo al corral.", "Frena a los que saltan mucho.", "Frena a los que vuelan.", "Las Hadas no se van de dia.",
    "Tambien se llena a las 18:00.", "El doble de cosecha.", "Quita el cultivo para otro.", "Deja la parcela vacia." };
static int menuAct[NUM_ACTS], menuCount = 0, menuConfirm = 0;
static int menuPlot = -1, menuSel = 0, nearPlot = -1, nearHouse = 0;
static const char *noteText = "";
static int noteTimer = 0;

static const char *plotName[NUM_BUILDS + 1] = { "Libre", "Corral", "Huerto", "Silo", "Gallinero", "Estanque" };
static const char *buildName[NUM_BUILDS] = { "Corral", "Huerto", "Silo", "Gallinero", "Estanque" };
static const int   buildCost[NUM_BUILDS] = { 250, 200, 150, 300, 300 };
static const char *buildDesc[NUM_BUILDS] = {
    "Barrera: solo frena slimes.",
    "Dispara comida al tubo.",
    "Guarda comida y plorts.",
    "Gallina + gallo: crian mas.",
    "Hogar de los Slimes de Agua."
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

static unsigned hash2(int a, int b, int s);
/* v39: ruido suave (0..255) que cambia cada 3 puntos de la reja (12 unidades): manchas del suelo */
static int patchNoise(int i, int j, int s)
{
    int ci = i / 3, cj = j / 3, fi = i % 3, fj = j % 3;
    int a = hash2(ci, cj, s) & 0xFF, b = hash2(ci + 1, cj, s) & 0xFF;
    int c = hash2(ci, cj + 1, s) & 0xFF, d = hash2(ci + 1, cj + 1, s) & 0xFF;
    int top = (a * (3 - fi) + b * fi) / 3, bot = (c * (3 - fi) + d * fi) / 3;
    return (top * (3 - fj) + bot * fj) / 3;
}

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

/* ------------------------------------------------------------------ */
/* v54: MAPA NATURAL                                                   */
/* Las zonas ya no son franjas: tienen bordes irregulares (puntos      */
/* "semilla" por zona y un ruido que tuerce las fronteras). Al oeste,  */
/* detras de un risco con un solo paso, esta La Playa y el mar slime.  */
/* En las Llanuras hay un lago y le llega un rio (agua normal).        */
/* Todo se calcula una vez por punto de la reja en initTerrain().      */
/* ------------------------------------------------------------------ */
#define Z_REEF    0                         /* Llanuras Slime */
#define Z_RANCH   1
#define Z_MOSS    2                         /* Denso Verde */
#define Z_QUARRY  3                         /* Cantera Anil */
#define Z_RUINS   4
#define Z_BEACH   5                         /* v54: La Playa */
#define NUM_ZONES 6
#define W_NONE    0
#define W_FRESH   1                         /* lago y rio: te puedes meter (vas mas lento) */
#define W_SEA     2                         /* mar slime: no se nada */
#define WATER_Y   (-floattof32(0.35))       /* altura del agua (lago, rio y mar) */
#define GAP_Z0    (-30)                     /* el paso del risco: la entrada a La Playa */
#define GAP_Z1    (-8)
#define LAKE_X    (-36)
#define LAKE_Z    (-37)
#define LAKE_RX   22
#define LAKE_RZ   15
static u8 zoneG[GRID_N * GRID_N];           /* zona de cada punto de la reja */
static u8 mountG[GRID_N * GRID_N];          /* que tan dentro de la montana (0 = libre) */
/* v78: backface culling. Lo solido solo dibuja la cara que te mira (la DS no guarda los poligonos
   de espaldas, asi que no gastan memoria de poligonos). Lo plano que se ve de los 2 lados usa POLY_2CARAS. */
/* v82: CONTORNOS (edge marking de la DS). La DS pinta una orilla de 1 pixel donde cambia el
 * "ID" del poligono y lo de al lado esta mas lejos. El color sale de una tabla de 8: ID / 8.
 * ID 1 = suelo, cielo y lo que no lleva contorno (igual que el fondo). Los slimes llevan el grupo
 * de su color (contorno del mismo color, mas oscuro); los objetos el grupo 0 (cafe oscuro).
 * curPid es el ID con el que se dibuja ahora (POLY_SOLID / POLY_2CARAS lo usan). */
static int curPid = 1;
#define PID_NONE    1
#define PID_OBJ     2                       /* arboles, rocas, pilares (grupo 0) */
#define PID_BUILD   3                       /* casa, mercado, taller, pozo, adornos */
#define PID_PLOT    4                       /* cercas, maquinas y matas de las parcelas */
#define PID_GORDO   5
#define PID_FOOD    6                       /* comida y recursos: 6 y 7 (que se distingan entre si) */
#define OUTLINE_ON  1                       /* 0 = sin contornos */
#define POLY_SOLID  (POLY_ALPHA(31) | POLY_CULL_BACK | POLY_ID(curPid))
#define POLY_2CARAS (POLY_ALPHA(31) | POLY_CULL_NONE | POLY_ID(curPid))
/* v82: el contorno no lleva niebla: lo que ya esta metido en la niebla va sin contorno (si no, se ven rayas sueltas) */
#define EDGE_D2A     450                                /* hasta ~21 unidades: contorno normal */
#define EDGE_D2      720                                /* hasta ~27: contorno "en la niebla" (grupo 7, mezclado con la niebla) */
#define PID_FAR      56
#define pidNear(x, z, id)  pidDist(edgeD2((x), (z)), (id))
#define setPid(id)  do { curPid = (id);  glPolyFmt(twoSidedDepth ? POLY_2CARAS : POLY_SOLID); } while (0)
static int edgeD2(f32 x, f32 z)
{
    f32 dx = x - gpx, dz = z - gpz;
    if (abs(dx) > I2F(40) || abs(dz) > I2F(40)) return 1 << 20;
    return (mulf32(dx, dx) + mulf32(dz, dz)) >> 12;
}
static int pidDist(int d2, int id) { return d2 < EDGE_D2A ? id : d2 < EDGE_D2 ? PID_FAR + (id & 7) : PID_NONE; }
static void edgeFogColor(void)                            /* v82: el grupo 7 = contorno oscuro medio metido en la niebla (cada cuadro) */
{
    glSetOutlineColor(7, RGB15((6 + skyR * 2) / 3, (4 + skyG * 2) / 3, (3 + skyB * 2) / 3));
}
static int twoSidedDepth = 0;                    /* > 0: dentro de un TWO_SIDED(...) */
#define POLY_OPACO  (twoSidedDepth ? POLY_2CARAS : POLY_SOLID)   /* para volver a lo opaco despues de algo transparente */
#define TWO_SIDED(call) do { twoSidedDepth++;  glPolyFmt(POLY_2CARAS);  call;  twoSidedDepth--;  glPolyFmt(POLY_OPACO); } while (0)
#define ROCK_FOOT (-floattov16(0.7))                /* v78: las rocas se meten mas en el suelo (en pendientes no se ve su hueco de abajo) */
#define SEA_DEEP floattof32(1.5)                /* v78: el mar te jala solo si el fondo esta 1.5 bajo el agua */
static u8 waterG[GRID_N * GRID_N];          /* W_NONE, W_FRESH o W_SEA */

/* Punto de la reja mas cercano a (x, z) en unidades */
static int gridAt(int x, int z)
{
    int i = clampi((x + WORLD_HALF + CELL / 2) / CELL, 0, GRID_N - 1);
    int j = clampi((z + WORLD_HALF + CELL / 2) / CELL, 0, GRID_N - 1);
    return j * GRID_N + i;
}
/* el risco que separa la playa (x de la fila j) y la orilla del mar */
static int ridgeX(int j) { return -92 + (vnoise(0, j, 2, 41) - 2048) * 10 / 4096; }
static int coastX(int j) { return -128 + (vnoise(0, j, 2, 43) - 2048) * 24 / 4096; }
/* cuanto mar hay en (x, z): > 0 dentro del mar (unidades desde la orilla) */
static int seaDepth(int i, int j, int x, int z)
{
    int a = coastX(j) - x;
    int b = (-232 + (vnoise(i, j, 2, 45) - 2048) * 30 / 4096 - (x + z)) * 10 / 14;   /* la esquina noroeste */
    return maxi(a, b);
}
/* Distancia (unidades) de (x, z) al rio: baja de Las Ruinas, cruza el bosque y llega al lago */
static const short riverP[8][2] = { {128,-118}, {110,-95}, {95,-80}, {70,-75}, {45,-62}, {20,-52}, {-5,-45}, {-25,-38} };
static int riverDist(int x, int z)
{
    int k, best = 9999;
    for (k = 0; k < 7; k++) {
        int ax = riverP[k][0], az = riverP[k][1], bx = riverP[k + 1][0], bz = riverP[k + 1][1];
        int vx = bx - ax, vz = bz - az, wx = x - ax, wz = z - az;
        int L = vx * vx + vz * vz, t = clampi((wx * vx + wz * vz) * 256 / L, 0, 256);
        int dx = wx - vx * t / 256, dz = wz - vz * t / 256, d = dx * dx + dz * dz;
        if (d < best) best = d;
    }
    return sqrtf32(I2F(best)) >> 12;
}
/* Semillas de cada zona (la playa no: es todo lo que esta al oeste del risco) */
static const short zoneSeed[14][3] = {
    { Z_REEF, 0, -15 }, { Z_REEF, -35, 5 }, { Z_REEF, 35, 0 }, { Z_REEF, 0, -55 },
    { Z_MOSS, 110, -30 }, { Z_MOSS, 115, 30 }, { Z_MOSS, 80, -60 }, { Z_MOSS, 125, 100 }, { Z_MOSS, 70, 20 },
    { Z_QUARRY, -20, -110 }, { Z_QUARRY, 30, -115 }, { Z_QUARRY, -60, -95 },
    { Z_RUINS, 112, -116 }, { Z_RUINS, 128, -132 }
};
static int zoneRaw(int i, int j, int x, int z)
{
    int k, best = Z_REEF, bd = 0x7FFFFFFF;
    int wx = x + (vnoise(i, j, 3, 31) - 2048) * 50 / 4096;
    int wz = z + (vnoise(i, j, 3, 32) - 2048) * 50 / 4096;
    if (seaDepth(i, j, x, z) > 0 || x < ridgeX(j)) return Z_BEACH;
    for (k = 0; k < 14; k++) {
        int dx = wx - zoneSeed[k][1], dz = wz - zoneSeed[k][2], d = dx * dx + dz * dz;
        if (d < bd) { bd = d; best = zoneSeed[k][0]; }
    }
    return best;
}
/* Montana: bordes del mundo (este, norte y sur), el risco de la playa y el anillo del rancho */
static int mountRaw(int i, int j, int x, int z)
{
    int edge, ridge = 0, ring = 0, dr, rr;
    if (seaDepth(i, j, x, z) > -2) return 0;              /* en el mar y su orilla no hay montana */
    edge = maxi(x - (146 + (vnoise(0, j, 2, 51) - 2048) * 8 / 4096),
                maxi(z - (146 + (vnoise(i, 0, 2, 52) - 2048) * 6 / 4096), -(146 + (vnoise(i, 0, 2, 53) - 2048) * 8 / 4096) - z));
    rr = abs(x - ridgeX(j));
    if (rr < 8 && !(z >= GAP_Z0 && z <= GAP_Z1)) ridge = 10 - rr;
    if (z >= MIR_Z0 - 3 && z <= MIR_Z1 + 3) ridge = 0;   /* v72: junto a El Mirador el risco lo hace su borde */
    dr = mini(rectD(x, z, RANCH_X0 - 3, RANCH_X1 + 3, RANCH_Z0 - 3, RANCH_Z1 + 3),
              mini(rectD(x, z, CAN_X0 - 3, CAN_X1 + 3, CAN_Z0 - 3, CAN_Z1 + 3), rectD(x, z, RANCH_X1, CAN_X0, CAN_GZ0, CAN_GZ1)));
    if (rectD(x, z, EXIT_X - 7, EXIT_X + 7, 6, 36) == 0) dr = 0;   /* el camino al rancho */
    if (dr > 0) ring = (dr <= 10) ? dr : maxi(0, 22 - dr);
    {                                                     /* v72: El Mirador */
        int dm = mini(rectD(x, z, MIR_X0 - 3, MIR_X1 + 3, MIR_Z0 - 3, MIR_Z1 + 3), rectD(x, z, MIR_X1, RANCH_X0, MIR_GZ0, MIR_GZ1));
        if (dm == 0 || dr == 0) ring = 0;
        else if (dm < dr) {
            if (x < MIR_X0 - 3) {                         /* del lado del mar: un borde bajito, deja la arena libre */
                int dw = MIR_X0 - 3 - x;
                ring = (z < MIR_Z0 - 3 || z > MIR_Z1 + 3) ? 0 : (dw <= 5) ? 2 + dw : maxi(0, 7 - (dw - 5) * 2);
            } else ring = (dm <= 10) ? dm : maxi(0, 22 - dm);
        }
    }
    ring = mini(ring, rectD(x, z, MEX_X0, MIR_X0, MEX_Z0, MEX_Z1) * 2);     /* v72: las salidas: pasillos */
    ring = mini(ring, rectD(x, z, CAN_X1, CEX_X1, CEX_Z0, CEX_Z1) * 2);
    if (rectD(x, z, MEX_X0, MIR_X0, MEX_Z0, MEX_Z1) == 0 || rectD(x, z, CAN_X1, CEX_X1, CEX_Z0, CEX_Z1) == 0) ridge = 0;
    return clampi(maxi(edge, maxi(ridge, ring)), 0, 40);
}

/* Cuanto "dentro de la montana" esta un punto (0 = terreno libre). v54: sale de la reja. */
static int mountDist(int x, int z)
{
    return mountG[gridAt(x, z)];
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
    if (x >= I2F(RANCH_X0 - m) && x <= I2F(RANCH_X1 + m) &&
        z >= I2F(RANCH_Z0 - m) && z <= I2F(RANCH_Z1 + m)) return 1;
    if (x >= I2F(CAN_X0 - m) && x <= I2F(CAN_X1 + m) &&           /* La Canada cuenta como rancho */
        z >= I2F(CAN_Z0 - m) && z <= I2F(CAN_Z1 + m)) return 1;
    if (x >= I2F(MIR_X0 - m) && x <= I2F(MIR_X1 + m) &&           /* v72: El Mirador tambien */
        z >= I2F(MIR_Z0 - m) && z <= I2F(MIR_Z1 + m)) return 1;
    if (x >= I2F(MIR_X1) && x <= I2F(RANCH_X0) &&                 /* y su paso */
        z >= I2F(MIR_GZ0 - m) && z <= I2F(MIR_GZ1 + m)) return 1;
    return x >= I2F(RANCH_X1) && x <= I2F(CAN_X0) &&              /* y el paso entre los dos */
           z >= I2F(CAN_GZ0 - m) && z <= I2F(CAN_GZ1 + m);
}

/* Zona de un punto (v54: sale de la reja, con bordes irregulares) */
static int zoneAt(int x, int z)
{
    if (x >= RANCH_X0 - 2 && x <= RANCH_X1 + 2 && z >= RANCH_Z0 - 2 && z <= RANCH_Z1 + 2) return Z_RANCH;
    if (inRanchM(I2F(x), I2F(z), 2)) return Z_RANCH;                 /* La Canada y su paso */
    return zoneG[gridAt(x, z)];
}

/* Que agua hay en (x, z): W_NONE si el suelo esta sobre el agua; si no, la de la celda */
static int waterAt(f32 x, f32 z)
{
    int i, j, w;
    if (terrainY(x, z) >= WATER_Y) return W_NONE;
    if (x < -I2F(WORLD_HALF) || z < -I2F(WORLD_HALF) || x >= I2F(WORLD_HALF) || z >= I2F(WORLD_HALF)) return W_SEA;
    i = (x >> 14) + GRID_OFF;  j = (z >> 14) + GRID_OFF;
    if (i < 0 || j < 0 || i >= GRID_N - 1 || j >= GRID_N - 1) return W_SEA;
    w = maxi(maxi(waterG[j * GRID_N + i], waterG[j * GRID_N + i + 1]), maxi(waterG[(j + 1) * GRID_N + i], waterG[(j + 1) * GRID_N + i + 1]));
    return w;
}

/* Pasillos entre zonas: ahi no se ponen arboles ni rocas para no taparlos */
static int inGordoClear(f32 x, f32 z)
{
    int g;
    for (g = 0; g < NUM_GORDOS; g++) {
        int dx = F2I(x) - gordoDef[g].x, dz = F2I(z) - gordoDef[g].z;
        if (dx * dx + dz * dz < GORDO_CLEAR * GORDO_CLEAR) return 1;
    }
    return 0;
}
static int inPassage(f32 x, f32 z)
{
    if (inGordoClear(x, z)) return 1;                  /* v63: el claro del Gordo */
    {
        int c;
        for (c = 0; c < NUM_CAPS; c++)                   /* v64: el lugar de cada capsula */
            if (abs(F2I(x) - capDef[c].x) < 3 && abs(F2I(z) - capDef[c].z) < 3) return 1;
    }
    return (x > I2F(EXIT_X - 9) && x < I2F(EXIT_X + 9) && z > I2F(2) && z < I2F(38)) ||
           (abs(F2I(x) + 92) < 14 && z > I2F(GAP_Z0 - 2) && z < I2F(GAP_Z1 + 2)) ||     /* v54: el paso a La Playa */
           (x > I2F(RANCH_X1) && x < I2F(CAN_X0) && z > I2F(CAN_GZ0 - 2) && z < I2F(CAN_GZ1 + 2)) ||   /* paso a La Canada */
           (x > I2F(CAN_X1) && x < I2F(CEX_X1 + 6) && z > I2F(CEX_Z0 - 3) && z < I2F(CEX_Z1 + 3)) ||   /* v72: salida al Denso Verde */
           (x > I2F(MEX_X0 - 6) && x < I2F(MIR_X0) && z > I2F(MEX_Z0 - 3) && z < I2F(MEX_Z1 + 3));     /* v72: salida a La Playa */
}

/* Altura dentro del rancho: terraza (TERRACE_H) al sur, pasto (0) al norte */
static f32 ranchH(int x, int z)
{
    int fr;
    if (!IN_STAIR(x)) fr = clampi((z - 84) * 32 / 4, 0, 32);  /* escalon de una celda: no se sube (v82: todo menos la escalera) */
    else         fr = clampi((z - 84) * 32 / 12, 0, 32);      /* escalera: 12 unidades de largo */
    return TERRACE_H * fr / 32;
}
/* v72: altura dentro de El Mirador: plano, salvo la loma del sur (arriba plana y una rampa al este) */
static f32 mirH(int x, int z)
{
    if (z < MIR_HILL_Z0 || z > MIR_HILL_Z1 || x >= MIR_RAMP_X1) return 0;
    if (x <= MIR_TOP_X1) return I2F(MIR_HILL_H);
    return I2F(MIR_HILL_H) * (MIR_RAMP_X1 - x) / (MIR_RAMP_X1 - MIR_TOP_X1);
}

/* ------------------------------------------------------------------ */
/* v57: LA CUEVA de la Cantera Anil                                    */
/* El suelo es una sola reja de alturas, asi que la cueva es un truco: */
/* una montana nueva al norte de la cantera, y por dentro su piso es   */
/* bajo (el de la cueva). Encima va un techo plano de roca. Desde      */
/* afuera se dibuja la montana entera (con la boca abierta); al entrar */
/* se dibuja el piso, el techo y se pone oscuro.                       */
/* ------------------------------------------------------------------ */
#define CB_I0      40                       /* caja de la reja con la cueva y su montana: i 40..56, j 0..13 */
#define CB_J0      0
#define CB_W       17
#define CB_H       14
#define CV_NONE    0
#define CV_ROOM    1                        /* piso de la cueva (afuera se ve la montana encima) */
#define CV_MOUTH   2                        /* la boca: siempre abierta */
#define CV_ROCK    3                        /* la montana alrededor */
#define CAVE_CEIL_H  floattof32(4.2)        /* altura del techo sobre el piso */
#define CAVE_FACE_Z  (-120)                 /* donde empieza el techo (la cara de la boca) */
#define CAVE_CX    34                       /* centro de la sala (para saber si esta cerca) */
#define CAVE_CZ    (-140)
#define CAVE_LIGHT 9                        /* luz adentro (de 32) */
static const char *const caveMap[9] = {     /* filas j = 2..10, columnas i = 43..53 */
    "...........",
    "...#####...",
    "..#######..",
    "..########.",
    "..########.",
    "...######..",
    "....##.....",
    "....oo.....",
    "....oo....."
};
static u8  caveM[CB_H][CB_W];               /* CV_... de cada punto de la caja */
static u8  caveDo[CB_H][CB_W];              /* distancia (celdas) a lo abierto: la montana sube con ella */
static f32 caveTopH[CB_H][CB_W];            /* la montana encima de la sala (lo que se ve desde afuera) */
static unsigned short caveTopC[CB_H][CB_W];
static f32 caveFloor = 0;                   /* altura del piso de la cueva */
static int caveIn = 0, caveDark = 0;        /* estas adentro (se dibuja por dentro) y que tan oscuro (0..32) */
static int caveCode(int i, int j)
{
    i -= CB_I0;  j -= CB_J0;
    if (i < 0 || j < 0 || i >= CB_W || j >= CB_H) return CV_NONE;
    return caveM[j][i];
}
/* CV_ROOM o CV_MOUTH si (x, z) esta en la cueva (0 si no) */
static int caveAt(f32 x, f32 z)
{
    int g = gridAt(F2I(x), F2I(z)), c = caveCode(g % GRID_N, g / GRID_N);
    return (c == CV_ROOM || c == CV_MOUTH) ? c : 0;
}
/* 1 si en (x, z) hay techo encima */
static int caveRoof(f32 x, f32 z) { return caveAt(x, z) && z < I2F(CAVE_FACE_Z); }
/* algo de la cueva o su montana en (x, z): ahi no se ponen arboles, rocas ni slimes */
static int caveArea(f32 x, f32 z)
{
    int g = gridAt(F2I(x), F2I(z));
    return caveCode(g % GRID_N, g / GRID_N) != CV_NONE;
}
/* paso 1 (despues de zona y montana): la forma de la cueva y su montana */
static void caveInitMask(void)
{
    int i, j, a, b;
    memset(caveM, 0, sizeof caveM);
    for (j = 0; j < 9; j++)
        for (i = 0; i < 11; i++) {
            char ch = caveMap[j][i];
            if (ch != '.') caveM[j + 2 - CB_J0][i + 43 - CB_I0] = (ch == '#') ? CV_ROOM : CV_MOUTH;
        }
    for (j = 0; j < CB_H; j++)                    /* montana: a 3 celdas o menos de la cueva (y no delante de la boca) */
        for (i = 0; i < CB_W; i++) {
            int near_ = 0;
            if (caveM[j][i] || j + CB_J0 > 10) continue;
            for (b = -3; b <= 3 && !near_; b++)
                for (a = -3; a <= 3; a++) {
                    int c = (i + a >= 0 && j + b >= 0 && i + a < CB_W && j + b < CB_H) ? caveM[j + b][i + a] : 0;
                    if (c == CV_ROOM || c == CV_MOUTH) { near_ = 1;  break; }
                }
            if (near_) caveM[j][i] = CV_ROCK;
        }
    for (j = 0; j < CB_H; j++)                    /* distancia a lo abierto (fuera de la montana, o la boca) */
        for (i = 0; i < CB_W; i++) {
            int best = 9;
            if (caveM[j][i] == CV_NONE || caveM[j][i] == CV_MOUTH) { caveDo[j][i] = 0;  continue; }
            for (b = -8; b <= 8; b++)
                for (a = -8; a <= 8; a++) {
                    int ii = i + a, jj = j + b, c, d;
                    if (ii < 0 || jj < 0 || ii >= CB_W || jj >= CB_H) continue;
                    if (jj + CB_J0 < 1) continue;            /* el borde norte del mundo ya es montana */
                    c = caveM[jj][ii];
                    if (c != CV_NONE && c != CV_MOUTH) continue;
                    d = maxi(abs(a), abs(b));
                    if (d < best) best = d;
                }
            caveDo[j][i] = (u8)best;
            {
                int g = (j + CB_J0) * GRID_N + i + CB_I0;
                if (caveM[j][i] != CV_MOUTH) mountG[g] = (u8)maxi(mountG[g], 3 + best);
            }
        }
    for (j = 0; j < CB_H; j++)
        for (i = 0; i < CB_W; i++)
            if (caveM[j][i] == CV_MOUTH) mountG[(j + CB_J0) * GRID_N + i + CB_I0] = 0;
}
/* paso 2 (despues de las alturas): piso de la boca, paredes altas y la montana encima de la sala */
static void caveInitHeights(void)
{
    int i, j;
    caveFloor = (latH[11 * GRID_N + 47] + latH[11 * GRID_N + 48]) / 2;
    if (caveFloor < WATER_Y + floattof32(0.6)) caveFloor = WATER_Y + floattof32(0.6);
    for (j = 11; j <= 12; j++)                     /* delante de la boca: parejo */
        for (i = 46; i <= 49; i++) {
            f32 *h = &latH[j * GRID_N + i];
            *h = (j == 11) ? caveFloor : (*h + caveFloor) / 2;
        }
    for (j = 0; j < CB_H; j++)
        for (i = 0; i < CB_W; i++) {
            int c = caveM[j][i], g = (j + CB_J0) * GRID_N + i + CB_I0;
            f32 hw = caveFloor + I2F(6) + (caveDo[j][i] - 1) * I2F(3);
            if (hw > caveFloor + I2F(22)) hw = caveFloor + I2F(22);
            if (c == CV_MOUTH) latH[g] = caveFloor;
            else if (c == CV_ROOM) latH[g] = hw;                         /* por ahora la montana: asi sale su color */
            else if (c == CV_ROCK && latH[g] < hw) latH[g] = hw;
        }
}
/* paso 3 (despues de los colores): se guarda la montana de encima y se pone el piso oscuro de la cueva */
static void caveInitFinish(void)
{
    int i, j;
    for (j = 0; j < CB_H; j++)
        for (i = 0; i < CB_W; i++) {
            int c = caveM[j][i], g = (j + CB_J0) * GRID_N + i + CB_I0;
            int hv = (int)(hash2(i, j, 57) & 0xFF);
            if (c != CV_ROOM && c != CV_MOUTH) continue;
            caveTopH[j][i] = latH[g];
            caveTopC[j][i] = latC[g];
            if (c == CV_ROOM) latH[g] = caveFloor - floattof32(0.15) + (hv & 31) * 12;   /* piso un poco disparejo */
            latC[g] = (unsigned short)RGB15(8 + (hv & 3), 9 + ((hv >> 2) & 3), 13 + ((hv >> 4) & 3));
            mountG[g] = 0;
        }
}
/* altura de un punto de la reja como se DIBUJA: desde afuera, la sala lleva la montana encima */
static f32 latHv(int i, int j)
{
    if (!caveIn && caveCode(i, j) == CV_ROOM) return caveTopH[j - CB_J0][i - CB_I0];
    return latH[j * GRID_N + i];
}

static void mapInit(void);
static void mapRecount(void);
static short baseRGB[GRID_N * GRID_N][3];  /* v54: color de la zona en cada punto (antes de mezclar) */
static void initTerrain(void)
{
    int i, j, k2;

    /* v54: zona, montana y agua de cada punto (una sola vez) */
    for (j = 0; j < GRID_N; j++)
        for (i = 0; i < GRID_N; i++) {
            int x = (i - GRID_OFF) * CELL, z = (j - GRID_OFF) * CELL;
            zoneG[j * GRID_N + i]  = (u8)zoneRaw(i, j, x, z);
            mountG[j * GRID_N + i] = (u8)mountRaw(i, j, x, z);
            waterG[j * GRID_N + i] = W_NONE;
        }
    caveInitMask();                                       /* v57: la cueva y su montana */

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
            int dr = rectD(x, z, RANCH_X0 - 3, RANCH_X1 + 3, RANCH_Z0 - 3, RANCH_Z1 + 3);
            int dcn = mini(rectD(x, z, CAN_X0 - 3, CAN_X1 + 3, CAN_Z0 - 3, CAN_Z1 + 3), rectD(x, z, RANCH_X1, CAN_X0, CAN_GZ0, CAN_GZ1));
            int dmr = mini(rectD(x, z, MIR_X0 - 3, MIR_X1 + 3, MIR_Z0 - 3, MIR_Z1 + 3), rectD(x, z, MIR_X1, RANCH_X0, MIR_GZ0, MIR_GZ1));   /* v72 */
            int w  = clampi((mini(mini(dr, dcn), dmr) - 4) * 4096 / 10, 0, 4096);   /* plano dentro y cerca del rancho */
            int d  = mountDist(x, z);

            h = mulf32(h, w);
            if (dcn == 0 && dr != 0) h = 0;                   /* La Canada: al nivel del pasto */
            else if (dr == 0) h = ranchH(x, z);               /* terraza, escalera y pasto */
            else if (x >= EXIT_X - 8 && x <= EXIT_X + 8 && z >= 8 && z < RANCH_Z0 - 3)       /* el paso al rancho es plano */
                h = 0;
            else if (dr < 3)                                  /* la terraza se funde con la montana en el borde */
                h += mulf32(ranchH(clampi(x, RANCH_X0 - 3, RANCH_X1 + 3), clampi(z, RANCH_Z0 - 3, RANCH_Z1 + 3)), 4096 - dr * 1366);
            {                                                 /* v54: playa, mar, lago y rio */
                int sd = seaDepth(i, j, x, z), zn0 = zoneG[j * GRID_N + i];
                int le = ((x - LAKE_X) * (x - LAKE_X) * 4096) / (LAKE_RX * LAKE_RX) + ((z - LAKE_Z) * (z - LAKE_Z) * 4096) / (LAKE_RZ * LAKE_RZ);
                int rd = riverDist(x, z);
                if (sd > 0) {                                 /* el mar: cada vez mas hondo */
                    h = -floattof32(0.8) - sd * floattof32(0.18);
                    if (h < -I2F(4)) h = -I2F(4);
                    waterG[j * GRID_N + i] = W_SEA;
                    latH[j * GRID_N + i] = h;
                    continue;
                }
                if (zn0 == Z_BEACH) {                         /* arena casi plana que baja al agua */
                    f32 hb = mulf32(h, floattof32(0.25)) + floattof32(0.6);
                    f32 hc = -floattof32(0.6) + (-sd) * floattof32(0.12);
                    h = (hc < hb) ? hc : hb;
                    if (h < WATER_Y) waterG[j * GRID_N + i] = W_SEA;
                    {                                         /* pozas de agua normal en la arena */
                        int p1 = ((x + 112) * (x + 112) + (z - 32) * (z - 32)), p2 = ((x + 106) * (x + 106) + (z + 80) * (z + 80));   /* v78: tierra adentro */
                        if (p1 < 49 || p2 < 49) { h = -floattof32(0.9);  waterG[j * GRID_N + i] = W_FRESH; }
                    }
                }
                if (le < 4096 * 8 / 5) {                      /* orillas suaves cerca del lago */
                    if (le < 4096) {
                        h = -floattof32(1.5) + le * 19 / 10;
                        if (h < WATER_Y) waterG[j * GRID_N + i] = W_FRESH;
                    } else h = mulf32(h, (le - 4096) * 4096 / (4096 * 3 / 5));
                }
                if (rd < 12 && d == 0) {                      /* el cauce del rio */
                    f32 hr = -floattof32(1.2) + rd * floattof32(0.25);
                    if (rd > 5) h = mulf32(h, (rd - 5) * 4096 / 7);
                    if (hr < h) h = hr;
                    if (h < WATER_Y) waterG[j * GRID_N + i] = W_FRESH;
                }
            }
            if (dmr == 0 && dr != 0) {                        /* v72: El Mirador (encima de lo que diga la playa) */
                h = mirH(x, z);
                waterG[j * GRID_N + i] = W_NONE;
            }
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

    caveInitHeights();                                    /* v57 */

    /* colores por vertice: pasto, tierra del rancho, roca y nieve.
     * v54: en dos pasadas. Primero el color de la zona; luego se mezcla con los vecinos
     * (las fronteras entre zonas quedan suaves) y se pone roca, nieve, caminos y agua. */
    for (k2 = 0; k2 < 2; k2++)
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
                int tf = clampi((int)((h * 32) / TERRACE_H), 0, 32);                       /* 0 pasto .. 32 terraza */
                if (x < RANCH_X0 - 3) tf = (x > MIR_TOP_X1 && z >= MIR_HILL_Z0 && z <= MIR_HILL_Z1 && h > 0) ? 14 : 0;   /* v72: El Mirador: pasto (la rampa, camino de tierra) */
                r = 6 + (hv & 3);   g = 20 + ((hv >> 2) & 3);  b = 6 + ((hv >> 5) & 3);   /* pasto del rancho */
                if (IN_STAIR(x) && z >= 84 && z <= 92) tf = 0;                                  /* v73: la subida con pasto */
                r += ((21 + (hv & 1) - r) * tf) >> 5;  g += ((16 - g) * tf) >> 5;  b += ((9 - b) * tf) >> 5;   /* v82: tierra mas calida */   /* terraza de tierra */
            } else if (zn == Z_BEACH) {                                                   /* v54: arena clara de playa */
                r = 28 + (hv & 3);  g = 25 + ((hv >> 2) & 3);  b = 16 + ((hv >> 4) & 3);
            } else if (zn == Z_REEF) {
                r = 25 + (hv & 3);  g = 19 + ((hv >> 2) & 3);  b = 9 + ((hv >> 4) & 1);   /* arena */
            } else if (zn == Z_QUARRY) {
                r = 9 + (hv & 3);   g = 13 + ((hv >> 2) & 3);  b = 20 + ((hv >> 4) & 3);  /* piedra azul */
            } else if (zn == Z_RUINS) {
                r = 12 + (hv & 3);  g = 17 + ((hv >> 2) & 3);  b = 13 + ((hv >> 4) & 3);  /* piedra verdosa */
            } else {
                r = 7 + (hv & 3);   g = 19 + ((hv >> 2) & 5);  b = 7 + ((hv >> 5) & 3);
            }

            /* v39: manchas grandes en el suelo (pasto mas oscuro, mas claro o seco; arena con tonos) */
            {
                int pn = patchNoise(i, j, 11), pd = patchNoise(i, j, 23);   /* 0..255, cambian cada ~12 unidades */
                if (zn == Z_REEF || zn == Z_QUARRY || zn == Z_RUINS) {
                    int d = (pn - 128) / 48;                               /* -2..2 */
                    r += d;  g += d;  b += d / 2;
                } else {
                    int d = (pn - 128) / 21;                               /* -6..5: pasto mas oscuro o mas claro */
                    int dry = clampi((pd - 140) / 12, 0, 9);               /* manchas de pasto seco, amarillento */
                    if (zn == Z_RANCH) dry = dry * (32 - clampi((int)((h * 32) / TERRACE_H), 0, 32)) >> 5;
                    if (zn == Z_RANCH && IN_STAIR(x) && z >= 84 && z <= 92) { dry = 0;  if (d < 0) d = 0; }   /* v73: el jardin de la subida, verde parejo */
                    g += d;  r += d / 2 + dry;  b += d / 3 - dry / 2;
                }
            }

            if (k2 == 0) {                                      /* primera pasada: solo se guarda */
                baseRGB[j * GRID_N + i][0] = (short)r;  baseRGB[j * GRID_N + i][1] = (short)g;  baseRGB[j * GRID_N + i][2] = (short)b;
                continue;
            }
            if (zn != Z_RANCH) {                                /* se mezcla con los vecinos que no son del rancho */
                int a2, b2, n = 0, sr = 0, sg = 0, sb = 0;
                for (b2 = -1; b2 <= 1; b2++)
                    for (a2 = -1; a2 <= 1; a2++) {
                        int ii = i + a2, jj = j + b2;
                        if (ii < 0 || jj < 0 || ii >= GRID_N || jj >= GRID_N) continue;
                        if (zoneAt((ii - GRID_OFF) * CELL, (jj - GRID_OFF) * CELL) == Z_RANCH) continue;
                        sr += baseRGB[jj * GRID_N + ii][0];  sg += baseRGB[jj * GRID_N + ii][1];  sb += baseRGB[jj * GRID_N + ii][2];  n++;
                    }
                r = (sr + r) / (n + 1);  g = (sg + g) / (n + 1);  b = (sb + b) / (n + 1);
            }
            if (h < floattof32(0.15) && zn != Z_RANCH) {        /* v54: orillas y fondo del agua: arena mojada / lodo */
                int wt = clampi((floattof32(0.15) - h) * 32 / floattof32(0.6), 0, 24);
                int wr = (zn == Z_BEACH) ? 20 : 14, wg = (zn == Z_BEACH) ? 17 : 13, wb = (zn == Z_BEACH) ? 11 : 9;
                r += ((wr - r) * wt) >> 5;  g += ((wg - g) * wt) >> 5;  b += ((wb - b) * wt) >> 5;
            }

            /* roca en lo empinado y en lo alto */
            t = clampi(((dh - floattof32(0.8)) * 32) / floattof32(1.2), 0, 32);
            if (h > I2F(5)) t = maxi(t, clampi(((h - I2F(5)) * 32) / I2F(5), 0, 32));
            if (zn == Z_RANCH && IN_STAIR(x) && z >= 84 && z <= 92) t = 0;                 /* v73: la subida es jardin, no roca */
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
            {                                                   /* camino de tierra, con orillas suaves: por el paso, a la casa y al pasto */
                int wp = 0;
                if (abs(x - EXIT_X) <= 4 && z >= 2 && z <= 84) wp = (x == EXIT_X) ? 28 : 12;   /* v83: hasta el pie de la escalera */
                /* v40: ramales hacia las parcelas (entre las filas de parcelas). v82: con la disposicion nueva */
                if (z >= 52 && z <= 56 && x >= -40 && x <= 40) wp = maxi(wp, 24);
                if (z >= 48 && z <= 60 && x >= -40 && x <= 40 && (z == 48 || z == 60)) wp = maxi(wp, 8);
                /* v82: arriba, en la terraza: de la escalera al mercado (oeste) y a las 2 parcelas del este */
                if (z >= 88 && z <= 96 && x >= -44 && x <= 40 && !IN_STAIR(x))
                    wp = maxi(wp, (z == 92) ? 28 : ((z == 88 || z == 96) ? 10 : 0));
                if (wp) { r += ((21 - r) * wp) >> 5;  g += ((16 - g) * wp) >> 5;  b += ((9 - b) * wp) >> 5; }
            }
            latC[j * GRID_N + i] = (unsigned short)RGB15(clampi(r, 0, 31), clampi(g, 0, 31), clampi(b, 0, 31));
        }
    }
    caveInitFinish();                                     /* v57 */
    mapInit();                                            /* v45: el mapa sale del terreno */
    mapRecount();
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
/* Hasta que altura frena la barrera de una parcela: normal, muros altos o techo (sin limite) */
/* v50: altura del techo de un corral (encima de los muros, sean bajos o altos) */
static f32 roofTop(int plot) { return (plotUp[plot] & UP_WALLS) ? WALLS_H : BARRIER_H; }

static f32 barrierTop(int plot)
{
    if (plotUp[plot] & UP_ROOF)  return I2F(99);
    if (plotUp[plot] & UP_WALLS) return WALLS_H;
    return BARRIER_H;
}

static f32 gordoScale(int g)                           /* v63: crece al comer */
{
    return GORDO_SCALE + GORDO_SCALE * clampi(gordoFed[g], 0, gordoDef[g].need) / (gordoDef[g].need * 4);
}
/* v80: los arboles y rocas cargados, ordenados por x (se rehace al cambiar los trozos).
 * Antes cada slime revisaba los ~340 en cada cuadro: con 40-80 slimes era lo que mas tardaba. */
static u16 objOrd[MAX_OBJS];
static int objOrdN = -1;
static f32 objRMax = 0;
static void buildObjOrd(void)
{
    int i, j;
    objRMax = 0;
    for (i = 0; i < numObjs; i++) {                       /* insercion: pocas veces, y casi en orden */
        u16 k = (u16)i;  f32 kx = objs[i].x;
        if (objs[i].r > objRMax) objRMax = objs[i].r;
        for (j = i; j > 0 && objs[objOrd[j - 1]].x > kx; j--) objOrd[j] = objOrd[j - 1];
        objOrd[j] = k;
    }
    objOrdN = numObjs;
}
static void pushOutObjs(f32 *x, f32 *z, f32 radius)
{
    int lo = 0, hi, i;
    f32 x0, x1;
    if (objOrdN != numObjs) buildObjOrd();
    x0 = *x - objRMax - radius;  x1 = *x + objRMax + radius;
    hi = objOrdN;
    while (lo < hi) { int m = (lo + hi) >> 1; if (objs[objOrd[m]].x < x0) lo = m + 1; else hi = m; }
    for (i = lo; i < objOrdN; i++) {
        const Obj *o = &objs[objOrd[i]];
        if (o->x > x1) break;
        pushOutCircle(x, z, o->x, o->z, o->r, radius);
    }
}

static void pushOutObstacles(f32 *x, f32 *z, f32 radius, f32 yrel, int flags)
{
    int i;
    const f32 xw0 = I2F(RANCH_X0 - WALL_M);
    const f32 xw1 = I2F(RANCH_X1 + WALL_M);
    const f32 z0 = I2F(RANCH_Z0 - WALL_M);
    const f32 z1 = I2F(RANCH_Z1 + WALL_M);
    const f32 gap = I2F(GATE_HALF);

    if (!(flags & OB_PLAYER)) {                         /* v84: dentro de un corral (lejos de la cerca) no hay nada con que chocar */
        const f32 lim = I2F(PAD_HALF) - FENCE_T - radius;
        for (i = 0; i < NUM_PLOTS; i++)
            if (plotType[i] == PLOT_CORRAL && abs(*x - I2F(plotCX[i])) < lim && abs(*z - I2F(plotCZ[i])) < lim) return;
    }

    pushOutObjs(x, z, radius);                          /* v80: solo los cercanos en x */

    for (i = FIRST_WILD; i < MAX_PLANTS; i++)
        if (plants[i].active && FOOD_IS_FRUIT(plants[i].food) && plants[i].plot != PLANT_TREE)
            pushOutCircle(x, z, plants[i].x, plants[i].z, BUSH_R, radius);
    for (i = 0; i < NUM_SPOTS; i++)                      /* v68: el tronco del arbol de un huerto */
        if (plants[i].active && plants[i].stage > 0 && FOOD_IS_FRUIT(plants[i].food))
            pushOutCircle(x, z, plants[i].x, plants[i].z, floattof32(0.5), radius);

    {                                                   /* v64: las capsulas */
        int c;
        for (c = 0; c < NUM_CAPS; c++)
            if (abs(*x - I2F(capDef[c].x)) < I2F(2) && abs(*z - I2F(capDef[c].z)) < I2F(2))
                pushOutCircle(x, z, I2F(capDef[c].x), I2F(capDef[c].z), floattof32(0.42), radius);
    }
    {                                                   /* v63: los Gordos (mientras no revienten) */
        int g;
        for (g = 0; g < NUM_GORDOS; g++)
            if (!((gordoDone >> g) & 1))
                pushOutCircle(x, z, I2F(gordoDef[g].x), I2F(gordoDef[g].z), mulf32(gordoScale(g), floattof32(0.92)), radius);
    }
    pushOutCircle(x, z, MKT_X, MKT_Z, MKT_R, radius);
    {                                                   /* la pantalla de atras (v85: girada; 3 circulos en vez del rectangulo) */
        int l;
        for (l = -1; l <= 1; l++) {
            f32 cx = MKT_X - mulf32(MKT_SIN, floattof32(0.5)) + l * mulf32(MKT_COS, floattof32(1.2));
            f32 cz = MKT_Z + mulf32(MKT_COS, floattof32(0.5)) + l * mulf32(MKT_SIN, floattof32(1.2));
            pushOutCircle(x, z, cx, cz, floattof32(0.5), radius);
        }
    }
#if TERRACE_DECO
    pushOutCircle(x, z, WELL_X, WELL_Z, WELL_R, radius);                                          /* v73: el pozo */
    pushOutRect(x, z, radius, BENCH_X - floattof32(1.3), BENCH_X + floattof32(1.3), BENCH_Z - floattof32(0.35), BENCH_Z + floattof32(0.35));   /* v74: banca */
    pushOutRect(x, z, radius, CRATE_X - floattof32(0.6), CRATE_X + floattof32(1.1), CRATE_Z - floattof32(0.6), CRATE_Z + floattof32(1.9));     /* v74: cajas y barril */
#endif
    /* casa de cupula (v47/v48; v55 sin anexo, como la arreglo Emi): cupula y entrada */
    pushOutCircle(x, z, HOUSE_X, HOUSE_Z, floattof32(5.04), radius);                              /* la cupula (modelo x1.6) */
    pushOutRect(x, z, radius, HOUSE_X - floattof32(1.68), HOUSE_X + floattof32(1.68), HOUSE_Z - floattof32(6.0), HOUSE_Z - floattof32(3.2));   /* la entrada */
    /* v56: el taller: mesa y tablero, la boquilla y los postes del techo */
    pushOutRect(x, z, radius, TALLER_X - floattof32(1.9), TALLER_X + floattof32(0.5), TALLER_Z - floattof32(0.6), TALLER_Z + floattof32(0.75));
    pushOutRect(x, z, radius, TPOD_X - floattof32(0.6), TPOD_X + floattof32(0.6), TPOD_Z - floattof32(0.55), TPOD_Z + floattof32(0.55));

    for (i = 0; i < NUM_PLOTS; i++) {
        f32 cx, cz, h;
        if (plotType[i] == PLOT_EMPTY || plotType[i] == PLOT_GARDEN || plotType[i] == PLOT_POND) continue;   /* v76: el estanque no tiene barrera */
        cx = I2F(plotCX[i]);
        cz = I2F(plotCZ[i]);
        if (*x < cx - I2F(PAD_HALF + 2) || *x > cx + I2F(PAD_HALF + 2) ||
            *z < cz - I2F(PAD_HALF + 2) || *z > cz + I2F(PAD_HALF + 2)) continue;

        if (plotType[i] == PLOT_CORRAL) {                 /* v53: alimentador y recolector */
            int m;
            for (m = 0; m < 2; m++) {
                f32 mx, mz, hx = m ? COL_HX : FEED_HX;
                if (!hasMach(i, m)) continue;
                mx = machX(i, m);  mz = machZ(i);
                pushOutRect(x, z, radius, mx - hx, mx + hx, mz - MACH_HZ, mz + MACH_HZ);
            }
        }
        if (plotType[i] == PLOT_SILO) {
            pushOutCircle(x, z, cx, cz, floattof32(1.9), radius);
        } else if ((flags & OB_WALKER) && yrel < barrierTop(i)) {   /* corral: barrera en los 4 lados */
            h = I2F(PAD_HALF);
            pushOutRect(x, z, radius, cx - h - FENCE_T, cx - h + FENCE_T, cz - h - FENCE_T, cz + h + FENCE_T);
            pushOutRect(x, z, radius, cx + h - FENCE_T, cx + h + FENCE_T, cz - h - FENCE_T, cz + h + FENCE_T);
            pushOutRect(x, z, radius, cx - h, cx + h, cz - h - FENCE_T, cz - h + FENCE_T);
            pushOutRect(x, z, radius, cx - h, cx + h, cz + h - FENCE_T, cz + h + FENCE_T);
        }
    }

    if ((flags & OB_PLAYER) || yrel < FENCE_H) {
        const f32 g0 = I2F(CAN_GZ0), g1 = I2F(CAN_GZ1);
        const f32 cx0 = I2F(CAN_X0 - WALL_M), cx1 = I2F(CAN_X1 + WALL_M), cz0 = I2F(CAN_Z0 - WALL_M), cz1 = I2F(CAN_Z1 + WALL_M);
        const f32 m0 = I2F(MIR_GZ0), m1 = I2F(MIR_GZ1);
        pushOutRect(x, z, radius, xw0 - FENCE_T, xw0 + FENCE_T, z0 - FENCE_T, m0);          /* oeste, con el paso a El Mirador (v72) */
        pushOutRect(x, z, radius, xw0 - FENCE_T, xw0 + FENCE_T, m1, z1 + FENCE_T);
        if (!(expOpen & EXP_MIRADOR))
            pushOutRect(x, z, radius, xw0 - FENCE_T, xw0 + FENCE_T, m0, m1);
        if (*x < xw0 + I2F(2)) {                                                             /* v72: el paso y El Mirador */
            const f32 mx0 = I2F(MIR_X0 - WALL_M), mx1 = I2F(MIR_X1 + WALL_M), mz0 = I2F(MIR_Z0 - WALL_M), mz1 = I2F(MIR_Z1 + WALL_M);
            const f32 e0 = I2F(MEX_Z0), e1 = I2F(MEX_Z1);
            pushOutRect(x, z, radius, mx1, xw0, m0 - FENCE_T, m0 + FENCE_T);
            pushOutRect(x, z, radius, mx1, xw0, m1 - FENCE_T, m1 + FENCE_T);
            pushOutRect(x, z, radius, mx1 - FENCE_T, mx1 + FENCE_T, mz0 - FENCE_T, m0);
            pushOutRect(x, z, radius, mx1 - FENCE_T, mx1 + FENCE_T, m1, mz1 + FENCE_T);
            pushOutRect(x, z, radius, mx0 - FENCE_T, mx0 + FENCE_T, mz0 - FENCE_T, e0);    /* oeste, con la salida a La Playa */
            pushOutRect(x, z, radius, mx0 - FENCE_T, mx0 + FENCE_T, e1, mz1 + FENCE_T);
            if (!(expOpen & EXP_MIRADOR))
                pushOutRect(x, z, radius, mx0 - FENCE_T, mx0 + FENCE_T, e0, e1);
            pushOutRect(x, z, radius, I2F(MEX_X0), mx0, e0 - FENCE_T, e0 + FENCE_T);        /* el pasillo hacia la arena */
            pushOutRect(x, z, radius, I2F(MEX_X0), mx0, e1 - FENCE_T, e1 + FENCE_T);
            pushOutRect(x, z, radius, mx0, mx1, mz0 - FENCE_T, mz0 + FENCE_T);
            pushOutRect(x, z, radius, mx0, mx1, mz1 - FENCE_T, mz1 + FENCE_T);
        }
        pushOutRect(x, z, radius, xw1 - FENCE_T, xw1 + FENCE_T, z0 - FENCE_T, g0);          /* este, con el paso a La Canada */
        pushOutRect(x, z, radius, xw1 - FENCE_T, xw1 + FENCE_T, g1, z1 + FENCE_T);
        if (!(expOpen & EXP_CANADA))                                                         /* el porton cerrado */
            pushOutRect(x, z, radius, xw1 - FENCE_T, xw1 + FENCE_T, g0, g1);
        if (*x > xw1 - I2F(2)) {                                                             /* el paso y La Canada */
            pushOutRect(x, z, radius, xw1, cx0, g0 - FENCE_T, g0 + FENCE_T);
            pushOutRect(x, z, radius, xw1, cx0, g1 - FENCE_T, g1 + FENCE_T);
            pushOutRect(x, z, radius, cx0 - FENCE_T, cx0 + FENCE_T, cz0 - FENCE_T, g0);
            pushOutRect(x, z, radius, cx0 - FENCE_T, cx0 + FENCE_T, g1, cz1 + FENCE_T);
            pushOutRect(x, z, radius, cx1 - FENCE_T, cx1 + FENCE_T, cz0 - FENCE_T, I2F(CEX_Z0));   /* v72: con la salida al Denso Verde */
            pushOutRect(x, z, radius, cx1 - FENCE_T, cx1 + FENCE_T, I2F(CEX_Z1), cz1 + FENCE_T);
            if (!(expOpen & EXP_CANADA))
                pushOutRect(x, z, radius, cx1 - FENCE_T, cx1 + FENCE_T, I2F(CEX_Z0), I2F(CEX_Z1));
            pushOutRect(x, z, radius, cx1, I2F(CEX_X1), I2F(CEX_Z0) - FENCE_T, I2F(CEX_Z0) + FENCE_T);   /* el pasillo */
            pushOutRect(x, z, radius, cx1, I2F(CEX_X1), I2F(CEX_Z1) - FENCE_T, I2F(CEX_Z1) + FENCE_T);
            pushOutRect(x, z, radius, cx0, cx1, cz0 - FENCE_T, cz0 + FENCE_T);
            pushOutRect(x, z, radius, cx0, cx1, cz1 - FENCE_T, cz1 + FENCE_T);
        }
        pushOutRect(x, z, radius, xw0, I2F(EXIT_X) - gap, z0 - FENCE_T, z0 + FENCE_T);
        pushOutRect(x, z, radius, I2F(EXIT_X) + gap, xw1, z0 - FENCE_T, z0 + FENCE_T);
        pushOutRect(x, z, radius, xw0, xw1, z1 - FENCE_T, z1 + FENCE_T);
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

/* ------------------------------------------------------------------ */
/* Sonido (provisional): el chip de la DS genera ondas cuadradas y     */
/* ruido. Cada efecto es un "barrido" de tono con volumen que se apaga.*/
/* ------------------------------------------------------------------ */

#define SFX_VOICES  6
#define SFX_NOISE   (-1)                    /* en "duty": ruido en vez de onda cuadrada */
typedef struct {
    int ch;                                 /* canal del chip (-1 = libre) */
    int len, t, delay;                      /* duracion, cuadro actual y espera antes de sonar */
    int f0, f1;                             /* tono inicial y final (Hz) */
    int vol, pan, duty;
} SfxVoice;
static SfxVoice sfxV[SFX_VOICES];
static int sfxOn = 0;
static int vacCh = -1;                      /* zumbido de la aspiradora (en bucle) */
static int vacHum = 0;

static void sfxInit(void)
{
    int i;
    soundEnable();
    for (i = 0; i < SFX_VOICES; i++) { sfxV[i].ch = -1; sfxV[i].len = 0; }
    vacCh = -1;
    sfxOn = 1;
}

static void sfxStart(SfxVoice *v)
{
    if (v->duty == SFX_NOISE) v->ch = soundPlayNoise((u16)v->f0, (u8)v->vol, (u8)v->pan);
    else                      v->ch = soundPlayPSG((DutyCycle)v->duty, (u16)v->f0, (u8)v->vol, (u8)v->pan);
}

/* Un barrido de tono: de f0 a f1 Hz en "len" cuadros, volumen 0..127 que se va apagando */
static void sfxPlay(int duty, int f0, int f1, int len, int vol, int delay, int pan)
{
    int i, best = 0;
    SfxVoice *v;
    if (!sfxOn || vol <= 0) return;
    for (i = 0; i < SFX_VOICES; i++) {
        if (sfxV[i].len == 0) { best = i; break; }
        if (sfxV[i].t > sfxV[best].t) best = i;          /* todas ocupadas: reemplaza la mas vieja */
    }
    v = &sfxV[best];
    if (v->len && v->ch >= 0) soundKill(v->ch);
    v->ch = -1;  v->len = len;  v->t = 0;  v->delay = delay;
    v->f0 = f0;  v->f1 = f1;  v->vol = vol;  v->pan = pan;  v->duty = duty;
    if (delay == 0) sfxStart(v);
}

/* Igual, pero en un lugar del mundo: mas bajito lejos de ti (nada a mas de 16) */
static void sfxAt(f32 x, f32 z, int duty, int f0, int f1, int len, int vol)
{
    f32 dx = x - gpx, dz = z - gpz;
    int d;
    if (dx > I2F(16) || dx < -I2F(16) || dz > I2F(16) || dz < -I2F(16)) return;
    d = sqrtf32(mulf32(dx, dx) + mulf32(dz, dz)) >> 12;
    if (d >= 16) return;
    sfxPlay(duty, f0, f1, len, vol * (16 - d) / 16, 0, 64);
}

static void sfxUpdate(void)
{
    int i;
    for (i = 0; i < SFX_VOICES; i++) {
        SfxVoice *v = &sfxV[i];
        if (v->len == 0) continue;
        if (v->delay > 0) { if (--v->delay == 0) sfxStart(v); continue; }
        if (++v->t >= v->len) {
            if (v->ch >= 0) soundKill(v->ch);
            v->ch = -1;  v->len = 0;
            continue;
        }
        if (v->ch >= 0) {
            soundSetFreq(v->ch, (u16)(v->f0 + (v->f1 - v->f0) * v->t / v->len));
            soundSetVolume(v->ch, (u8)(v->vol * (v->len - v->t) / v->len));
        }
    }
}

/* Zumbido mientras aspiras: ruido suave que ondula */
static void sfxVacuum(int on)
{
    if (!sfxOn) return;
    if (on && vacCh < 0) { vacCh = soundPlayNoise(5200, 22, 72); vacHum = 0; }
    else if (!on && vacCh >= 0) { soundKill(vacCh); vacCh = -1; }
    if (vacCh >= 0) {
        vacHum++;
        soundSetFreq(vacCh, (u16)(5200 + (sinLerp((vacHum * 900) & 0x7FFF) >> 4)));
    }
}

static void sfxStopAll(void)
{
    int i;
    sfxVacuum(0);
    for (i = 0; i < SFX_VOICES; i++) {
        if (sfxV[i].len && sfxV[i].ch >= 0) soundKill(sfxV[i].ch);
        sfxV[i].ch = -1;  sfxV[i].len = 0;
    }
}

/* ------------------------------------------------------------------ */
/* Sonido de verdad (v30): archivos .pcm de la carpeta slimeranch_audio */
/* (16 bits, mono, 16384 Hz, sin cabecera). Los efectos se cargan a la  */
/* memoria al arrancar (ver audioInit, mas abajo).                      */
/* ------------------------------------------------------------------ */
#define SND_RATE      16384                 /* con este valor la DS toca justo a la velocidad del archivo */
#define SND_MAXBYTES  (128 * 1024)          /* un efecto no puede pasar de 4 segundos */
enum { SN_ASPIRAR, SN_ABSORBE, SN_ABSORBE_LARGO, SN_DISPARO, SN_VENDER1, SN_VENDER2,
       SN_SELECCION, SN_COMER, SN_SALTO1, SN_SALTO2, SN_SALTO_JUG,
       SN_CHILLIDO1, SN_CHILLIDO2, SN_CHILLIDO3, SN_PLORT, SN_SUSTO, SN_LARGO, SN_COUNT };   /* v71: SN_LARGO */   /* v61: chillidos, plort y susto */
static const char *const sndFile[SN_COUNT] = {
    "sfx_aspirar", "sfx_absorbe", "sfx_absorbe_largo", "sfx_disparo", "sfx_vender1", "sfx_vender2",
    "sfx_seleccion", "sfx_comer", "sfx_salto1", "sfx_salto2", "sfx_salto_jugador",
    "sfx_chillido1", "sfx_chillido2", "sfx_chillido3", "sfx_plort", "sfx_susto", "sfx_largo" };
static s16 *sndData[SN_COUNT];              /* NULL = no esta en la SD: se usa el chip */
static u32  sndBytes[SN_COUNT];
static int  sndLoaded = 0;
static int  vacSmp = -1;                    /* canal del zumbido grabado de la aspiradora */
static int  sellAlt = 0, hopCool = 0;

/* Toca un efecto grabado (vol y pan 0..127, freq 16384 = tono normal). Devuelve 0 si no esta. */
static int sndPlayF(int id, int vol, int pan, int freq)
{
    if (!sndData[id]) return 0;
    if (!sfxOn || vol <= 0) return 1;
    soundPlaySample(sndData[id], SoundFormat_16Bit, sndBytes[id], (u16)freq,
                    (u8)mini(vol, 127), (u8)pan, false, 0);
    return 1;
}
#define sndPlay(id, vol, pan)  sndPlayF(id, vol, pan, SND_RATE)
/* v61: el mismo sonido nunca suena identico: tono un poco al azar (+-5%) */
#define SND_VAR()              (SND_RATE - 820 + rand() % 1640)
#define sndPlayV(id, vol, pan) sndPlayF(id, vol, pan, SND_VAR())
/* v61: tono de la voz de cada slime (los chicos agudos, el Antiguo y el Lava mas graves) */
static const short slimeVoice[NUM_TYPES] = { 17600, 16900, 15800, 13900, 16400, 13200, 19400, 18300 };

/* Cuanto se oye algo del mundo (0..128, 0 = muy lejos) y de que lado (pan) */
static int sndPlace(f32 x, f32 z, int range, int *pan)
{
    f32 dx = x - gpx, dz = z - gpz, d, side;
    if (dx > I2F(range) || dx < -I2F(range) || dz > I2F(range) || dz < -I2F(range)) return 0;
    d = sqrtf32(mulf32(dx, dx) + mulf32(dz, dz));
    if (d >= I2F(range)) return 0;
    side = (d > 256) ? divf32(mulf32(dz, camFX) - mulf32(dx, camFZ), d) : 0;   /* -1 izquierda .. 1 derecha */
    *pan = 64 + ((side * 44) >> 12);
    return (int)((I2F(range) - d) * 128 / I2F(range));
}

/* Efecto grabado en un lugar del mundo. Devuelve 0 si no esta (para usar el chip). */
static int sndAtF(int id, f32 x, f32 z, int vol, int range, int freq)
{
    int pan = 64, k;
    if (!sndData[id]) return 0;
    k = sndPlace(x, z, range, &pan);
    if (k > 0) sndPlayF(id, vol * k / 128, pan, freq);
    return 1;
}
static int sndAt(int id, f32 x, f32 z, int vol, int range) { return sndAtF(id, x, z, vol, range, SND_VAR()); }   /* v61: con tono variado */

/* v61: chillido de un slime (con su voz y un poco al azar). Pocos a la vez. */
static int voiceCool = 0;
static void slimeSqueak(const Slime *s, int vol)
{
    int t = partA(s->type), f;
    if (voiceCool > 0 || !sndData[SN_CHILLIDO1] || IS_AMAL(s->type)) return;
    f = slimeVoice[t] + rand() % 1400 - 700;
    if (IS_LARGO(s->type)) f = f * 4 / 5;
    sndAtF(SN_CHILLIDO1 + rand() % 3, s->x, s->z, vol, 14, f);
    voiceCool = 20;
}

/* Brinquito de un slime: los largos suenan mas grave. Pocos a la vez para no saturar. */
static void sndHop(const Slime *s, int idx)
{
    int pan = 64, k;
    if (hopCool > 0 || !sndData[SN_SALTO1]) return;
    k = sndPlace(s->x, s->z, 12, &pan);
    if (k <= 0) return;
    sndPlayF(SN_SALTO1 + ((idx + tick) & 1), 45 * k / 128, pan,
             IS_LARGO(s->type) ? SND_RATE * 3 / 4 : SND_RATE - 1200 + (idx * 613 & 2047));
    hopCool = 5;
}

/* Zumbido mientras aspiras: el grabado (en bucle) o el de chip */
static void sndVacuum(int on)
{
    if (!sndData[SN_ASPIRAR]) { sfxVacuum(on); return; }
    if (!sfxOn) return;
    if (on && vacSmp < 0)
        vacSmp = soundPlaySample(sndData[SN_ASPIRAR], SoundFormat_16Bit, sndBytes[SN_ASPIRAR],
                                 SND_RATE, 55, 64, true, 0);
    else if (!on && vacSmp >= 0) { soundKill(vacSmp); vacSmp = -1; }
}

static void sndStopAll(void)
{
    sndVacuum(0);
    sfxStopAll();
}

/* Los efectos del juego: el grabado si esta en la SD; si no, el de chip */
#define SFX_ABSORB()      do { if (!sndPlayV(SN_ABSORBE, 90, 64))        sfxPlay(DutyCycle_25, 420, 1250, 7, 70, 0, 72); } while (0)
#define SFX_STICK()       do { if (!sndPlay(SN_ABSORBE_LARGO, 110, 64)) sfxPlay(DutyCycle_50, 170, 80, 12, 100, 0, 72); } while (0)
#define SFX_FIRE()        do { if (!sndPlayV(SN_DISPARO, 100, 64)) { sfxPlay(DutyCycle_25, 950, 260, 7, 80, 0, 72); sfxPlay(SFX_NOISE, 9000, 3000, 4, 40, 0, 72); } } while (0)
#define SFX_SELL()        do { sellAlt ^= 1; if (!sndPlayV(SN_VENDER1 + sellAlt, 95, 64)) { sfxPlay(DutyCycle_12, 1319, 1319, 7, 70, 0, 64); sfxPlay(DutyCycle_12, 1760, 1760, 12, 70, 6, 64); } } while (0)
#define SFX_JUMP()        do { if (!sndPlay(SN_SALTO_JUG, 100, 64)) { sfxPlay(DutyCycle_50, 140, 60, 6, 70, 0, 64); sfxPlay(SFX_NOISE, 1500, 400, 5, 60, 0, 64); } } while (0)
#define SFX_BUY()         do { sfxPlay(DutyCycle_25, 784, 784, 6, 70, 0, 64); sfxPlay(DutyCycle_25, 1047, 1047, 6, 70, 5, 64); sfxPlay(DutyCycle_25, 1568, 1568, 10, 70, 10, 64); } while (0)
#define SFX_ERROR()       sfxPlay(DutyCycle_50, 180, 140, 14, 70, 0, 64)
#define SFX_BLIP()        do { if (!sndPlay(SN_SELECCION, 70, 64))      sfxPlay(DutyCycle_12, 1500, 1500, 3, 40, 0, 64); } while (0)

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
#define JET_START     floattof32(0.06)      /* el jetpack empuja cuando ya casi no subes por el salto */
#define JET_ACC       floattof32(0.017)     /* un poco mas que la gravedad: subes despacio */
#define JET_VMAX      floattof32(0.07)
#define JET_CEIL      I2F(7)                /* hasta 7 unidades sobre el suelo */
static void fxDust(f32 x, f32 y, f32 z, int n, int strong);   /* v86 */
static int jetOn = 0;
static void movePlayer(f32 *px, f32 *pz, f32 *py, f32 *pvy, int *grounded,
                       int u, int r, int yaw, int jump)
{
    f32 gy;

    if (u || r) {
        int mang = (yaw + moveOffset(u, r)) & 0x7FFF;
        f32 spd = sprintNow ? SPRINT_SPEED : PLAYER_SPEED;
        f32 dx, dz;
        spd = spd * (100 + 12 * upLevel[PU_BOOTS]) / 100;       /* v56: botas */
        if (waterAt(*px, *pz) != W_NONE) spd = spd * 3 / 5;   /* v54: en el agua vas mas lento (v78: tambien en lo bajito del mar) */
        dx = mulf32(-sinLerp(mang), spd);
        dz = mulf32(-cosLerp(mang), spd);
        f32 g0 = terrainY(*px, *pz);

        if (terrainY(*px + dx, *pz + dz) - g0 <= MAX_CLIMB)      { *px += dx; *pz += dz; }
        else if (terrainY(*px + dx, *pz) - g0 <= MAX_CLIMB)      { *px += dx; }
        else if (terrainY(*px, *pz + dz) - g0 <= MAX_CLIMB)      { *pz += dz; }
    }
    clampWorld(px, pz);
    pushOutObstacles(px, pz, PLAYER_R, 0, OB_PLAYER);
    {                                                   /* v85: el porton de la entrada ya no se atraviesa */
        const f32 gx = I2F(EXIT_X), gz = I2F(RANCH_Z0 - 1);
        if (abs(*px - gx) < I2F(10) && abs(*pz - gz) < I2F(3)) {
            f32 rel = *py - terrainY(gx, gz), top = rel + floattof32(1.5);   /* pies y cabeza sobre el suelo del porton */
            int k;
            for (k = -1; k <= 1; k += 2) {              /* las bases de piedra y los postes */
                f32 cx = gx + k * (I2F(GATE_HALF) + floattof32(0.3));
                pushOutRect(px, pz, PLAYER_R, cx - floattof32(0.85), cx + floattof32(0.85), gz - floattof32(0.85), gz + floattof32(0.85));
            }
            if (top > floattof32(2.65) && rel < floattof32(3.75))           /* el letrero colgando */
                pushOutRect(px, pz, PLAYER_R, gx - floattof32(1.8), gx + floattof32(1.8), gz - floattof32(0.15), gz + floattof32(0.15));
            if (top > floattof32(3.77) && rel < floattof32(5.4))            /* los travesanos */
                pushOutRect(px, pz, PLAYER_R, gx - floattof32(8.2), gx + floattof32(8.2), gz - floattof32(0.32), gz + floattof32(0.32));
        }
    }
    gy = terrainY(*px, *pz);

    if (jump && *grounded) { *pvy = JUMP_VY; *grounded = 0; }
    jetOn = 0;
    if (jump && !*grounded && upLevel[PU_JET] > 0 && *pvy < JET_START && energy > 0 && !tired &&
        *py - gy < JET_CEIL) {                            /* v56: jetpack: mantener L en el aire */
        *pvy += JET_ACC;
        if (*pvy > JET_VMAX) *pvy = JET_VMAX;
        energy -= (upLevel[PU_JET] >= 2) ? 2 : 3;
        energyCool = ENERGY_COOL;
        if (energy <= 0) { energy = 0;  tired = 1; }
        jetOn = 1;
        if ((tick & 7) == 0) hudDirty = 1;
    }

    if (*grounded) {
        if (gy < *py - STEP_DOWN) { *grounded = 0; *pvy = 0; }   /* se cae de un borde */
        else *py = gy;
    }
    if (!*grounded) {
        *pvy += PLAYER_GRAV;
        *py  += *pvy;
        if (*py < gy) *py = gy;
        if (*py <= gy && *pvy <= 0) {
            if (*pvy < -floattof32(0.12) && gy >= WATER_Y) fxDust(*px, gy, *pz, 5, 1);   /* v86: polvito al aterrizar */
            *py = gy; *pvy = 0; *grounded = 1;
        }
    }
    if (caveRoof(*px, *pz)) {                             /* v57: en la cueva hay techo */
        f32 top = caveFloor + CAVE_CEIL_H - EYE_H - floattof32(0.45);
        if (*py > top) { *py = top;  if (*pvy > 0) *pvy = 0; }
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
        p->count = FOOD_IS_FRUIT(food) ? BERRY_MAX : 1;
        p->timer = BERRY_REGROW;
        p->plot = -1;
        return 1;
    }
    return 0;
}

/* v75: un arbol con fruta: el arbol (Obj) y la planta en el mismo lugar */
static int treeZone(int zn) { return zn == Z_REEF || zn == Z_MOSS || zn == Z_BEACH; }
static int treeFruitScale(int zn) { int v = TREE_VAR & 0x3FF; return (zn == Z_MOSS) ? 5734 + v * 4 : 4506 + v * 2 + v / 2; }
static int addTreePlant(f32 x, f32 z, f32 gy, int food)
{
    int i;
    Obj *o;
    if (numObjs >= MAX_OBJS) return 0;
    for (i = FIRST_WILD; i < MAX_PLANTS; i++) if (!plants[i].active) break;
    if (i >= MAX_PLANTS) return 0;
    addPlant(x, z, gy, food);
    plants[i].plot = PLANT_TREE;
    plants[i].count = TREE_FRUITS;
    o = &objs[numObjs++];
    o->x = x;  o->z = z;  o->gy = gy;
    o->kind = OBJ_TREE;
    o->var = TREE_VAR;
    o->r = mulf32(TREE_R, treeFruitScale(zoneAt(F2I(x), F2I(z)))) * 3 / 4;
    return 1;
}

/* Que comida silvestre crece en cada zona: la favorita de los slimes que viven ahi
 * sale en la mitad de las plantas de la zona, el resto es comida comun. */
static int wildFood(int zn, int isBush, unsigned q)
{
    int r = (int)((q >> 24) & 7);
    if (isBush) {
        if (zn == Z_REEF)   return (r < 4) ? F_LUNA : F_BAYA;
        if (zn == Z_QUARRY) return (r < 4) ? F_MORA : F_BAYA;
        if (zn == Z_RUINS)  return (r < 4) ? F_NARANJA : F_BAYA;
        if (zn == Z_BEACH)  return (r < 3) ? F_NARANJA : F_BAYA;
        return F_BAYA;
    }
    if (zn == Z_MOSS) return (r < 3) ? F_CALABAZA : (r < 6) ? F_PEPINO : F_RAIZ;
    return F_RAIZ;
}

/* v54: tamanos. Los arboles ya son mas altos que tu (Emi: "da atmosfera ver cosas mas grandes que tu"):
 * en el Denso Verde 1.4 a 2.4 veces el tamano de antes, en lo demas 1.1 a 1.7. 1 de cada 4 rocas es un penasco. */
static int treeScale(const Obj *o)
{
    int zn = zoneAt(F2I(o->x), F2I(o->z)), v = o->var & 0x3FF;
    return (zn == Z_MOSS) ? 5734 + v * 4 : 4506 + v * 2 + v / 2;
}
static int rockBig(const Obj *o) { return ((o->var >> 8) & 3) == 0; }

/* v56: vetas. Cada una da VEIN_CHARGES recursos al dia; las que ya aspiraste se anotan aqui
 * (por la clave de su trozo) y se rellenan a medianoche. */
#define VEIN_CHARGES  3
#define VEIN_KEYS     48
#define VEIN_FRAMES   45                    /* aspirando una veta: cada 0.75 s sale un recurso */
#define VEIN_RANGE    I2F(4)
static int veinKey[VEIN_KEYS], veinTaken[VEIN_KEYS], veinKeys = 0, veinNext = 0;
static int veinPull = 0, veinPullObj = -1;
static int veinFind(int key)
{
    int i;
    for (i = 0; i < veinKeys; i++) if (veinKey[i] == key) return i;
    return -1;
}
static int veinLeft(const Obj *o)
{
    int k = veinFind(VEIN_KEY(o));
    return VEIN_CHARGES - (k >= 0 ? veinTaken[k] : 0);
}
static void veinTake(const Obj *o)
{
    int k = veinFind(VEIN_KEY(o));
    if (k < 0) {
        if (veinKeys < VEIN_KEYS) k = veinKeys++;
        else { k = veinNext;  veinNext = (veinNext + 1) % VEIN_KEYS; }   /* lleno: se olvida la mas vieja */
        veinKey[k] = VEIN_KEY(o);  veinTaken[k] = 0;
    }
    veinTaken[k]++;
}
static void veinsRefill(void) { veinKeys = 0;  veinNext = 0; }

/* Que recurso hay en la zona (o -1). La playa: conchas, y coral cerca del agua */
static int zoneRes(int zn, f32 x, f32 z, unsigned hv)
{
    if (zn == Z_QUARRY) return R_PIEDRA;
    if (zn == Z_MOSS)   return R_RESINA;
    if (zn == Z_RUINS)  return R_PIEZA;
    if (zn == Z_BEACH)  return (terrainY(x, z) < floattof32(0.5) && (hv & 0x100)) ? R_CORAL : R_CONCHA;
    return -1;
}

#define CAVE_VEINS 6
static const short caveVein[CAVE_VEINS][2] = { { 22, -139 }, { 26, -143 }, { 30, -146 }, { 42, -144 }, { 44, -137 }, { 37, -134 } };

/* Genera de nuevo lo que hay en los 5 x 5 trozos alrededor del trozo (cx, cz) */
static void addDecoTree(int cx, int cz);
static void rebuildChunks(int cx, int cz)
{
    int a, b, k, i;

    numObjs = 0;  objOrdN = -1;                          /* v80: el orden se rehace */
    veinPullObj = -1;  veinPull = 0;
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
            if (zn == Z_REEF) {
                nVeg  = ((h >> 9) % 2 == 0) ? 1 + (int)((h >> 12) & 1) : 0;
                nBush = ((h >> 6) % 2 == 0) ? 1 : 0;           /* Lunas */
            } else if (zn == Z_MOSS) {
                nVeg  = 1 + (int)((h >> 12) & 1);              /* Calabazas y Pepinos */
                nBush = ((h >> 6) % 4 == 0) ? 1 : 0;
            } else if (zn == Z_QUARRY) {
                nBush = ((h >> 6) % 2 == 0) ? 1 : 0;           /* Moras */
                nVeg  = ((h >> 9) % 12 == 0) ? 1 : 0;
            } else if (zn == Z_RUINS) {
                nBush = ((h >> 6) % 4 != 3) ? 1 + (int)((h >> 13) & 1) : 0;   /* Naranjas */
                nVeg  = ((h >> 9) % 12 == 0) ? 1 : 0;
            } else if (zn == Z_BEACH) {                        /* v54: palmeras, rocas y algun arbusto */
                nTree = 1 + (int)((h >> 14) & 1);
                nRock = 1 + (int)((h >> 3) & 1);
                nBush = ((h >> 6) % 3 == 0) ? 1 : 0;
            }
            if (zn == Z_REEF) { nRock += nTree; nTree = ((h >> 15) % 3 == 0) ? 1 : 0; }   /* llanuras: rocas y algun arbol grande suelto */
            if (zn == Z_QUARRY) { nRock += nTree; nTree = 0; }
            if (zn == Z_MOSS) nTree = 6 + (int)((h >> 16) % 3);    /* v54: el Denso Verde, denso de verdad */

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
                if (terrainY(x, z) < WATER_Y + floattof32(0.25)) continue;   /* v54: nada en el agua ni en su orilla */
                if (inPassage(x, z)) continue;
                if (caveArea(x, z)) continue;                    /* v57: la cueva y su montana van limpias */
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
                    if (isRock && rockBig(o)) o->r = mulf32(o->r, floattof32(1.8));   /* v54: peñascos */
                    if (!isRock) o->r = mulf32(TREE_R, treeScale(o)) * 3 / 4;
                } else {
                    int zz = zoneAt(F2I(x), F2I(z)), fd = wildFood(zz, isBush, q);
                    if (isBush && FOOD_IS_FRUIT(fd) && treeZone(zz)) addTreePlant(x, z, gy, fd);   /* v75 */
                    else addPlant(x, z, gy, fd);
                }
            }
            /* v56: una veta de recursos en 2 de cada 3 trozos de las zonas que tienen */
            {
                unsigned hv = hash2(a, b, 29);
                int t;
                if (zn == Z_QUARRY || zn == Z_MOSS || zn == Z_RUINS || zn == Z_BEACH) {
                    for (t = 0; t < 4 && (hv % 3) != 0; t++) {
                        unsigned q = hash2(a * 7 + t, b * 5 + t, 31);
                        f32 x = I2F(a * 16 + 2 + (int)(q % 12)) + (int)((q >> 4) & 0xFF) * 16;
                        f32 z = I2F(b * 16 + 2 + (int)((q >> 12) % 12)) + (int)((q >> 16) & 0xFF) * 16;
                        f32 gy;
                        int res, zz = zoneAt(F2I(x), F2I(z));
                        Obj *o;
                        if (numObjs >= MAX_OBJS) break;
                        if (zz != zn || inRanchM(x, z, 3) || inPassage(x, z) || mountDist(F2I(x), F2I(z)) > 0 || caveArea(x, z)) continue;
                        gy = terrainY(x, z);
                        if (gy < WATER_Y + floattof32(0.2) || abs(terrainY(x + I2F(1), z) - gy) > floattof32(0.6)) continue;
                        if (tooClose(x, z, floattof32(2.4))) continue;
                        res = zoneRes(zn, x, z, hv);
                        o = &objs[numObjs++];
                        o->x = x;  o->z = z;  o->gy = gy;
                        o->kind = OBJ_VEIN;
                        o->var = res | (int)((q >> 24) & 0xF8) | ((((a & 0xFF) << 8) | (b & 0xFF)) << 8);
                        o->r = floattof32(0.6);
                        break;
                    }
                }
            }
        }
    }
    addDecoTree(cx, cz);                                  /* v74 */
    /* v57: las vetas de cristal de la cueva (siempre en el mismo lugar; su clave no choca con la de un trozo) */
    if (abs(cx * 16 + 8 - CAVE_CX) < 56 && abs(cz * 16 + 8 - CAVE_CZ) < 56)
        for (k = 0; k < CAVE_VEINS && numObjs < MAX_OBJS; k++) {
            Obj *o = &objs[numObjs++];
            o->x = I2F(caveVein[k][0]);  o->z = I2F(caveVein[k][1]);  o->gy = terrainY(o->x, o->z);
            o->kind = OBJ_VEIN;
            o->var = R_CRISTAL | (k << 4) | ((((0xC0 + k) << 8) | 0xC0) << 8);
            o->r = floattof32(0.6);
        }
}

/* v74: el arbol de sombra de la terraza (no sale del azar: se pone siempre en el mismo lugar) */
static void addDecoTree(int cx, int cz)
{
    Obj *o;
    if (!TERRACE_DECO || numObjs >= MAX_OBJS) return;    /* v83: quitado */
    if (DECO_TREE_X < (cx - CHUNK_R) * 16 || DECO_TREE_X >= (cx + CHUNK_R + 1) * 16 ||
        DECO_TREE_Z < (cz - CHUNK_R) * 16 || DECO_TREE_Z >= (cz + CHUNK_R + 1) * 16) return;
    o = &objs[numObjs++];
    o->x = I2F(DECO_TREE_X);  o->z = I2F(DECO_TREE_Z);  o->gy = terrainY(o->x, o->z);
    o->kind = OBJ_TREE;
    o->var = 900;                                         /* grande (x1.6) */
    o->r = mulf32(TREE_R, treeScale(o)) * 3 / 4;
}

/* Parcelas del rancho: al empezar todas estan libres */
static void initPlots(void)
{
    int i;
    for (i = 0; i < MAX_PLANTS; i++) plants[i].active = 0;
    for (i = 0; i < NUM_PLOTS; i++) plotType[i] = PLOT_EMPTY;
    memset(siloAmt, 0, sizeof(siloAmt));
    memset(plotUp, 0, sizeof(plotUp));
    memset(feedAmt, 0, sizeof(feedAmt));  memset(feedKind, 0, sizeof(feedKind));
    memset(colAmt, 0, sizeof(colAmt));    memset(colKind, 0, sizeof(colKind));
    memset(coopStock, 0, sizeof(coopStock));             /* v60 */
    nearMach = -1;
    heldLargo = -1;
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
        p->gy = terrainY(p->x, p->z);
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

/* Opciones del menu de una parcela ocupada */
static void buildMenu(int plot)
{
    int i;
    menuCount = 0;  menuConfirm = 0;
    switch (plotType[plot]) {
    case PLOT_CORRAL:
        for (i = 0; i < NUM_UPS; i++) menuAct[menuCount++] = i;
        break;
    case PLOT_GARDEN:
        menuAct[menuCount++] = ACT_IRRIG;
        menuAct[menuCount++] = ACT_SOIL;
        menuAct[menuCount++] = ACT_DELCROP;
        break;
    default:
        break;
    }
    menuAct[menuCount++] = ACT_DEMOLISH;
}

/* Cuanta cosecha da un huerto y cuanto tarda en rebrotar cada una */
/* v68: siempre 16 piezas (matas o frutas); con Tierra nutritiva cada pieza da 2 */
static int gardenCap(int plot) { (void)plot;  return GARDEN_SPOTS; }
static int gardenYield(int plot) { return (plotUp[plot] & UP_SOIL) ? 2 : 1; }

/* Hace una accion del menu (mejora, quitar cultivo o demoler). 0 = listo, 1 = falta dinero, 2 = no se puede */
static int tryUpgrade(int plot, int act)
{
    if (plot < 0 || plot >= NUM_PLOTS || plotType[plot] == PLOT_EMPTY) return 2;
    if (act < 0 || act >= NUM_ACTS) return 2;
    if (act < NUM_UPS) {
        if (plotType[plot] != PLOT_CORRAL) return 2;
    } else if (act == ACT_IRRIG || act == ACT_SOIL) {
        if (plotType[plot] != PLOT_GARDEN) return 2;
    } else if (act == ACT_DELCROP) {
        if (plotType[plot] != PLOT_GARDEN || plants[plot * SPOTS_PER].stage == 0) return 2;
    }
    if (act <= ACT_SOIL && (plotUp[plot] & (1 << act))) return 2;
    if (money < upCost[act]) return 1;
    money -= upCost[act];
    if (act <= ACT_SOIL) {
        plotUp[plot] |= (1 << act);
    } else if (act == ACT_DELCROP) {
        Plant *p = &plants[plot * SPOTS_PER];
        p->stage = 0;  p->count = 0;  p->timer = 0;  p->food = 0;
    } else {                                              /* demoler */
        if (plotType[plot] == PLOT_GARDEN) plants[plot * SPOTS_PER].active = 0;
        memset(siloAmt[plot], 0, sizeof(siloAmt[plot]));
        feedAmt[plot] = 0;  colAmt[plot][0] = colAmt[plot][1] = 0;
        coopStock[plot] = 0;                             /* v60 */
        plotType[plot] = PLOT_EMPTY;
        plotUp[plot] = 0;
    }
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
        f32 dz = pz - (I2F(plotCZ[i]) - plotFl(i) * BTN_DZ);
        if (PLOT_LOCKED(i)) continue;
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

        if (p->plot >= 0) {                         /* huerto: el irrigador dobla la velocidad */
            int dec = (plotUp[p->plot] & UP_IRRIG) ? 2 : 1;
            if (p->stage == 1) {
                p->timer -= dec;
                if (p->timer <= 0) {                /* v60: la primera cosecha sale completa */
                    p->stage = 2;
                    p->count = gardenCap(p->plot);
                    p->timer = 0;                   /* v68: en un huerto listo, timer = piezas ya cosechadas (bits) */
                }
            }
            /* v60: ya no rebrota de a uno: se vuelve a llenar a las 6:00 (y a las 18:00 con irrigador), ver ranchRefill */
            continue;
        }

        if (p->stage == 1) {
            if (--p->timer <= 0) {
                p->stage = 2;
                p->count = FOOD_IS_FRUIT(p->food) ? FRUIT_MAX(p) : 1;
                p->timer = BERRY_REGROW;
            }
        } else if (p->stage == 2) {
            if (FOOD_IS_FRUIT(p->food) && p->count < FRUIT_MAX(p)) {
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
static int capOf(int kind) { return IS_WATER(kind) ? TANK_CAP : STACK_MAX; }   /* v57: el agua cabe segun el tanque */
static int findSlot(int kind)
{
    int i;
    if (IS_WATER(kind) && upLevel[PU_TANK] == 0) return -1;   /* sin tanque no se puede cargar agua */
    for (i = 0; i < NUM_SLOTS; i++)
        if (slots[i].count > 0 && slots[i].item == kind && slots[i].count < capOf(kind))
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
        if (slimes[i].active && !IS_AMAL(slimes[i].type) && slimes[i].hunger >= HUNGER_EAT) n++;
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

static void newMarketDay(void);
static void ranchRefill(int evening);

/* Avanza el reloj y calcula la luz y el color del cielo */
static int dayLightK = 32, daySkyR = 14, daySkyG = 24, daySkyB = 31;
static void updateDayNight(void)
{
    int h10, t, warm;       /* h10: hora * 10 */

    dayClock++;
    if (dayClock >= DAY_FRAMES) { dayClock = 0;  newMarketDay(); }   /* medianoche: precios del dia nuevo */
    if (dayClock == 6 * HOUR_FRAMES) ranchRefill(0);                    /* v60: amanece: huertos y nidos llenos */
    else if (dayClock == 18 * HOUR_FRAMES) ranchRefill(1);              /* v60: tarde: otra vez los que tienen irrigador */
    h10 = clockMinutes() / 6;

    if (h10 < 40)        t = 0;                                   /* noche */
    else if (h10 < 90)   t = (h10 - 40) * 32 / 50;                /* amanecer largo (4:00 a 9:00) */
    else if (h10 < 170)  t = 32;                                  /* dia */
    else if (h10 < 210)  t = 32 - (h10 - 170) * 32 / 40;          /* atardecer (17:00 a 21:00) */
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
    dayLightK = lightK;  daySkyR = skyR;  daySkyG = skyG;  daySkyB = skyB;   /* v57: la cueva oscurece a partir de esto */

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
        if (!it->active || it->sucked || it->kind < ITEM_FOOD0 || IS_RES(it->kind) || IS_WATER(it->kind)) continue;   /* v56: los recursos van al taller */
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

/* ------------------------------------------------------------------ */
/* Pantalla de abajo con decorado (v32)                                */
/* Debajo del texto hay un dibujo de 256x192 (capa BG3 de la pantalla  */
/* de abajo, 8 bits por pixel). Todo (dibujo y texto) se prepara en la */
/* memoria durante el cuadro (uiBuf, uiMap) y uiPresent() lo copia a   */
/* la pantalla al empezar el VBlank: asi no parpadea.                  */
/* El dibujo solo se rehace si cambia algo que se ve en el (uiBegin).  */
/* ------------------------------------------------------------------ */
#define UI_W  256
#define UI_H  192
static u8   uiBuf[UI_W * UI_H] __attribute__((aligned(32)));     /* lo que se esta dibujando */
static u8   uiShadow[UI_W * UI_H] __attribute__((aligned(32)));  /* lo que ya esta en la pantalla */
static u8   uiBack[UI_W * UI_H] __attribute__((aligned(32)));    /* el fondo del estilo (se hace una vez) */
static int  uiBackOf = -1;                  /* estilo del que es uiBack */
static u16  uiMap[32 * 24] __attribute__((aligned(32)));         /* el texto: letra | color << 12 */
static u16 *uiConMap = NULL;                /* el mapa de la consola en la VRAM */
static u16 *uiVram = NULL;
static int  uiDraw = 1;                     /* 0: el dibujo no cambia, no se toca */
static int  uiSig[24], uiSigLen = -1;       /* "firma" de lo que se ve en el dibujo */
static u8   uiRowOn[UI_H];                  /* 1 = esta fila se redibuja (redibujo parcial) */
static int  uiSelY0 = 0, uiSelY1 = 0;       /* filas de la opcion elegida la vez anterior */
static short uiRun[UI_H][2];                /* tramos de filas que cambiaron (para copiar en el VBlank) */
static int  uiRuns = 0, uiPending = 0;
static int  uiTheme = 0;                    /* 0 madera, 1 slime, 2 vacaspirante */
#define UI_THEMES 3

/* Colores del dibujo. Cada numero "logico" va a una entrada de la paleta que no usa el texto
 * (el texto usa las entradas 15, 31, 47... = 16*p + 15). */
#define C_(n)  ((u8)(1 + (n) + ((n) + 1) / 15))
enum {
    UC_BG0 = 0,  UC_BGL0 = 8,                 /* fondo: 8 tonos de arriba a abajo y 8 un poco mas claros */
    UC_PANEL = 16, UC_BORDER, UC_SHADE, UC_CARD, UC_SEL, UC_BTN, UC_BTNB, UC_BAR, UC_BARBK, UC_TAB,
    UC_WHITE, UC_BLACK, UC_COIN, UC_COINL, UC_COIND, UC_BOLT, UC_DECO, UC_DECO2, UC_MOUTH, UC_OFF,
    UC_FOOD0 = 50, UC_FOODD0 = 59,             /* v76: los slimes se pasaron al final (ya son 8) */
    UC_MAP0 = 68,                             /* mapa (v45): 8 tipos de suelo x 2 tonos */
    UC_FOG0 = 90, UC_FOG1, UC_HOUSE, UC_MKT, UC_PLOT, UC_RES0, UC_RESD0 = UC_RES0 + NUM_RES, UC_SLIME0 = UC_RESD0 + NUM_RES, UC_SLIMED0 = UC_SLIME0 + NUM_TYPES, UC_TALLER = UC_SLIMED0 + NUM_TYPES, UC_N      /* v54: 11 tipos de suelo (68..89) */
};
#define TX_NORMAL  0                        /* colores del texto = paletas 0..7 de la consola */
#define TX_ACCENT  1
#define TX_DIM     2
#define TX_ONSEL   3
#define TX_ONTAB   4
#define TX_WARN    5
#define TX_GOOD    6
#define TX_WHITE   7

typedef struct {
    const char *name;
    u8 pat;                                   /* 0 pasto, 1 burbujas, 2 cuadricula */
    u8 bg0[3], bg1[3], panel[3], border[3], shade[3], card[3], sel[3], btn[3], btnb[3], bar[3], deco[3], deco2[3];
    u8 txt[8][3];                             /* normal, resaltado, tenue, sobre seleccion, sobre pestana, aviso, bien, blanco */
} UiTheme;

static const UiTheme uiThemes[UI_THEMES] = {
    { "Madera", 0,
      {12, 21, 9}, {7, 15, 6}, {11, 7, 4}, {26, 21, 12}, {15, 9, 5}, {14, 9, 5}, {29, 23, 8},
      {26, 9, 7}, {31, 26, 15}, {15, 27, 12}, {30, 26, 18}, {5, 12, 4},
      { {31, 30, 27}, {31, 26, 12}, {26, 23, 18}, {7, 4, 2}, {8, 4, 2}, {31, 12, 10}, {16, 30, 12}, {31, 31, 31} } },
    { "Slime", 1,
      {18, 15, 26}, {11, 17, 27}, {5, 5, 11}, {31, 17, 25}, {7, 8, 15}, {7, 7, 15}, {31, 17, 25},
      {31, 13, 22}, {31, 27, 30}, {15, 30, 25}, {28, 27, 31}, {31, 31, 31},
      { {31, 31, 31}, {31, 25, 29}, {23, 24, 30}, {6, 2, 6}, {6, 2, 6}, {31, 14, 14}, {14, 31, 22}, {31, 31, 31} } },
    { "Vacaspirante", 2,
      {1, 3, 6}, {1, 2, 4}, {2, 4, 8}, {8, 27, 30}, {3, 6, 11}, {2, 5, 10}, {8, 27, 30},
      {4, 15, 20}, {15, 30, 31}, {12, 30, 20}, {31, 31, 31}, {3, 5, 8},
      { {27, 31, 31}, {31, 27, 12}, {15, 22, 25}, {1, 3, 5}, {1, 3, 5}, {31, 12, 10}, {12, 31, 20}, {31, 31, 31} } }
};

/* colores del mapa: montana baja, montana alta, arena, pasto del rancho, terraza, musgo, cantera, ruinas (2 tonos) */
static const u8 mapCol[22][3] = {
    {12, 10,  8}, {10,  8,  7},  {20, 19, 18}, {17, 16, 15},  {26, 20, 10}, {24, 18,  9},  { 8, 21,  7}, { 7, 19,  6},
    {19, 17, 12}, {17, 15, 10},  { 4, 17,  9}, { 3, 15,  8},  {10, 14, 23}, { 9, 12, 20},  {13, 18, 14}, {11, 16, 12},
    {29, 26, 17}, {27, 24, 15},  { 9, 20, 28}, { 8, 18, 26},  { 4, 10, 21}, { 3,  9, 19}    /* v54: playa, agua, mar */
};

static void uiPal(int n, int r, int g, int b)
{
    if (r > 31) r = 31;
    if (g > 31) g = 31;
    if (b > 31) b = 31;
    BG_PALETTE_SUB[C_(n)] = RGB15(r, g, b);
}
#define uiPal3(n, c)  uiPal(n, (c)[0], (c)[1], (c)[2])

/* Pone los colores del estilo elegido (dibujo y texto) */
static void uiSetTheme(int t)
{
    const UiTheme *th;
    int i;
    uiTheme = (t < 0 || t >= UI_THEMES) ? 0 : t;
    th = &uiThemes[uiTheme];
    for (i = 0; i < 8; i++) {
        int r = th->bg0[0] + (th->bg1[0] - th->bg0[0]) * i / 7;
        int g = th->bg0[1] + (th->bg1[1] - th->bg0[1]) * i / 7;
        int b = th->bg0[2] + (th->bg1[2] - th->bg0[2]) * i / 7;
        uiPal(UC_BG0 + i, r, g, b);
        uiPal(UC_BGL0 + i, r + (th->pat == 2 ? 2 : 1), g + 2, b + (th->pat == 2 ? 3 : 1));
    }
    uiPal3(UC_PANEL, th->panel);   uiPal3(UC_BORDER, th->border);  uiPal3(UC_SHADE, th->shade);
    uiPal3(UC_CARD, th->card);     uiPal3(UC_SEL, th->sel);        uiPal3(UC_BTN, th->btn);
    uiPal3(UC_BTNB, th->btnb);     uiPal3(UC_BAR, th->bar);        uiPal3(UC_TAB, th->border);
    uiPal3(UC_DECO, th->deco);     uiPal3(UC_DECO2, th->deco2);
    uiPal(UC_BARBK, 3, 3, 4);      uiPal(UC_WHITE, 31, 31, 31);    uiPal(UC_BLACK, 0, 0, 0);
    uiPal(UC_COIN, 31, 26, 7);     uiPal(UC_COINL, 31, 31, 25);    uiPal(UC_COIND, 23, 16, 2);
    uiPal(UC_BOLT, 31, 28, 10);    uiPal(UC_MOUTH, 12, 3, 6);      uiPal(UC_OFF, 12, 12, 13);
    for (i = 0; i < NUM_TYPES; i++) {
        uiPal(UC_SLIME0 + i, slimeCol[i][0], slimeCol[i][1], slimeCol[i][2]);
        uiPal(UC_SLIMED0 + i, slimeCol[i][0] / 2, slimeCol[i][1] / 2, slimeCol[i][2] / 2);
    }
    for (i = 0; i < NUM_FOODS; i++) {
        uiPal(UC_FOOD0 + i, foodCol[i][0], foodCol[i][1], foodCol[i][2]);
        uiPal(UC_FOODD0 + i, foodCol[i][0] * 6 / 10, foodCol[i][1] * 6 / 10, foodCol[i][2] * 6 / 10);
    }
    for (i = 0; i < 22; i++)                                  /* colores del mapa (no cambian con el estilo) */
        uiPal(UC_MAP0 + i, mapCol[i][0], mapCol[i][1], mapCol[i][2]);
    uiPal(UC_FOG0, 3, 4, 6);       uiPal(UC_FOG1, 5, 6, 9);
    uiPal(UC_HOUSE, 28, 8, 6);     uiPal(UC_MKT, 10, 31, 14);      uiPal(UC_PLOT, 22, 18, 11);  uiPal(UC_TALLER, 8, 18, 31);   /* v81: el taller (Mejoras) en el mapa */
    for (i = 0; i < NUM_RES; i++) {                           /* v56: recursos */
        uiPal(UC_RES0 + i, resCol[i][0], resCol[i][1], resCol[i][2]);
        uiPal(UC_RESD0 + i, resCol[i][0] / 2, resCol[i][1] / 2, resCol[i][2] / 2);
    }
    for (i = 0; i < 8; i++)                                   /* texto: paletas 0..7 de la consola */
        BG_PALETTE_SUB[i * 16 + 15] = RGB15(th->txt[i][0], th->txt[i][1], th->txt[i][2]);
    BG_PALETTE_SUB[15 * 16 + 15] = RGB15(th->txt[0][0], th->txt[0][1], th->txt[0][2]);   /* el color de siempre */
    BG_PALETTE_SUB[0] = RGB15(0, 0, 0);
}

static void uiPut(int x, int y, int c)
{
    if (uiDraw && (unsigned)x < UI_W && (unsigned)y < UI_H && uiRowOn[y]) uiBuf[y * UI_W + x] = C_(c);
}

static void uiFill(int x0, int y0, int x1, int y1, int c)       /* x1, y1 sin incluir */
{
    int y;
    if (!uiDraw) return;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > UI_W) x1 = UI_W;
    if (y1 > UI_H) y1 = UI_H;
    if (x1 <= x0) return;
    for (y = y0; y < y1; y++) if (uiRowOn[y]) memset(uiBuf + y * UI_W + x0, C_(c), x1 - x0);
}

/* Rectangulo con esquinas redondas (radio r), borde de bw pixeles y una franja "shade" arriba (-1 = sin).
 * Rapido: cada fila se llena con memset; solo las esquinas se calculan pixel por pixel. */
static void uiSpan(u8 *row, int x0, int x1, int c)
{
    if (x0 < 0) x0 = 0;
    if (x1 > UI_W) x1 = UI_W;
    if (x1 > x0) memset(row + x0, C_(c), x1 - x0);
}
static void uiRRect(int x0, int y0, int x1, int y1, int fill, int border, int r, int bw, int shade)
{
    int x, y, ri = r - bw;
    if (!uiDraw) return;
    for (y = y0; y < y1; y++) {
        int dy = (y < y0 + r) ? (y0 + r - y) : (y >= y1 - r) ? (y - (y1 - 1 - r)) : 0;
        int edge = (y < y0 + bw || y >= y1 - bw);
        int in = edge ? border : (shade >= 0 && y < y0 + bw + 2) ? shade : fill;
        u8 *row;
        if ((unsigned)y >= UI_H || !uiRowOn[y]) continue;
        row = uiBuf + y * UI_W;
        if (dy == 0) {                                        /* fila sin esquina: tres tramos */
            uiSpan(row, x0, x0 + bw, border);
            uiSpan(row, x0 + bw, x1 - bw, in);
            uiSpan(row, x1 - bw, x1, border);
            continue;
        }
        uiSpan(row, x0 + r, x1 - r, in);                      /* el medio de la fila */
        for (x = 0; x < r; x++) {                             /* las dos esquinas */
            int dx = r - x, d2 = dx * dx + dy * dy, c;
            if (d2 > r * r + r) continue;
            c = (x < bw || edge || d2 > ri * ri + ri) ? border : in;
            if ((unsigned)(x0 + x) < UI_W) row[x0 + x] = C_(c);
            if ((unsigned)(x1 - 1 - x) < UI_W) row[x1 - 1 - x] = C_(c);
        }
    }
}

/* Dibujito de 8x8: '.' transparente, '1'..'4' = colores c[0]..c[3] */
static void uiIcon(int x, int y, const char *const pat[8], const int c[4])
{
    int i, j;
    for (j = 0; j < 8; j++)
        for (i = 0; i < 8 && pat[j][i]; i++)
            if (pat[j][i] >= '1' && pat[j][i] <= '4') uiPut(x + i, y + j, c[pat[j][i] - '1']);
}

static const char *const IC_SLIME[8] = { "..1111..", ".111111.", "11111111", "13411341", "11111111", "11122111", ".111111.", "........" };
static const char *const IC_PLORT[8] = { "...3....", "..131...", ".11311..", "1111111.", ".11111..", "..111...", "...1....", "........" };
static const char *const IC_FRUIT[8] = { "....4...", "...4....", ".1131...", "1113111.", "1111111.", "1111112.", ".11112..", "........" };
static const char *const IC_VEG[8]   = { ".....44.", "....44..", "...111..", "..1131..", ".1111...", "1121....", "12......", "........" };
static const char *const IC_MEAT[8]  = { "..111...", ".11311..", ".111111.", "..11112.", "...112..", "...33...", "..3..3..", "........" };
static const char *const IC_COIN[8]  = { "..111...", ".12111..", "1211111.", "1111111.", "1111111.", ".11113..", "..333...", "........" };
static const char *const IC_BOLT[8]  = { "....11..", "...11...", "..11....", ".11111..", "...11...", "..11....", ".11.....", "........" };
static const char *const IC_CLOCK[8] = { "..111...", ".1...1..", "1..2..1.", "1..22.1.", "1.....1.", ".1...1..", "..111...", "........" };
static const char *const IC_HOUSE[8] = { "...1....", "..111...", ".11111..", "1111111.", ".12221..", ".12321..", ".12321..", "........" };

/* v56: recursos ('1' borde oscuro, '2' color, '3' brillo) */
static const char *const IC_RES[NUM_RES][8] = {
    { "........", "...11...", "..1221..", ".122321.", ".122221.", "..1221..", "...11...", "........" },   /* piedra */
    { "...1....", "..121...", "..121...", ".12221..", "1223221.", "1222221.", ".11111..", "........" },   /* resina */
    { "....1...", "...121..", "...131..", "..1221..", "..1321..", ".12221..", ".11111..", "........" },   /* cristal */
    { "........", "..1111..", ".123321.", "12323231", "12323231", ".122221.", "..1111..", "........" },   /* concha */
    { ".2...2..", ".2.2.2..", "..222.2.", "...2.22.", "...222..", "...12...", "..1111..", "........" },   /* coral */
    { "1111111.", "1222221.", "1233321.", "1232221.", "1233321.", "1222221.", "1111111.", "........" } }; /* pieza */
static const char *const IC_WATER[8] = { "...1....", "..121...", ".12221..", "1222221.", "1223221.", ".12221..", "..111...", "........" };
static const char *const IC_HEART[8] = { ".11.11..", "1221221.", "1222221.", "1222221.", ".12221..", "..121...", "...1....", "........" };
static const char *const IC_AMAL[8]  = { "1.1.1.1.", ".111111.", "13411341", "11111111", "13411111", "11222211", ".111111.", "........" };
static void uiSlimeIcon(int x, int y, int type)
{
    int c[4];
    c[0] = UC_SLIME0 + type;  c[1] = UC_MOUTH;  c[2] = UC_WHITE;  c[3] = UC_BLACK;
    uiIcon(x, y, IC_SLIME, c);
}

/* Icono de un objeto de la mochila (slime, comida o plort) */
static void uiItemIcon(int x, int y, int item)
{
    int c[4];
    if (IS_SLIME(item)) { uiSlimeIcon(x, y, item - ITEM_SLIME0); return; }
    if (IS_WATER(item)) {                                 /* v57 */
        c[0] = UC_RESD0 + R_CRISTAL;  c[1] = UC_RES0 + R_CRISTAL;  c[2] = UC_WHITE;  c[3] = UC_WHITE;
        uiIcon(x, y, IC_WATER, c);
        return;
    }
    if (IS_RES(item)) {                                   /* v56 */
        int r = item - ITEM_RES0;
        c[0] = UC_RESD0 + r;  c[1] = UC_RES0 + r;  c[2] = UC_WHITE;  c[3] = UC_WHITE;
        if (r == R_PIEZA) { c[0] = UC_OFF;  c[2] = UC_RESD0 + r; }
        uiIcon(x, y, IC_RES[r], c);
        return;
    }
    if (IS_PLORT(item)) {
        c[0] = UC_SLIME0 + item - ITEM_PLORT0;  c[1] = UC_SLIMED0 + item - ITEM_PLORT0;  c[2] = UC_WHITE;  c[3] = UC_WHITE;
        uiIcon(x, y, IC_PLORT, c);
        return;
    }
    c[0] = UC_FOOD0 + item - ITEM_FOOD0;  c[1] = UC_FOODD0 + item - ITEM_FOOD0;  c[2] = UC_WHITE;  c[3] = UC_BAR;
    if (FOOD_IS_MEAT(item - ITEM_FOOD0)) { c[2] = UC_WHITE; uiIcon(x, y, IC_MEAT, c); }
    else if (FOOD_IS_FRUIT(item - ITEM_FOOD0)) uiIcon(x, y, IC_FRUIT, c);
    else uiIcon(x, y, IC_VEG, c);
}

static void uiCoin(int x, int y)
{
    static const int c[4] = { UC_COIN, UC_COINL, UC_COIND, UC_COIND };
    uiIcon(x, y, IC_COIN, c);
}

/* El fondo de todo: degradado y el adorno de cada estilo */
static void uiBackground(void)
{
    int x, y, pat = uiThemes[uiTheme].pat;
    u8 *save;
    if (!uiDraw) return;
    if (uiBackOf == uiTheme) {                                /* ya hecho: se copia (solo las filas que tocan) */
        for (y = 0; y < UI_H; y++) if (uiRowOn[y]) memcpy(uiBuf + y * UI_W, uiBack + y * UI_W, UI_W);
        return;
    }
    memset(uiRowOn, 1, sizeof uiRowOn);                       /* fondo nuevo: todo */
    for (y = 0; y < UI_H; y++) {
        u8 *row = uiBuf + y * UI_W;
        int g = y * 8 / UI_H;
        u8 a = C_(UC_BG0 + g), b = C_(UC_BGL0 + g);
        if (pat == 0) {                                       /* pasto: cuadros de 8x8 */
            for (x = 0; x < UI_W; x++) row[x] = (((x >> 3) + (y >> 3)) & 1) ? a : b;
        } else if (pat == 2) {                                /* cuadricula cada 16 */
            if ((y & 15) == 0) memset(row, b, UI_W);
            else for (x = 0; x < UI_W; x++) row[x] = (x & 15) ? a : b;
        } else memset(row, a, UI_W);
    }
    if (pat == 0) {                                           /* matitas abajo */
        for (x = 0; x < UI_W; x += 5) {
            int h = 2 + (x * 7) % 4;
            for (y = 0; y < h; y++) uiPut(x, UI_H - 1 - y, UC_DECO2);
        }
    } else if (pat == 1) {                                    /* burbujas */
        static const short bub[7][3] = { {20, 30, 6}, {236, 60, 9}, {12, 150, 5}, {244, 170, 7}, {128, 186, 4}, {60, 100, 3}, {200, 120, 4} };
        int k;
        for (k = 0; k < 7; k++) {
            int bx = bub[k][0], by = bub[k][1], r = bub[k][2];
            for (y = by - r; y <= by + r; y++)
                for (x = bx - r; x <= bx + r; x++) {
                    int d2 = (x - bx) * (x - bx) + (y - by) * (y - by);
                    if (d2 <= r * r && d2 > (r - 1) * (r - 1)) uiPut(x, y, UC_DECO);
                }
            uiPut(bx - r / 2, by - r / 2, UC_WHITE);
        }
    }
    save = uiBuf;
    memcpy(uiBack, save, sizeof uiBack);
    uiBackOf = uiTheme;
}

/* Un panel con el adorno del estilo */
static void uiPanel(int x0, int y0, int x1, int y1)
{
    int pat = uiThemes[uiTheme].pat;
    uiRRect(x0, y0, x1, y1, UC_PANEL, UC_BORDER, 4, 2, UC_SHADE);
    if (pat == 0) {                                           /* clavitos */
        uiFill(x0 + 4, y0 + 4, x0 + 6, y0 + 6, UC_DECO);  uiFill(x1 - 6, y0 + 4, x1 - 4, y0 + 6, UC_DECO);
        uiFill(x0 + 4, y1 - 6, x0 + 6, y1 - 4, UC_DECO);  uiFill(x1 - 6, y1 - 6, x1 - 4, y1 - 4, UC_DECO);
    } else if (pat == 1) {                                    /* gotitas de slime bajo el borde */
        int x, k;
        for (x = x0 + 10; x < x1 - 10; x += 23) {
            int L = 3 + (x * 5) % 5;
            for (k = 0; k < L; k++) {
                uiPut(x, y1 - 1 + k, UC_BORDER);
                if (k < L - 1) { uiPut(x - 1, y1 - 1 + k, UC_BORDER); uiPut(x + 1, y1 - 1 + k, UC_BORDER); }
            }
        }
    } else {                                                  /* esquinas de pantalla */
        int k;
        for (k = 0; k < 7; k++) {
            uiPut(x0 + k, y0 + 2, UC_DECO);  uiPut(x0 + 2, y0 + k, UC_DECO);
            uiPut(x1 - 1 - k, y0 + 2, UC_DECO);  uiPut(x1 - 3, y0 + k, UC_DECO);
            uiPut(x0 + k, y1 - 3, UC_DECO);  uiPut(x0 + 2, y1 - 1 - k, UC_DECO);
            uiPut(x1 - 1 - k, y1 - 3, UC_DECO);  uiPut(x1 - 3, y1 - 1 - k, UC_DECO);
        }
    }
}

/* Pestana para el titulo de un panel: la caja va aqui y el texto se escribe encima con uiText(..., TX_ONTAB, ...) */
static void uiTab(int col, int row, int len)
{
    uiRRect(col * 8 - 5, row * 8 - 3, (col + len) * 8 + 5, row * 8 + 9, UC_TAB, UC_BORDER, 3, 1, -1);
}

/* Tarjeta de una fila de lista (el texto va en la fila "row"); sel = elegida */
static void uiCard(int row, int x0, int x1, int sel)
{
    uiRRect(x0, row * 8 - 3, x1, row * 8 + 11, sel ? UC_SEL : UC_CARD, sel ? UC_SEL : UC_SHADE, 3, 1, -1);
}

/* Boton grande (el texto va en la fila "row") */
static void uiButton(int row, int x0, int x1)
{
    uiRRect(x0, row * 8 - 7, x1, row * 8 + 15, UC_BTN, UC_BTNB, 6, 2, -1);
}

/* Barra de 0..num/den */
static void uiBar(int x0, int y0, int x1, int y1, int num, int den, int col)
{
    int w;
    uiRRect(x0, y0, x1, y1, UC_BARBK, UC_BORDER, 2, 1, -1);
    if (den <= 0) return;
    w = (x1 - x0 - 4) * num / den;
    if (w > 0) uiFill(x0 + 2, y0 + 2, x0 + 2 + w, y1 - 2, col);
}

/* Letras grandes del titulo (5x7, propias), con contorno */
static const char *const LOGO_CH = "SLIMERANCHD";
static const unsigned char LOGO_FONT[11][7] = {
    {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E},   /* S */
    {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F},   /* L */
    {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x1F},   /* I */
    {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11},   /* M */
    {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F},   /* E */
    {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11},   /* R */
    {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11},   /* A */
    {0x11, 0x19, 0x15, 0x15, 0x13, 0x11, 0x11},   /* N */
    {0x0F, 0x10, 0x10, 0x10, 0x10, 0x10, 0x0F},   /* C */
    {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11},   /* H */
    {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E}    /* D */
};
static int logoBit(const char *s, int sc, int px, int py)    /* pixel (px,py) del texto escalado */
{
    int ci = px / (6 * sc), gx = (px % (6 * sc)) / sc, gy = py / sc;
    const char *p;
    if (px < 0 || py < 0 || gy >= 7 || gx >= 5 || ci >= (int)strlen(s) || s[ci] == ' ') return 0;
    p = strchr(LOGO_CH, s[ci]);
    if (!p) return 0;
    return (LOGO_FONT[p - LOGO_CH][gy] >> (4 - gx)) & 1;
}
/* Pinta un texto con las letras del logo. put(x, y, que): 0 relleno de arriba, 1 relleno de abajo, 2 contorno, 3 sombra */
static void logoPaint(int x, int y, const char *s, int sc, void (*put)(int, int, int))
{
    int w = (int)strlen(s) * 6 * sc, h = 7 * sc, px, py;
    for (py = -2; py < h + 5; py++)
        for (px = -2; px < w + 4; px++) {
            if (logoBit(s, sc, px, py)) put(x + px, y + py, py < h / 2 ? 0 : 1);
            else if (logoBit(s, sc, px - 2, py) || logoBit(s, sc, px + 2, py) || logoBit(s, sc, px, py - 2) ||
                     logoBit(s, sc, px, py + 2) || logoBit(s, sc, px - 1, py - 1) || logoBit(s, sc, px + 1, py + 1) ||
                     logoBit(s, sc, px - 1, py + 1) || logoBit(s, sc, px + 1, py - 1) || logoBit(s, sc, px - 2, py - 2) ||
                     logoBit(s, sc, px, py - 3))
                put(x + px, y + py, 2);
            else if (logoBit(s, sc, px - 2, py - 5) || logoBit(s, sc, px - 3, py - 4))
                put(x + px, y + py, 3);
        }
}
static int uiLogoC[4];
static void uiLogoPut(int x, int y, int k) { if (k < 3) uiPut(x, y, uiLogoC[k]); }
static void uiLogo(int x, int y, const char *s, int sc, int top, int bottom, int edge)
{
    int k, any = 0;
    if (!uiDraw) return;
    for (k = y - 3; k < y + 7 * sc + 6; k++) if ((unsigned)k < UI_H && uiRowOn[k]) any = 1;
    if (!any) return;                                         /* el logo no esta en las filas a redibujar */
    uiLogoC[0] = top;  uiLogoC[1] = bottom;  uiLogoC[2] = edge;
    logoPaint(x, y, s, sc, uiLogoPut);
}

/* Empieza una pantalla.
 *  uiDyn(k, valor, y0, y1): una parte que cambia seguido (la opcion elegida, la barra de energia...)
 *      y las filas de pantalla que ocupa. Se llama ANTES de uiBegin, una vez por parte (k = 0, 1...).
 *  uiBegin(n, ...): todo lo demas que cambia el DIBUJO (no el texto).
 *  - si algo de uiBegin cambio, se redibuja todo;
 *  - si solo cambio alguna parte de uiDyn, solo se redibujan sus filas (las de antes y las de ahora);
 *  - si nada cambio, el dibujo no se toca (uiDraw = 0). */
#define UI_DYN 4
static int uiDynN = 0, uiDynV[UI_DYN], uiDynY0[UI_DYN], uiDynY1[UI_DYN];
static int uiDynLV[UI_DYN], uiDynLY0[UI_DYN], uiDynLY1[UI_DYN];
static void uiSetRows(int y0, int y1)
{
    int y;
    if (y0 < 0) y0 = 0;
    if (y1 > UI_H) y1 = UI_H;
    for (y = y0; y < y1; y++) uiRowOn[y] = 1;
}
static void uiDyn(int k, int value, int y0, int y1)
{
    if (k >= UI_DYN) return;
    uiDynV[k] = value;  uiDynY0[k] = y0;  uiDynY1[k] = y1;
    if (k >= uiDynN) uiDynN = k + 1;
}
static void uiBegin(int n, ...)
{
    int sig[24], i, same;
    va_list ap;
    va_start(ap, n);
    for (i = 0; i < n && i < 21; i++) sig[i] = va_arg(ap, int);
    va_end(ap);
    sig[i++] = uiTheme;
    sig[i++] = uiDynN;
    n = i;
    same = (n == uiSigLen && memcmp(sig, uiSig, n * sizeof(int)) == 0);
    if (!same) {                                              /* otra pantalla o cambio algo: todo */
        uiDraw = 1;
        memset(uiRowOn, 1, sizeof uiRowOn);
    } else {
        uiDraw = 0;
        memset(uiRowOn, 0, sizeof uiRowOn);
        for (i = 0; i < uiDynN; i++)
            if (uiDynV[i] != uiDynLV[i] || uiDynY0[i] != uiDynLY0[i] || uiDynY1[i] != uiDynLY1[i]) {
                uiDraw = 1;                                   /* solo las filas de esta parte */
                uiSetRows(uiDynLY0[i], uiDynLY1[i]);
                uiSetRows(uiDynY0[i], uiDynY1[i]);
            }
    }
    for (i = 0; i < uiDynN; i++) { uiDynLV[i] = uiDynV[i];  uiDynLY0[i] = uiDynY0[i];  uiDynLY1[i] = uiDynY1[i]; }
    uiDynN = 0;
    memcpy(uiSig, sig, n * sizeof(int));
    uiSigLen = n;
    for (i = 0; i < 32 * 24; i++) uiMap[i] = ' ';             /* el texto siempre se rehace (es barato) */
}
/* Filas de una tarjeta (uiCard) cuyo texto va en la fila "row" */
#define CARD_Y0(row)  ((row) * 8 - 3)
#define CARD_Y1(row)  ((row) * 8 + 11)
static void uiForget(void) { uiSigLen = -1; }               /* la proxima vez se redibuja todo */

/* Termina una pantalla (durante el cuadro): busca que filas del dibujo cambiaron */
static void uiEnd(void)
{
    int y = 0;
    uiRuns = 0;
    if (uiDraw) {
        while (y < UI_H) {
            int y0;
            if (!uiRowOn[y] || !memcmp(uiBuf + y * UI_W, uiShadow + y * UI_W, UI_W)) { y++; continue; }
            y0 = y;
            while (y < UI_H && uiRowOn[y] && memcmp(uiBuf + y * UI_W, uiShadow + y * UI_W, UI_W)) y++;
            memcpy(uiShadow + y0 * UI_W, uiBuf + y0 * UI_W, (y - y0) * UI_W);
            uiRun[uiRuns][0] = (short)y0;  uiRun[uiRuns][1] = (short)(y - y0);  uiRuns++;
        }
        if (uiRuns) DC_FlushRange(uiBuf, sizeof uiBuf);
    }
    DC_FlushRange(uiMap, sizeof uiMap);
    uiDraw = 1;
    memset(uiRowOn, 1, sizeof uiRowOn);                       /* lo que se dibuje fuera de uiBegin: todo */
    uiPending = 1;
}

/* Justo despues de swiWaitForVBlank: copia el texto y las filas que cambiaron (poquito, rapido) */
static void uiPresent(void)
{
    int i;
    if (!uiPending) return;
    uiPending = 0;
    if (uiConMap) dmaCopy(uiMap, uiConMap, sizeof uiMap);
    if (uiVram)
        for (i = 0; i < uiRuns; i++)
            dmaCopy(uiBuf + uiRun[i][0] * UI_W, (u8 *)uiVram + uiRun[i][0] * UI_W, uiRun[i][1] * UI_W);
    uiRuns = 0;
}

/* Texto en (columna, fila) con un color de texto (TX_...) */
static void uiText(int col, int row, int pal, const char *fmt, ...)
{
    char buf[40];
    const char *p;
    va_list ap;
    if ((unsigned)row >= 24) return;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    for (p = buf; *p && col < 32; p++, col++)
        if (col >= 0) uiMap[row * 32 + col] = (u16)((unsigned char)*p | (pal << 12));
}

/* Pantalla de abajo: modo 5 (texto en BG0 y el dibujo en BG3). Reemplaza a consoleDemoInit. */
static void uiInit(void)
{
    int bg;
    PrintConsole *con;
    videoSetModeSub(MODE_5_2D);
    vramSetBankC(VRAM_C_SUB_BG);
    con = consoleInit(NULL, 0, BgType_Text4bpp, BgSize_T_256x256, 22, 3, false, true);   /* lo mismo que consoleDemoInit */
    uiConMap = (u16 *)bgGetMapPtr(con->bgId);                                          /* el texto se escribe aqui directo */
    bg = bgInitSub(3, BgType_Bmp8, BgSize_B8_256x256, 4, 0);                        /* 64 KB desde 64 KB: no pisa el texto */
    bgSetPriority(bg, 3);
    REG_BG3PA_SUB = 1 << 8;  REG_BG3PB_SUB = 0;  REG_BG3PC_SUB = 0;  REG_BG3PD_SUB = 1 << 8;
    REG_BG3X_SUB = 0;  REG_BG3Y_SUB = 0;
    uiVram = (u16 *)bgGetGfxPtr(bg);
    memset(uiShadow, 0xFF, sizeof uiShadow);                  /* la primera vez se copia todo */
    memset(uiRowOn, 1, sizeof uiRowOn);
    uiSetTheme(0);
    uiBegin(1, -1);
    uiBackground();
    uiEnd();
    uiPresent();
}

/* Panel de arriba de las pantallas del juego: titulo/hora (fila 1) y dinero (fila 2) */
static void hudTop(void)
{
    uiPanel(3, 3, 253, 29);
    uiCoin(8, 16);
    uiText(2, 2, TX_NORMAL, "$%d", money);
}

/* ================================================================== */
/* PLANTILLA DE MENU DE LISTA                                          */
/* Arriba: titulo y dinero. En medio: una lista de opciones (tarjetas) */
/* con icono, nombre y precio / "listo" / "(vacio)". Luego un boton    */
/* grande y abajo una descripcion y los avisos.                        */
/*                                                                      */
/* Para hacer un menu nuevo:                                            */
/*   1. Una funcion que llene un ListMenu (ver buildMenuDef de abajo).  */
/*   2. Para dibujarlo: lmDraw(&m) (dentro de drawHud o tu pantalla).   */
/*   3. Para los toques: lmHit(&m, touch.py) devuelve la opcion tocada, */
/*      LM_BUTTON si toco el boton, o -1. Arriba/Abajo: cambia m.sel.   */
/* ================================================================== */
#define LM_MAX     6                        /* opciones como maximo (con big = 1) */
#define LM_BUTTON  (-2)
enum { LM_PRICE, LM_DONE, LM_EMPTY, LM_NOTHING, LM_NEW };   /* que va a la derecha de cada opcion (v65: LM_NEW = "nuevo") */
typedef struct {
    int id;                                 /* numero propio del menu (distinto en cada uno) */
    const char *title;                      /* fila 1, en color resaltado */
    const char *hint;                       /* fila 2 a la derecha (ej. "SELECT: cerrar"); el dinero sale solo */
    const char *tab;                        /* titulo de la pestana de la lista */
    int big;                                /* 0: hasta 4 opciones y 3 lineas abajo; 1: hasta 6 y 1 linea */
    int count, sel;                         /* cuantas opciones y cual esta elegida */
    const char *name[LM_MAX];
    int state[LM_MAX];                      /* LM_PRICE (moneda + precio), LM_DONE ("listo"), LM_EMPTY ("(vacio)"), LM_NOTHING */
    int price[LM_MAX];
    const char *const *icon[LM_MAX];        /* dibujito de 8x8 ('1'..'4' = colores) o NULL */
    const char *button;                     /* texto del boton (se centra solo) */
    const char *desc;                       /* descripcion de la opcion elegida */
    const char *desc2;                      /* una linea tenue mas (solo con big = 0) */
    const char *note;                       /* aviso en rojo (o NULL) */
} ListMenu;

static int lmButtonRow(const ListMenu *m) { return m->big ? 19 : 15; }

/* Que opcion hay en la altura py de la pantalla tactil (o LM_BUTTON, o -1) */
static int lmHit(const ListMenu *m, int py)
{
    int br = lmButtonRow(m);
    if (py >= TOUCH_Y0 && py < TOUCH_Y0 + 16 * m->count) return (py - TOUCH_Y0) / 16;
    if (py >= br * 8 - 8 && py < br * 8 + 16) return LM_BUTTON;
    return -1;
}

static void lmDraw(const ListMenu *m)
{
    int i, mask = 0, iconCol = 3, br = lmButtonRow(m), len;
    for (i = 0; i < m->count; i++) {
        mask = mask * 10 + m->state[i];
        if (m->icon[i]) { mask += 5; iconCol = 5; }
    }
    {
        int sr = TOUCH_Y0 / 8 + 1 + m->sel * 2;              /* fila de la opcion elegida */
        uiDyn(0, m->sel, CARD_Y0(sr), CARD_Y1(sr));
        uiBegin(6, 100 + m->id, m->big, m->count, mask, (int)(m->icon[0] != NULL), m->desc2 != NULL);
    }
    uiBackground();
    hudTop();
    uiText(2, 1, TX_ACCENT, "%s", m->title);
    if (m->hint) uiText(30 - (int)strlen(m->hint), 2, TX_DIM, "%s", m->hint);
    uiPanel(3, 37, 253, m->big ? 143 : 110);
    len = (int)strlen(m->tab);
    uiTab(2, 4, len);
    uiText(2, 4, TX_ONTAB, "%s", m->tab);
    for (i = 0; i < m->count; i++) {
        int row = TOUCH_Y0 / 8 + 1 + i * 2, sel = (i == m->sel);
        int tc = sel ? TX_ONSEL : TX_NORMAL;
        uiCard(row, 9, 247, sel);
        if (m->icon[i]) {
            int c[4];
            c[0] = UC_BORDER; c[1] = UC_COIND; c[2] = UC_BAR; c[3] = UC_BAR;
            if (sel) { c[0] = UC_SHADE; c[1] = UC_SHADE; c[2] = UC_SHADE; }
            uiIcon(24, row * 8, m->icon[i], c);
        }
        uiText(iconCol, row, tc, "%s", m->name[i]);
        if (m->state[i] == LM_DONE)       uiText(24, row, sel ? TX_ONSEL : TX_GOOD, "listo");
        else if (m->state[i] == LM_EMPTY) uiText(23, row, sel ? TX_ONSEL : TX_DIM, "(vacio)");
        else if (m->state[i] == LM_NEW)   uiText(24, row, sel ? TX_ONSEL : TX_ACCENT, "nuevo");
        else if (m->state[i] == LM_PRICE) { uiCoin(192, row * 8); uiText(25, row, tc, "%d", m->price[i]); }
    }
    if (m->big && m->desc2) {                             /* v57: lista grande con 2 lineas abajo */
        uiRRect(28, 145, 228, 164, UC_BTN, UC_BTNB, 6, 2, -1);
        uiText((32 - (int)strlen(m->button)) / 2, br, TX_WHITE, "%s", m->button);
        uiPanel(3, 166, 253, 191);
        if (m->desc) uiText(2, 21, TX_NORMAL, "%.28s", m->desc);
        if (m->note) uiText(2, 22, TX_WARN, "%.28s", m->note);
        else if (m->desc2[0]) uiText(2, 22, TX_DIM, "%.28s", m->desc2);
        return;
    }
    uiButton(br, 28, 228);
    uiText((32 - (int)strlen(m->button)) / 2, br, TX_WHITE, "%s", m->button);
    if (m->big) {
        uiPanel(3, 171, 253, 190);
        if (m->note) uiText(2, 22, TX_WARN, "%.28s", m->note);
        else if (m->desc) uiText(2, 22, TX_DIM, "%.28s", m->desc);
    } else {
        uiPanel(3, 139, 253, 189);
        if (m->desc)  uiText(2, 18, TX_NORMAL, "%.28s", m->desc);
        if (m->desc2) uiText(2, 20, TX_DIM, "%.28s", m->desc2);
        if (m->note)  uiText(2, 22, TX_WARN, "%.28s", m->note);
    }
}

/* ---- Menu de mejoras de una parcela ocupada (usa la plantilla) ---- */
static void coopCount(int p, int *nG, int *nR);
static void upgradeMenuDef(ListMenu *m)
{
    int i;
    memset(m, 0, sizeof *m);
    m->id = 1;
    m->title = plotType[menuPlot] == PLOT_CORRAL ? "MEJORAS DEL CORRAL" :
               plotType[menuPlot] == PLOT_GARDEN ? "MEJORAS DEL HUERTO" :
               plotType[menuPlot] == PLOT_COOP ? "GALLINERO" :
               plotType[menuPlot] == PLOT_POND ? "ESTANQUE" : "OPCIONES DE LA PARCELA";
    m->hint = "A:comprar B:salir";
    m->tab = "OPCIONES";
    m->big = 1;
    m->count = menuCount;
    m->sel = menuSel;
    for (i = 0; i < menuCount; i++) {
        int act = menuAct[i];
        m->name[i] = upName[act];
        m->price[i] = upCost[act];
        m->state[i] = (act <= ACT_SOIL && (plotUp[menuPlot] & (1 << act))) ? LM_DONE :
                      (act == ACT_DELCROP && plants[menuPlot * SPOTS_PER].stage == 0) ? LM_EMPTY : LM_PRICE;
    }
    m->button = menuConfirm ? "A OTRA VEZ: CONFIRMAR" : "A O TOCA: COMPRAR";
    m->desc = upDesc[menuAct[menuSel]];
    if (plotType[menuPlot] == PLOT_COOP) {               /* el gallinero dice como va */
        static char st[40];
        int nG, nR;
        coopCount(menuPlot, &nG, &nR);
        snprintf(st, sizeof st, "Gallinas %d Gallos %d. Nido: %d", nG, nR, coopStock[menuPlot]);
        m->desc = st;
    }
    m->note = noteTimer > 0 ? noteText : NULL;
}

/* ---- Menu de construccion de una parcela libre (usa la plantilla) ---- */
static const char *const bIcon[NUM_BUILDS][8] = {
    { "1......1", "1......1", "12222221", "1......1", "1......1", "12222221", "1......1", "........" },   /* cerca */
    { "...3....", "..333...", "...3.3..", "..3.333.", ".333.3..", "22222222", "22222222", "........" },   /* matas */
    { "..1111..", ".122221.", ".122221.", ".111111.", ".122221.", ".122221.", ".111111.", "........" },   /* silo */
    { "...1....", "..111...", ".11111..", "1111111.", ".12221..", ".12221..", ".12221..", "........" },    /* casita */
    { "........", "........", ".111111.", "13322331", "12233221", "13322331", ".111111.", "........" } }; /* v76: estanque */
static void buildMenuDef(ListMenu *m)
{
    int i;
    memset(m, 0, sizeof *m);
    m->id = 2;
    m->title = "PARCELA LIBRE";
    m->hint = "A:comprar B:salir";
    m->tab = "CONSTRUIR";
    m->count = NUM_BUILDS;
    m->sel = menuSel;
    for (i = 0; i < NUM_BUILDS; i++) {
        m->name[i] = buildName[i];
        m->state[i] = LM_PRICE;
        m->price[i] = buildCost[i];
        m->icon[i] = bIcon[i];
    }
    m->button = "A O TOCA: COMPRAR";
    m->desc = buildDesc[menuSel];
    m->big = 1;                                           /* v76: 5 construcciones (con el estanque) */
    m->note = noteTimer > 0 ? noteText : NULL;
}

/* El menu de parcela que toca (mejoras o construir) */
static void plotMenuDef(ListMenu *m)
{
    if (plotType[menuPlot] != PLOT_EMPTY) upgradeMenuDef(m);
    else buildMenuDef(m);
}

/* ---- v56: menu del taller (mejoras del jugador) ---- */
static const char *const pupIcon[NUM_PUP][8] = {
    { "..222...", ".2...2..", "1111111.", "1133311.", "1131311.", "1111111.", "1111111.", "........" },   /* mochila */
    { "....11..", "...11...", "..11....", ".11111..", "...11...", "..11....", ".11.....", "........" },   /* rayo */
    { "..111...", "..111...", "..111...", "..1111..", "..11111.", "2222222.", "........", "........" },   /* bota */
    { ".11.11..", ".11.11..", ".11.11..", ".11.11..", ".33.33..", "..3..3..", ".3....3.", "........" },   /* jetpack */
    { ".11.11..", "11111111", "11111111", ".111111.", "..1111..", "...11...", "........", "........" },   /* corazon */
    { "...1....", "..111...", ".11111..", "1111111.", "1113111.", ".11111..", "..111...", "........" } }; /* gota */
static void resNeedText(char *out, int n, const PupCost *c)
{
    int len = 0;
    out[0] = 0;
    if (c->r1 >= 0) len = snprintf(out, n, "%s %d/%d", resShort[c->r1], resStore[c->r1], c->n1);
    if (c->r2 >= 0 && len < n) snprintf(out + len, n - len, "  %s %d/%d", resShort[c->r2], resStore[c->r2], c->n2);
}
static void tallerMenuDef(ListMenu *m)
{
    static const char *const roman[4] = { "", "I", "II", "III" };
    static char nm[NUM_PUP][16], d1[32], d2[40];
    int i, k, lvl;
    memset(m, 0, sizeof *m);
    m->id = 6;
    m->title = "TALLER";
    m->hint = "A:comprar B:salir";
    m->tab = "MEJORAS";
    m->big = 1;                                           /* v57: 6 mejoras (con 2 lineas abajo) */
    m->count = NUM_PUP;
    m->sel = tallerSel;
    for (i = 0; i < NUM_PUP; i++) {
        k = pupOrder[i];  lvl = upLevel[k];
        m->icon[i] = pupIcon[k];
        if (lvl >= pupMax[k]) {
            snprintf(nm[i], sizeof nm[i], "%s %s", pupName[k], roman[lvl]);
            m->state[i] = LM_DONE;
        } else {
            snprintf(nm[i], sizeof nm[i], "%s %s", pupName[k], roman[lvl + 1]);
            m->state[i] = LM_PRICE;
            m->price[i] = pupCost[k][lvl].money;
        }
        m->name[i] = nm[i];
    }
    k = pupOrder[tallerSel];  lvl = upLevel[k];
    switch (k) {
    case PU_PACK:   if (lvl < pupMax[k]) snprintf(d1, sizeof d1, "Mochila de %d (hoy %d)", 30 + lvl * 10, STACK_MAX);
                    else snprintf(d1, sizeof d1, "Mochila de %d: al maximo", STACK_MAX);
                    break;
    case PU_ENERGY: if (lvl < pupMax[k]) snprintf(d1, sizeof d1, "Energia +%d%% (hoy +%d%%)", (lvl + 1) * 33, lvl * 33);
                    else snprintf(d1, sizeof d1, "Energia +100%%: al maximo");
                    break;
    case PU_HEALTH: if (lvl < pupMax[k]) snprintf(d1, sizeof d1, "Vida %d (hoy %d)", 150 + lvl * 50, HP_MAX);
                    else snprintf(d1, sizeof d1, "Vida %d: al maximo", HP_MAX);
                    break;
    case PU_BOOTS:  if (lvl < pupMax[k]) snprintf(d1, sizeof d1, "Caminas y corres +%d%%", (lvl + 1) * 12);
                    else snprintf(d1, sizeof d1, "Botas al maximo: +%d%%", lvl * 12);
                    break;
    case PU_JET:    snprintf(d1, sizeof d1, "%s", lvl == 0 ? "Manten L en el aire: vuelas" : lvl == 1 ? "El jetpack gasta menos" : "Jetpack al maximo");
                    break;
    default:        snprintf(d1, sizeof d1, "%s", lvl == 0 ? "Aspira agua de lagos: 25" : lvl == 1 ? "Tanque de 50 de agua" : "Tanque de 50: al maximo");
                    break;
    }
    if (lvl < pupMax[k]) resNeedText(d2, sizeof d2, &pupCost[k][lvl]); else d2[0] = 0;
    m->button = "A O TOCA: MEJORAR";
    m->desc = d1;
    m->desc2 = d2;
    m->note = noteTimer > 0 ? noteText : NULL;
}

/* ------------------------------------------------------------------ */
/* Mapa (v45): se va descubriendo conforme exploras                    */
/* Cada celda del mapa es de 4 x 4 unidades (igual que el terreno) y   */
/* se ve con 2 x 2 pixeles. Al principio solo se conoce el rancho.     */
/* ------------------------------------------------------------------ */
/* v58: el mapa crecio para que entren la cueva (al norte), Las Ruinas y la orilla de la playa.
 * El de antes (v45-v57) iba de x -136..136 y z -132..124; los guardados viejos se pasan al nuevo. */
#define MAP_X0     (-132)                   /* esquina del mapa en el mundo (x) */
#define MAP_Z0     (-152)                   /* (z: arriba del mapa = norte = -z) */
#define MAP_W      70                       /* celdas: x de -132 a 148 */
#define MAP_H      68                       /*         z de -152 a 120 */
#define MAP_BYTES  ((MAP_W * MAP_H + 7) / 8)
#define OMAP_X0    (-136)                   /* el mapa de antes (para los guardados viejos) */
#define OMAP_Z0    (-132)
#define OMAP_W     68
#define OMAP_H     64
#define OMAP_BYTES ((OMAP_W * OMAP_H + 7) / 8)
#define MAP_PX     7                       /* donde va en la pantalla de abajo */
#define MAP_PY     48
#define MAP_SEE    5                        /* radio que se descubre (celdas: 20 unidades) */
static u8  mapSeen[MAP_BYTES];              /* 1 bit por celda: ya la viste (se guarda) */
static u8  mapCls[MAP_W * MAP_H];           /* tipo de suelo de cada celda (sale del terreno) */
static int mapReady = 0, mapOpenTot = 0, mapOpenSeen = 0;
static int mapZones = 0;                    /* bits: zonas que ya conoces */
static int mapCellX = 9999, mapCellZ = 9999;
static int mapOpen = 0;                     /* el mapa esta en la pantalla de abajo */
static int marketOpen = 0;                  /* los precios del mercado estan a la vista (SELECT) */
static int nearMarket = 0;
static int nearSign = 0, signConfirm = 0;   /* v49: junto al letrero de una ampliacion (v72: 1 = La Canada, 2 = El Mirador) */
static const int expBit[3]   = { 0, EXP_CANADA, EXP_MIRADOR };
static const int expPrice[3] = { 0, CAN_PRICE, MIR_PRICE };
static const char *const expName[3] = { "", "La Ca\xA4" "ada", "El Mirador" };
static const char *const expOpenMsg[3] = { "", "La Ca\xA4" "ada esta abierta!", "El Mirador esta abierto!" };
static int mapYaw = 0;                      /* hacia donde miras (para la flechita) */

#define MAP_SEEN(i)  ((mapSeen[(i) >> 3] >> ((i) & 7)) & 1)

/* De que es cada celda: 0 montana, 1 montana alta, 2 arena, 3 pasto, 4 terraza, 5 musgo, 6 cantera, 7 ruinas,
 * v54: 8 playa, 9 agua normal (lago, rio, pozas), 10 mar. El % explorado no cuenta montana, rancho ni mar. */
#define MAP_COUNTS(c)  ((c) >= 2 && (c) != 3 && (c) != 4 && (c) != 10)
static void mapInit(void)
{
    int i, j;
    mapOpenTot = 0;
    for (j = 0; j < MAP_H; j++)
        for (i = 0; i < MAP_W; i++) {
            int x = MAP_X0 + i * CELL + CELL / 2, z = MAP_Z0 + j * CELL + CELL / 2;
            f32 h = terrainY(I2F(x), I2F(z));
            int c;
            int w = waterAt(I2F(x), I2F(z));
            if (w == W_SEA) c = 10;
            else if (w == W_FRESH) c = 9;
            else if (mountDist(x, z) > 0) c = (h > I2F(13)) ? 1 : 0;
            else {
                int zn = zoneAt(x, z);
                c = zn == Z_RANCH ? (h > TERRACE_H / 2 ? 4 : 3) : zn == Z_MOSS ? 5 : zn == Z_QUARRY ? 6 : zn == Z_RUINS ? 7 : zn == Z_BEACH ? 8 : 2;
            }
            if (MAP_COUNTS(c)) mapOpenTot++;
            mapCls[j * MAP_W + i] = (u8)c;
        }
    mapReady = 1;
}

/* Recuenta lo descubierto (despues de cargar una partida) */
static void mapRecount(void)
{
    int i;
    mapOpenSeen = 0;  mapZones = 0;
    for (i = 0; i < MAP_W * MAP_H; i++)
        if (MAP_SEEN(i) && mapCls[i] >= 2) {
            int x = MAP_X0 + (i % MAP_W) * CELL + CELL / 2, z = MAP_Z0 + (i / MAP_W) * CELL + CELL / 2;
            if (MAP_COUNTS(mapCls[i])) mapOpenSeen++;
            mapZones |= 1 << zoneAt(x, z);
        }
}

/* Descubre un circulo alrededor de (x, z). Devuelve 1 si aparecio algo nuevo. */
static int mapRevealAt(int x, int z, int rad)
{
    int ci = (x - MAP_X0) >> 2, cj = (z - MAP_Z0) >> 2, i, j, nw = 0;
    for (j = cj - rad; j <= cj + rad; j++) {
        if (j < 0 || j >= MAP_H) continue;
        for (i = ci - rad; i <= ci + rad; i++) {
            int k;
            if (i < 0 || i >= MAP_W || (i - ci) * (i - ci) + (j - cj) * (j - cj) > rad * rad + 1) continue;
            k = j * MAP_W + i;
            if (MAP_SEEN(k)) continue;
            mapSeen[k >> 3] |= (u8)(1 << (k & 7));
            if (mapCls[k] >= 2) {
                if (MAP_COUNTS(mapCls[k])) mapOpenSeen++;
                mapZones |= 1 << zoneAt(MAP_X0 + i * CELL + CELL / 2, MAP_Z0 + j * CELL + CELL / 2);
            }
            nw = 1;
        }
    }
    return nw;
}

/* Partida nueva: solo el rancho y la entrada */
static void mapReset(void)
{
    int x, z;
    if (!mapReady) mapInit();
    memset(mapSeen, 0, sizeof mapSeen);
    for (z = 0; z < MAP_H; z++)                           /* el rancho y las montanas que lo rodean */
        for (x = 0; x < MAP_W; x++) {
            int wx = MAP_X0 + x * CELL + CELL / 2, wz = MAP_Z0 + z * CELL + CELL / 2, k = z * MAP_W + x;
            if (wx < RANCH_X0 - 8 || wx > RANCH_X1 + 8 || wz < RANCH_Z0 - 8 || wz > RANCH_Z1 + 8) continue;
            if (mapCls[k] < 2 || zoneAt(wx, wz) == Z_RANCH) mapSeen[k >> 3] |= (u8)(1 << (k & 7));
        }
    mapRecount();
    mapCellX = mapCellZ = 9999;
}

/* v72: desde El Mirador: se descubre todo. 1 si habia algo por descubrir. */
static int mapRevealAll(void)
{
    int k, nw = 0;
    if (!mapReady) mapReset();
    for (k = 0; k < MAP_W * MAP_H; k++)
        if (!MAP_SEEN(k)) { mapSeen[k >> 3] |= (u8)(1 << (k & 7));  nw = 1; }
    if (nw) mapRecount();
    return nw;
}
static int lookoutAt(f32 x, f32 z)                       /* parado arriba de la loma */
{
    return x < I2F(MIR_TOP_X1 + 1) && x > I2F(MIR_X0 - 3) && z > I2F(MIR_HILL_Z0) && z < I2F(MIR_HILL_Z1);
}

/* Cada cuadro: si cambiaste de celda, descubre lo de alrededor. 1 = el mapa cambio. */
static int mapUpdate(f32 px, f32 pz)
{
    int cx = F2I(px) >> 2, cz = F2I(pz) >> 2;
    if (!mapReady) mapReset();
    if (cx == mapCellX && cz == mapCellZ) return 0;
    mapCellX = cx;  mapCellZ = cz;
    mapRevealAt(F2I(px), F2I(pz), MAP_SEE);
    return 1;
}

/* v58: pasar el mapa viejo (68 x 64 desde -136, -132) al nuevo, y al reves */
static void mapFromOld(const u8 *old)
{
    int i, j;
    memset(mapSeen, 0, sizeof mapSeen);
    for (j = 0; j < OMAP_H; j++)
        for (i = 0; i < OMAP_W; i++) {
            int ko = j * OMAP_W + i, ni = i + (OMAP_X0 - MAP_X0) / CELL, nj = j + (OMAP_Z0 - MAP_Z0) / CELL, k;
            if (!((old[ko >> 3] >> (ko & 7)) & 1) || ni < 0 || nj < 0 || ni >= MAP_W || nj >= MAP_H) continue;
            k = nj * MAP_W + ni;
            mapSeen[k >> 3] |= (u8)(1 << (k & 7));
        }
}
static void mapToOld(u8 *old)
{
    int i, j;
    memset(old, 0, OMAP_BYTES);
    for (j = 0; j < OMAP_H; j++)
        for (i = 0; i < OMAP_W; i++) {
            int ko = j * OMAP_W + i, ni = i + (OMAP_X0 - MAP_X0) / CELL, nj = j + (OMAP_Z0 - MAP_Z0) / CELL;
            if (ni < 0 || nj < 0 || ni >= MAP_W || nj >= MAP_H || !MAP_SEEN(nj * MAP_W + ni)) continue;
            old[ko >> 3] |= (u8)(1 << (ko & 7));
        }
}

static int mapPercent(void) { return mapOpenTot ? mapOpenSeen * 100 / mapOpenTot : 0; }

/* Boton MAPA del panel de abajo (en pixeles) */
#define MAPBTN_X0  198
#define MAPBTN_X1  248
#define MAPBTN_Y0  144
#define MAPBTN_Y1  168
/* Boton CERRAR del mapa */
#define MAPCLOSE_X0 156
#define MAPCLOSE_X1 246
#define MAPCLOSE_Y0 161
#define MAPCLOSE_Y1 183
/* v65: boton SLIMEPEDIA del mapa */
#define MAPPEDIA_Y0 129
#define MAPPEDIA_Y1 152
/* Pixel del mapa para un punto del mundo */
#define MAP_SX(x)  (MAP_PX + (((x) >> 12) - MAP_X0) / 2)
#define MAP_SY(z)  (MAP_PY + (((z) >> 12) - MAP_Z0) / 2)

/* El mapa en la pantalla de abajo (el juego sigue corriendo arriba) */
static void drawMapScreen(f32 px, f32 pz, int yaw)
{
    static const int clockC[4] = { UC_WHITE, UC_COIN, UC_WHITE, UC_WHITE };
    static const u8 zoneCls[NUM_ZONES] = { 2, 3, 5, 6, 7, 8 };
    static const u8 zoneOrd[NUM_ZONES] = { Z_RANCH, Z_REEF, Z_MOSS, Z_QUARRY, Z_RUINS, Z_BEACH };
    int i, j, sx = MAP_SX(px), sy = MAP_SY(pz);
    int dir = ((yaw + 0x800) >> 12) & 7;                 /* 8 direcciones */

    uiDyn(0, (sx << 16) | (sy << 4) | dir, MAP_PY - 4, MAP_PY + MAP_H * 2 + 4);   /* solo se redibuja el mapa */
    uiBegin(3, 6, mapOpenSeen, mapZones);
    uiBackground();
    hudTop();
    uiIcon(8, 8, IC_CLOCK, clockC);
    uiText(2, 1, TX_NORMAL, "%02d:%02d", clockMinutes() / 60, clockMinutes() % 60);
    uiText(9, 1, TX_ACCENT, "%s", (mapZones >> zone) & 1 ? zoneName[zone] : "???");

    uiPanel(3, 37, 253, 189);
    uiTab(2, 4, 4);
    uiText(2, 4, TX_ONTAB, "MAPA");

    /* el terreno: lo que no has visto es "niebla" */
    uiRRect(MAP_PX - 3, MAP_PY - 3, MAP_PX + MAP_W * 2 + 3, MAP_PY + MAP_H * 2 + 3, UC_FOG0, UC_BORDER, 3, 1, -1);
    for (j = 0; j < MAP_H; j++) {
        int y = MAP_PY + j * 2;
        if (!uiRowOn[y] && !uiRowOn[y + 1]) continue;
        for (i = 0; i < MAP_W; i++) {
            int k = j * MAP_W + i, c;
            if (MAP_SEEN(k)) c = UC_MAP0 + mapCls[k] * 2 + (int)(hash2(i, j, 5) & 1);
            else c = ((i + j) & 1) ? UC_FOG1 : UC_FOG0;
            uiFill(MAP_PX + i * 2, y, MAP_PX + i * 2 + 2, y + 2, c);
        }
    }

    /* el rancho: parcelas construidas, la casa y el mercado */
    for (i = 0; i < NUM_PLOTS; i++) {
        int x0, y0;
        x0 = MAP_SX(I2F(plotCX[i] - PAD_HALF));  y0 = MAP_SY(I2F(plotCZ[i] - PAD_HALF));
        if (plotType[i] == PLOT_EMPTY) {                  /* v81: las vacias, solo la orilla (para saber donde construir) */
            if ((i >= 8 && i <= 10 && !(expOpen & EXP_CANADA)) || (i >= 11 && !(expOpen & EXP_MIRADOR))) continue;
            uiFill(x0, y0, x0 + PAD_HALF + 1, y0 + 1, UC_PLOT);
            uiFill(x0, y0 + PAD_HALF, x0 + PAD_HALF + 1, y0 + PAD_HALF + 1, UC_PLOT);
            uiFill(x0, y0, x0 + 1, y0 + PAD_HALF + 1, UC_PLOT);
            uiFill(x0 + PAD_HALF, y0, x0 + PAD_HALF + 1, y0 + PAD_HALF + 1, UC_PLOT);
            continue;
        }
        uiRRect(x0, y0, x0 + PAD_HALF + 1, y0 + PAD_HALF + 1, plotType[i] == PLOT_GARDEN ? UC_MAP0 + 10 : plotType[i] == PLOT_POND ? UC_MAP0 + 18 : UC_PLOT, UC_PLOT, 0, 1, -1);
    }
    {                                                      /* v81: casa, mercado y taller con orilla negra (que se vean) */
        static const int bx[3] = { HOUSE_X, MKT_X, TALLER_X }, bz[3] = { HOUSE_Z, MKT_Z, TALLER_Z }, bc[3] = { UC_HOUSE, UC_MKT, UC_TALLER };
        for (i = 0; i < 3; i++) {
            int x = MAP_SX(bx[i]), y = MAP_SY(bz[i]);
            uiFill(x - 3, y - 3, x + 3, y + 3, UC_BLACK);
            uiFill(x - 2, y - 2, x + 2, y + 2, bc[i]);
        }
    }
    for (i = 0; i < NUM_GORDOS; i++) {                     /* v63: Gordo (dorado) o su teletransportador (blanco) */
        f32 gx = I2F(gordoDef[i].x), gz = I2F(gordoDef[i].z);
        int mi = (gordoDef[i].x - MAP_X0) / 4, mj = (gordoDef[i].z - MAP_Z0) / 4;
        if (mi < 0 || mj < 0 || mi >= MAP_W || mj >= MAP_H || !MAP_SEEN(mj * MAP_W + mi)) continue;
        uiFill(MAP_SX(gx) - 2, MAP_SY(gz) - 2, MAP_SX(gx) + 3, MAP_SY(gz) + 3, UC_BLACK);
        uiFill(MAP_SX(gx) - 1, MAP_SY(gz) - 1, MAP_SX(gx) + 2, MAP_SY(gz) + 2, ((gordoDone >> i) & 1) ? UC_WHITE : UC_COIN);
    }

    /* tu: un punto con una rayita hacia donde miras */
    {
        static const signed char ddx[8] = { 0, -1, -1, -1, 0, 1, 1, 1 }, ddy[8] = { -1, -1, 0, 1, 1, 1, 0, -1 };
        uiFill(sx - 2, sy - 2, sx + 3, sy + 3, UC_BLACK);
        uiFill(sx - 1, sy - 1, sx + 2, sy + 2, UC_WHITE);
        for (i = 2; i <= 4; i++) uiPut(sx + ddx[dir] * i, sy + ddy[dir] * i, UC_WHITE);
    }

    /* a la derecha: zonas conocidas, simbolos y cuanto llevas */
    for (i = 0; i < NUM_ZONES; i++) {
        int z = zoneOrd[i], row = 5 + i, known = (mapZones >> z) & 1;      /* v65: un renglon por zona */
        const char *nm = zoneName[z];
        int len = (int)strlen(nm);
        if (len > 11) { const char *sp = strchr(nm, ' ');  if (sp) len = (int)(sp - nm); }   /* nombre largo: la primera palabra (v84: 11, que no se salga) */
        uiFill(151, row * 8, 158, row * 8 + 8, known ? UC_MAP0 + zoneCls[z] * 2 : UC_FOG1);
        if (known) uiText(20, row, TX_NORMAL, "%.*s", len > 11 ? 11 : len, nm);
        else uiText(20, row, TX_DIM, "???");
    }
    uiFill(152, 11 * 8 + 1, 157, 11 * 8 + 8, UC_BLACK);                  /* v84: capsulita y "Caps. 0/14" (antes se salia del cuadro) */
    uiFill(153, 11 * 8 + 2, 156, 11 * 8 + 7, UC_WHITE);
    uiText(20, 11, TX_DIM, "Caps. %d/%d", capsCount(), NUM_CAPS);
    for (i = 0; i < 3; i++) {                              /* v81: + Mejoras (el taller) */
        static const int lc[3] = { UC_HOUSE, UC_MKT, UC_TALLER };
        static const char *const ln[3] = { "Casa", "Mercado", "Mejoras" };
        uiFill(151, (12 + i) * 8 + 1, 158, (12 + i) * 8 + 8, UC_BLACK);
        uiFill(152, (12 + i) * 8 + 2, 157, (12 + i) * 8 + 7, lc[i]);
        uiText(20, 12 + i, TX_NORMAL, "%s", ln[i]);
    }
    uiText(20, 15, TX_ACCENT, "%d%% visto", mapPercent());
    uiButton(17, MAPCLOSE_X0, MAPCLOSE_X1);                /* v65 */
    uiText(20, 17, TX_WHITE, "SLIMEPEDIA");
    uiButton(21, MAPCLOSE_X0, MAPCLOSE_X1);
    uiText(22, 21, TX_WHITE, "CERRAR");
    uiEnd();
}


/* ================================================================== */
/* v65: SLIMEPEDIA                                                     */
/* Un libro con una entrada por slime, comida, recurso y zona, y las   */
/* notas de Lupe (la ranchera de antes) que vienen en las capsulas.    */
/* Cada entrada se desbloquea la primera vez que la ves de cerca.      */
/* Se abre con SELECT (lejos de todo), desde el MAPA o en la casa.     */
/* Los TEXTOS se escriben en herramientas/slimepedia_textos.py.        */
/* ================================================================== */
#define PEDIA_TILDES  1                     /* 0 = sin acentos (por si la letra de alguna DS no los trae) */
#define PEDIA_CATS    5
#define PEDIA_PER     6                     /* entradas por pagina de la lista */
#define PEDIA_COLS    28                    /* letras por renglon al leer */
#define PEDIA_ROWS    13                    /* renglones por pagina al leer */
#define PEDIA_MAXLN   48
enum { PI_SLIME, PI_LARGO, PI_AMAL, PI_GORDO, PI_ITEM, PI_ZONE, PI_NOTE };
typedef struct { u8 cat, icon; short arg; const char *name, *hint, *text; } PediaEntry;

/* ---- SLIMEPEDIA: TEXTOS (generado) ---- */
#define PEDIA_N  49
static const PediaEntry pediaDef[PEDIA_N] = {
    { 0, PI_SLIME, 0, "Slime Fresa", "Vive en las Llanuras",
      "El primer slime que conoce todo ranchero. Es rosado, tranquilo y muy confiado: se deja aspirar sin hacer drama.\nCome DE TODO: frutas, verduras y carne. No tiene favorita, as\xA1" " que cualquier bocado le saca un plort.\nSu plort es el m\xA0" "s barato del mercado, pero como nunca hace berrinche con la comida, es perfecto para empezar tu rancho.\nVive en las Llanuras Slime y en La Playa." },
    { 0, PI_SLIME, 1, "Slime Ar\xA0" "ndano", "Vive en la Cantera",
      "Azul y muy glot\xA2" "n. Tiene el mejor olfato de todos los slimes: huele la comida desde mucho m\xA0" "s lejos y salta hacia ella m\xA0" "s r\xA0" "pido que nadie.\nSolo come FRUTA. Su favorita es la Mora: con ella suelta 2 plorts.\nVive en la Cantera A\xA4" "il y tambi\x82" "n se asoma por La Playa. Las moras crecen en los arbustos de la cantera." },
    { 0, PI_SLIME, 2, "Slime Ambar", "Vive en el Denso Verde",
      "Color miel y de buen coraz\xA2" "n. Pasa el d\xA1" "a rodando entre las ra\xA1" "ces del Denso Verde.\nSolo come VERDURAS. Su favorita es la Calabaza, que crece en esa misma zona.\nEn el Denso Verde duerme un Gordo Ambar enorme. Dicen que si le das suficientes verduras pasa algo incre\xA1" "ble." },
    { 0, PI_SLIME, 3, "Slime Lava", "Vive en la Cantera",
      "Rojo oscuro y calientito... demasiado calientito. Si lo tocas te quema un poco, as\xA1" " que mejor asp\xA1" "ralo r\xA0" "pido.\nSolo come CARNE. Su favorito es el Gallo. Salta muy alto: en el corral conviene ponerle muros altos.\nVive en la Cantera A\xA4" "il junto a los Ar\xA0" "ndanos. Su plort se vende caro." },
    { 0, PI_SLIME, 4, "Slime Lim\xA2" "n", "Vive en el Denso Verde",
      "Amarillo, \xA0" "cido y lleno de energ\xA1" "a. Rebota el doble de alto que un slime normal: sin muros altos se te escapa del corral.\nSolo come VERDURAS. Su favorito es el Pepino, que crece en el Denso Verde.\nComparte el bosque con los Ambar." },
    { 0, PI_SLIME, 5, "Slime Antiguo", "Vive en Las Ruinas",
      "Morado y muy viejo, o eso parece. Le encanta dormir: de 10:00 a 17:00 se echa una siesta si no tiene mucha hambre. Un susto o comida cerca lo despiertan.\nSolo come FRUTA. Su favorita es la Naranja. Salta alto.\nVive en Las Ruinas. Su plort es de los m\xA0" "s valiosos." },
    { 0, PI_SLIME, 6, "Slime Hada", "Sale de noche",
      "Un slime lila con alitas que solo sale de NOCHE. Flota y cae despacito.\nCon la luz del d\xA1" "a se desvanece en unos 30 segundos. Si lo quieres en tu rancho, ponle Luz lunar a su corral. Y techo, porque vuela.\nSolo come FRUTA. Su favorita es la Luna, que crece en las Llanuras Slime. Su plort es el m\xA0" "s caro de todos." },
    { 0, PI_SLIME, 7, "Slime de Agua", "En las pozas de La Playa",
      "Celeste, transparente y siempre mojado. Vive en las pozas de agua dulce de La Playa, flotando tranquilo.\nNO come nada: filtra el agua y suelta un plort \x82" "l solito cada 4 horas, mientras est\x82" " en el agua. Tampoco come plorts, as\xA1" " que nunca se vuelve largo.\nFuera del agua se pone triste y no produce. En el rancho constr\xA3" "yele un Estanque: solito busca el agua y se queda ah\xA1" "." },
    { 0, PI_LARGO, 0, "Slimes largos", "Dale un plort a un slime",
      "Si un slime se come el plort de OTRO tipo, se vuelve un largo: una mezcla de los dos, m\xA0" "s grande y saltar\xA1" "n.\nCome lo de sus dos partes y suelta un plort de cada tipo (4 si le das la favorita de alguna).\nNo cabe en la mochila: la aspiradora lo deja pegado a la boquilla y se suelta disparando.\nCUIDADO: un largo nunca debe comerse un tercer plort." },
    { 0, PI_AMAL, 0, "Slime amalgama", "Algo que no debe pasar...",
      "Lo que pasa cuando un largo se come un tercer plort. Morado lodoso, con muchos ojos y p\xA3" "as.\nNo come comida: come SLIMES. Si lo traes pegado a la boquilla mucho rato, te muerde. Los dem\xA0" "s slimes le tienen miedo y huyen.\nEl agua lo deshace. Por suerte no dura: en un minuto se disuelve solo." },
    { 0, PI_GORDO, 2, "Gordos", "Gigantes en zonas lejanas",
      "Slimes GIGANTES que no se mueven de su lugar. Hay tres: el Ambar en el Denso Verde, el Lava en la Cantera A\xA4" "il y el Antiguo en Las Ruinas.\nDisp\xA0" "rales su comida (la favorita cuenta doble). Cuando se llenan... \xAD" "revientan! Sueltan un mont\xA2" "n de plorts y recursos.\nDonde estaban queda un teletransportador de ida y vuelta a tu rancho." },
    { 1, PI_ITEM, ITEM_FOOD0 + F_BAYA, "Baya", "Arboles y arbustos",
      "La fruta m\xA0" "s com\xA3" "n. Crece en los \xA0" "rboles de las Llanuras, del Denso Verde y en las palmeras de La Playa, y en los arbustos de donde no hay \xA0" "rboles. Ning\xA3" "n slime la tiene de favorita, pero todos los que comen fruta la aceptan con gusto.\nPuedes sembrarla en un huerto: disp\xA0" "rala al depositador y crecer\xA0" " un \xA0" "rbol grande cargado de bayas. A veces se caen solas." },
    { 1, PI_ITEM, ITEM_FOOD0 + F_RAIZ, "Ra\xA1" "z", "Casi en todas partes",
      "Una verdura morada y terrosa. Sale en casi todas las zonas.\nAl Ambar y al Lim\xA2" "n les sirve, aunque no es su favorita. Tambi\x82" "n se puede sembrar en un huerto." },
    { 1, PI_ITEM, ITEM_FOOD0 + F_GALLINA, "Gallina", "Corretea por la pradera",
      "Carne con patas. Las gallinas silvestres corretean por la pradera: asp\xA1" "ralas para llev\xA0" "rtelas.\nEn un gallinero, gallinas y un gallo cr\xA1" "an m\xA0" "s gallinas, y cada ma\xA4" "ana el nido se llena.\nSe las comen los Lava y los Fresa." },
    { 1, PI_ITEM, ITEM_FOOD0 + F_MORA, "Mora", "Arbustos de la Cantera",
      "Fruta oscura y dulce. Crece en los arbustos de la Cantera A\xA4" "il.\nEs la favorita del Ar\xA0" "ndano: con ella suelta 2 plorts." },
    { 1, PI_ITEM, ITEM_FOOD0 + F_NARANJA, "Naranja", "Las Ruinas y las palmeras",
      "Fruta jugosa. Crece en los arbustos de Las Ruinas y en las palmeras de La Playa.\nEs la favorita del Antiguo. Si\x82" "mbrala en el rancho y tendr\xA0" "s siestas muy productivas." },
    { 1, PI_ITEM, ITEM_FOOD0 + F_LUNA, "Luna", "Crece en las Llanuras",
      "Una fruta p\xA0" "lida que crece en las Llanuras Slime. Dicen que brilla un poquito de noche.\nEs la favorita del Hada. Con un huerto de Lunas tus Hadas estar\xA0" "n felices." },
    { 1, PI_ITEM, ITEM_FOOD0 + F_CALABAZA, "Calabaza", "Crece en el Denso Verde",
      "Verdura grande y naranja del Denso Verde.\nEs la favorita del Ambar: con ella suelta 2 plorts. Al Gordo Ambar le encanta: le cuenta doble." },
    { 1, PI_ITEM, ITEM_FOOD0 + F_PEPINO, "Pepino", "Crece en el Denso Verde",
      "Verdura verde y crujiente del Denso Verde.\nEs la favorita del Lim\xA2" "n: con \x82" "l suelta 2 plorts." },
    { 1, PI_ITEM, ITEM_FOOD0 + F_GALLO, "Gallo", "Entre las gallinas",
      "El gallo es m\xA0" "s raro que la gallina: m\xA0" "s o menos uno de cada tres.\nEs la carne favorita del Lava. En el gallinero hace falta un gallo para que nazcan gallinas." },
    { 2, PI_ITEM, ITEM_RES0 + R_PIEDRA, "Piedra de color", "Vetas de la Cantera",
      "Piedritas de colores que se aspiran de las vetas de la Cantera A\xA4" "il. Cada veta da 3 al d\xA1" "a.\nDisp\xA0" "ralas en el taller, junto a tu casa: sirven para muchas mejoras." },
    { 2, PI_ITEM, ITEM_RES0 + R_RESINA, "Resina", "Vetas del Denso Verde",
      "Resina dorada y pegajosa de los \xA0" "rboles del Denso Verde. Se aspira de sus vetas.\nEl taller la usa para la mochila, la vida y el jetpack." },
    { 2, PI_ITEM, ITEM_RES0 + R_CRISTAL, "Cristal", "Dentro de una cueva",
      "Cristales celestes que solo crecen dentro de la Cueva A\xA4" "il, al norte de la cantera.\nSirven para las mejoras m\xA0" "s fuertes: la vida y el tanque de agua." },
    { 2, PI_ITEM, ITEM_RES0 + R_CONCHA, "Concha", "En la arena de La Playa",
      "Conchas rayadas de La Playa. Hay muchas en la arena.\nEl taller las usa para la mochila, las botas y el tanque de agua." },
    { 2, PI_ITEM, ITEM_RES0 + R_CORAL, "Coral", "Junto al mar",
      "Coral rojo que solo sale en la orilla, muy cerca del mar slime. \xAD" "No te acerques demasiado!\nSirve para las botas, el jetpack, la vida y el tanque." },
    { 2, PI_ITEM, ITEM_RES0 + R_PIEZA, "Pieza antigua", "Entre columnas viejas",
      "Piezas de m\xA0" "quinas que nadie sabe qui\x82" "n construy\xA2" ". Est\xA0" "n tiradas en Las Ruinas.\nEl taller las usa para las mejoras m\xA0" "s avanzadas." },
    { 3, PI_ZONE, 3, "El Rancho", "Tu hogar",
      "Tu hogar: una cuenca rodeada de monta\xA4" "as con una sola puerta al norte.\nAqu\xA1" " est\xA0" "n tu casa (dormir y guardar), el mercado de plorts, el taller y las parcelas: corrales, huertos, silos, gallineros y estanques.\nEn el rancho no aparecen slimes silvestres: el lugar es para los tuyos." },
    { 3, PI_ZONE, 4, "La Ca\xA4" "ada", "Se compra en un letrero",
      "Una ampliaci\xA2" "n del rancho al este. Se compra en el letrero de su entrada por $2000.\nTrae 3 parcelas m\xA0" "s para que tu rancho siga creciendo, y un port\xA2" "n al fondo que sale directo al Denso Verde." },
    { 3, PI_ZONE, 4, "El Mirador", "Se compra en un letrero",
      "Una ampliaci\xA2" "n del rancho al oeste, entre tu rancho y el mar. Se compra en el letrero de su entrada por $5000.\nTrae 4 parcelas y una loma con un mirador de madera: desde arriba ves todo el mapa. Su port\xA2" "n del oeste baja a La Playa." },
    { 3, PI_ZONE, 2, "Llanuras Slime", "Afuera del rancho",
      "La pradera abierta que rodea tu rancho. Aqu\xA1" " viven los Fresa, crecen bayas, ra\xA1" "ces y Lunas, y corretean las gallinas.\nTiene un lago y un r\xA1" "o de agua dulce: ah\xA1" " puedes llenar el tanque de agua. De noche salen las Hadas." },
    { 3, PI_ZONE, 5, "Denso Verde", "Un bosque al este",
      "Un bosque de \xA0" "rboles gigantes al este. Viven los Ambar y los Lim\xA2" "n, y crecen calabazas y pepinos.\nDe sus \xA0" "rboles se saca resina. En un claro duerme el Gordo Ambar." },
    { 3, PI_ZONE, 6, "Cantera A\xA4" "il", "Rocas azules al norte",
      "Una cantera de roca azulada al norte. Viven los Ar\xA0" "ndanos y los Lava, y crecen moras.\nTiene vetas de piedras de colores, al Gordo Lava y la entrada a una cueva." },
    { 3, PI_ZONE, 0, "Cueva A\xA4" "il", "Al norte de la cantera",
      "Una cueva oscura al norte de la Cantera A\xA4" "il. Ah\xA1" ", y solo ah\xA1" ", crecen los cristales.\nDicen que alguien dej\xA2" " una c\xA0" "psula en lo m\xA0" "s hondo." },
    { 3, PI_ZONE, 7, "Las Ruinas", "Muy al noreste",
      "Restos de construcciones antiguas con columnas de piedra. Viven los Antiguos y crecen naranjas.\nAqu\xA1" " se encuentran piezas antiguas, y el Gordo Antiguo espera muchas frutas." },
    { 3, PI_ZONE, 8, "La Playa", "Detr\xA0" "s del risco del oeste",
      "Al oeste, detr\xA0" "s de un risco con un solo paso (y otro desde El Mirador): arena, conchas, coral... y el mar slime. En sus pozas de agua dulce viven los Slimes de Agua.\nEl mar slime es espeso y no se puede nadar. Si te hundes pierdes la mochila y despiertas junto a tu casa a las 6:00." },
    { 4, PI_NOTE, 0, "Mi primer Fresa", "C\xA0" "psula en las Llanuras",
      "Mi primer slime fue un Fresa. Le puse Chicle. Me segu\xA1" "a a todos lados y se com\xA1" "a TODO lo que dejaba en la mesa.\nUn consejo: los slimes contentos sueltan plorts, y los plorts se venden en el mercado. Pero no vendas muchos del mismo tipo el mismo d\xA1" "a: el precio baja.\n- Lupe" },
    { 4, PI_NOTE, 1, "Bienvenida", "C\xA0" "psula en las Llanuras",
      "Si est\xA0" "s leyendo esto, ya eres el nuevo ranchero. \xAD" "Bienvenido!\nMe llamo Lupe. Cuid\x82" " este rancho muchos a\xA4" "os antes que t\xA3" ". Escond\xA1" " c\xA0" "psulas como esta por todo el mapa, con algo de dinero y unas notas. Consid\x82" "ralas mi regalo.\nBusca bien: me gustaban los rincones pegados a los riscos.\n- Lupe" },
    { 4, PI_NOTE, 2, "El mar slime", "C\xA0" "psula en las Llanuras",
      "Detr\xA0" "s de este risco est\xA0" " la playa. Es preciosa, pero ten cuidado con el mar slime: es espeso como atole. Una vez me ca\xA1" " y despert\x82" " junto a mi casa sin la mochila.\nLas conchas de la arena y el coral de la orilla valen la pena. Nom\xA0" "s no te quedes so\xA4" "ando viendo las olas.\n- Lupe" },
    { 4, PI_NOTE, 3, "Arboles gigantes", "C\xA0" "psula en el Denso Verde",
      "El Denso Verde me hac\xA1" "a sentir chiquita. Esos \xA0" "rboles ya eran viej\xA1" "simos cuando yo llegu\x82" ".\nLa resina que sueltan sirve para casi todo en el taller. Y los Lim\xA2" "n... \xAD" "ay, los Lim\xA2" "n! Si no les pones muros altos, amaneces con medio corral vac\xA1" "o.\n- Lupe" },
    { 4, PI_NOTE, 4, "Don Gordo", "C\xA0" "psula en el Denso Verde",
      "Hay un slime ENORME dormido en un claro del bosque. Le dije Don Gordo. Le avent\x82" " verduras toda una tarde y no pasaba nada... hasta que de pronto: \xAD" "PUM!\nLlovieron plorts. Y donde estaba qued\xA2" " una plataforma que me llevaba directo al rancho. Nunca entend\xA1" " c\xA2" "mo.\n- Lupe" },
    { 4, PI_NOTE, 5, "Huertos", "C\xA0" "psula en el Denso Verde",
      "Los slimes comen mucho. MUCHO. Cuando me cans\x82" " de salir a juntar calabazas, empec\x82" " a sembrarlas en el rancho.\nDispara una fruta o verdura al depositador del huerto: las verduras llenan la tierra de matas y las frutas dan un \xA0" "rbol enorme. Con el irrigador cosechas dos veces al d\xA1" "a.\n- Lupe" },
    { 4, PI_NOTE, 6, "Ojo con el Lava", "C\xA0" "psula en la Cantera",
      "La primera vez que agarr\x82" " un Lava con la mano me quem\x82" " los dedos. Aprende de m\xA1" " y usa la aspiradora.\nA los Lava les encanta la carne, sobre todo el gallo. Un gallinero cerca de su corral te ahorra muchos viajes.\n- Lupe" },
    { 4, PI_NOTE, 7, "Carnada de moras", "C\xA0" "psula en la Cantera",
      "Los Ar\xA0" "ndanos huelen una mora desde lej\xA1" "simos. Una vez dej\x82" " una canasta en la cantera y en un minuto ten\xA1" "a diez Ar\xA0" "ndanos encima.\nSi los quieres juntar, ponles moras de carnada. Nunca falla.\n- Lupe" },
    { 4, PI_NOTE, 8, "La cueva", "C\xA0" "psula en una cueva",
      "Encontr\x82" " esta cueva persiguiendo a un Ar\xA0" "ndano. Adentro brillan cristales que no he visto en ning\xA3" "n otro lugar.\nDej\x82" " esta c\xA0" "psula aqu\xA1" " porque sab\xA1" "a que solo alguien curioso de verdad llegar\xA1" "a hasta el fondo. Felicidades: eres de los m\xA1" "os.\n- Lupe" },
    { 4, PI_NOTE, 9, "\xA8" "Qui\x82" "n hizo esto?", "C\xA0" "psula en Las Ruinas",
      "Pas\x82" " muchas noches en Las Ruinas pregunt\xA0" "ndome qui\x82" "n levant\xA2" " estas columnas. Las piezas que encuentras tiradas parecen partes de m\xA0" "quinas... \xA8" "m\xA0" "quinas para slimes?\nLos Antiguos son los \xA3" "nicos que viven aqu\xA1" ". Duermen la siesta como si cuidaran el lugar.\n- Lupe" },
    { 4, PI_NOTE, 10, "Nunca tres", "C\xA0" "psula en Las Ruinas",
      "Un d\xA1" "a un Fresa se comi\xA2" " un plort de Ar\xA0" "ndano y se volvi\xA2" " algo nuevo: grande, de dos colores, \xAD" "y daba plorts de los dos!\nPero escucha bien: NUNCA dejes que un largo se coma un tercer plort. Lo que sale de ah\xA1" " no es bonito. Si pasa, busca agua.\n- Lupe" },
    { 4, PI_NOTE, 11, "Noches de Hadas", "C\xA0" "psula en La Playa",
      "Mis noches favoritas eran las de Hadas. Salen cuando oscurece y flotan como lucecitas.\nCon el sol se desvanecen. Tard\x82" " a\xA4" "os en descubrir que una luz especial en el corral las hace quedarse. Ahora t\xA3" " ya lo sabes.\n- Lupe" },
    { 4, PI_NOTE, 12, "M\xA0" "s all\xA0" " del mar", "C\xA0" "psula en La Playa",
      "En los d\xA1" "as claros, desde esta esquina se alcanza a ver otra tierra del otro lado del mar slime.\nDicen que all\xA0" " hay slimes que nunca hemos visto. Alg\xA3" "n d\xA1" "a voy a construir un barco para ir a conocerlos.\n- Lupe" },
    { 4, PI_NOTE, 13, "Hasta pronto", "C\xA0" "psula en La Playa",
      "Cuando encuentres todas mis notas, vas a conocer este lugar tan bien como yo.\nMe fui en un barco a buscar esa tierra del otro lado del mar. El rancho ahora es tuyo: cu\xA1" "dalo, quiere a tus slimes y nunca dejes de explorar.\nNos vemos del otro lado.\n- Lupe" },
};
/* ---- FIN TEXTOS ---- */

/* numero de algunas entradas (el orden de la lista de textos) */
#define PE_AGUA    7                        /* v76 */
#define PE_LARGO   8
#define PE_AMAL    9
#define PE_GORDO   10
#define PE_FOOD0   11
#define PE_RES0    20
#define PE_RANCH   26
#define PE_CANADA  27
#define PE_MIRADOR 28                       /* v72 */
#define PE_CAVE    32
#define PE_NOTE0   35
static const signed char pediaZoneEntry[NUM_ZONES] = { 29, PE_RANCH, 30, 31, 33, 34 };   /* por zona (Z_...) */
static const char *const pediaCatName[PEDIA_CATS] = { "SLIMES", "COMIDA", "RECURSOS", "ZONAS", "NOTAS" };
static u32 pediaSeen[2], pediaRead[2];      /* bits: ya la viste / ya la leiste (se guardan) */
static int pediaOpen = 0, pediaCat = 0, pediaSel[PEDIA_CATS], pediaRd = -1, pediaPg = 0, pediaQuiet = 0;
static char pediaLn[PEDIA_MAXLN][PEDIA_COLS + 1];
static int pediaLines = 0;
#define PEDIA_HAS(b, i)  (((b)[(i) >> 5] >> ((i) & 31)) & 1)
#define PEDIA_SET(b, i)  ((b)[(i) >> 5] |= 1u << ((i) & 31))
typedef char pediaCabeEnElGuardado[(PEDIA_N <= 64) ? 1 : -1];

static int pediaFirst(int cat) { int i; for (i = 0; i < PEDIA_N; i++) if (pediaDef[i].cat == cat) return i; return 0; }
static int pediaCount(int cat) { int i, n = 0; for (i = 0; i < PEDIA_N; i++) n += pediaDef[i].cat == cat; return n; }
static int pediaNumSeen(int cat, int onlyNew)
{
    int i, n = 0;
    for (i = 0; i < PEDIA_N; i++)
        if ((cat < 0 || pediaDef[i].cat == cat) && PEDIA_HAS(pediaSeen, i) && (!onlyNew || !PEDIA_HAS(pediaRead, i))) n++;
    return n;
}

/* La descubres: se marca y sale un aviso abajo (loud = 0: sin aviso, p. ej. la nota de una capsula) */
/* v72: corre un lugar los bits desde 'at' (una entrada nueva en medio, en partidas de antes) */
static void pediaShift(u32 *b, int at)
{
    unsigned long long v = ((unsigned long long)b[1] << 32) | b[0];
    unsigned long long lo = v & ((1ull << at) - 1);
    v = ((v >> at) << (at + 1)) | lo;
    b[0] = (u32)v;  b[1] = (u32)(v >> 32);
}
static void pediaUnlock(int id, int loud)
{
    static char msg[40];
    if (id < 0 || id >= PEDIA_N || PEDIA_HAS(pediaSeen, id)) return;
    PEDIA_SET(pediaSeen, id);
    if (pediaQuiet || !loud) return;
    snprintf(msg, sizeof msg, strlen(pediaDef[id].name) <= 12 ? "Slimepedia: %s" : "Pedia: %s", pediaDef[id].name);
    noteText = msg;  noteTimer = 200;  hudDirty = 1;
    if (!sndPlayF(SN_SELECCION, 90, 64, 21000)) sfxPlay(DutyCycle_12, 1900, 2400, 6, 50, 0, 64);
}
static void pediaUnlockKind(int t, int loud)                /* un slime (puro, largo o amalgama) */
{
    if (IS_AMAL(t)) { pediaUnlock(PE_AMAL, loud); return; }
    if (IS_LARGO(t)) pediaUnlock(PE_LARGO, loud);
    pediaUnlock(partA(t), loud);
    pediaUnlock(partB(t), loud);
}
static void pediaUnlockItem(int k, int loud)                /* algo de la mochila o suelto */
{
    if (k < 0 || k >= NUM_ITEMS) return;
    if (IS_SLIME(k)) pediaUnlock(k - ITEM_SLIME0, loud);
    else if (IS_FOOD(k)) pediaUnlock(PE_FOOD0 + k - ITEM_FOOD0, loud);
    else if (IS_RES(k)) pediaUnlock(PE_RES0 + k - ITEM_RES0, loud);
}

/* Cada 16 cuadros: lo que tienes cerca se descubre */
static void pediaScan(f32 px, f32 pz)
{
    int i, z;
#define PNEAR(x, z, r)  (abs((x) - px) < I2F(r) && abs((z) - pz) < I2F(r))
    for (z = 0; z < NUM_ZONES; z++) if ((mapZones >> z) & 1) pediaUnlock(pediaZoneEntry[z], 1);
    if (caveIn) pediaUnlock(PE_CAVE, 1);
    if (expOpen & EXP_CANADA) pediaUnlock(PE_CANADA, 1);
    if (expOpen & EXP_MIRADOR) pediaUnlock(PE_MIRADOR, 1);
    for (i = 0; i < MAX_SLIMES; i++)
        if (slimes[i].active && !slimes[i].sucked && PNEAR(slimes[i].x, slimes[i].z, 11)) pediaUnlockKind(slimes[i].type, 1);
    for (i = 0; i < NUM_GORDOS; i++)
        if (PNEAR(I2F(gordoDef[i].x), I2F(gordoDef[i].z), 16)) pediaUnlock(PE_GORDO, 1);
    for (i = 0; i < MAX_ITEMS; i++)
        if (items[i].active && !items[i].sucked && PNEAR(items[i].x, items[i].z, 9)) pediaUnlockItem(items[i].kind, 1);
    for (i = 0; i < MAX_PLANTS; i++)
        if (plants[i].active && (plants[i].plot < 0 || plants[i].stage > 0) && PNEAR(plants[i].x, plants[i].z, 7))
            pediaUnlock(PE_FOOD0 + plants[i].food, 1);
    for (i = 0; i < numObjs; i++)
        if (objs[i].kind == OBJ_VEIN && PNEAR(objs[i].x, objs[i].z, 8)) pediaUnlock(PE_RES0 + VEIN_RES(&objs[i]), 1);
    for (i = 0; i < NUM_SLOTS; i++) if (slots[i].count > 0) pediaUnlockItem(slots[i].item, 1);
#undef PNEAR
}

/* Partida de antes de la Slimepedia: se llena con lo que ya tenias (sin avisos) */
static void pediaFromState(void)
{
    int i;
    pediaQuiet = 1;
    pediaUnlock(PE_RANCH, 0);
    for (i = 0; i < NUM_ZONES; i++) if ((mapZones >> i) & 1) pediaUnlock(pediaZoneEntry[i], 0);
    if (expOpen & EXP_CANADA) pediaUnlock(PE_CANADA, 0);
    if (expOpen & EXP_MIRADOR) pediaUnlock(PE_MIRADOR, 0);
    for (i = 0; i < NUM_CAPS; i++) if ((capsOpen >> i) & 1) { pediaUnlock(PE_NOTE0 + i, 0);  if (i == 8) pediaUnlock(PE_CAVE, 0); }
    for (i = 0; i < NUM_GORDOS; i++) if (gordoFed[i] > 0 || ((gordoDone >> i) & 1)) pediaUnlock(PE_GORDO, 0);
    for (i = 0; i < MAX_SLIMES; i++) if (slimes[i].active) pediaUnlockKind(slimes[i].type, 0);
    for (i = 0; i < MAX_ITEMS; i++) if (items[i].active) pediaUnlockItem(items[i].kind, 0);
    for (i = 0; i < NUM_SPOTS; i++) if (plants[i].stage > 0) pediaUnlock(PE_FOOD0 + plants[i].food, 0);
    for (i = 0; i < NUM_RES; i++) if (resStore[i] > 0) pediaUnlock(PE_RES0 + i, 0);
    for (i = 0; i < NUM_SLOTS; i++) if (slots[i].count > 0) pediaUnlockItem(slots[i].item, 0);
    pediaQuiet = 0;
}

/* Acomoda el texto de una entrada en renglones de 28 letras (con un renglon vacio entre parrafos) */
static void pediaWrap(int id)
{
    const char *p = pediaDef[id].text;
    pediaLines = 0;
    while (*p && pediaLines < PEDIA_MAXLN) {
        int n = 0, cut = -1;
        while (p[n] && p[n] != '\n' && n < PEDIA_COLS) { if (p[n] == ' ') cut = n; n++; }
        if (p[n] && p[n] != '\n' && p[n] != ' ' && cut > 0) n = cut;       /* se corta en el ultimo espacio */
        memcpy(pediaLn[pediaLines], p, n);
        pediaLn[pediaLines][n] = 0;
        pediaLines++;
        p += n;
        if (*p == ' ') p++;
        else if (*p == '\n') {
            p++;
            if (*p && pediaLines % PEDIA_ROWS != 0 && pediaLines < PEDIA_MAXLN) pediaLn[pediaLines++][0] = 0;
        }
    }
}
static int pediaPages(void) { return pediaLines ? (pediaLines + PEDIA_ROWS - 1) / PEDIA_ROWS : 1; }

/* Texto con acentos (o sin ellos, con PEDIA_TILDES 0) */
static void pediaText(int col, int row, int pal, const char *s)
{
    char buf[40];
    int i;
    for (i = 0; s[i] && i < 39; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!PEDIA_TILDES && c >= 0x80 && c != 0xA4 && c != 0xA5)
            c = c == 0xA0 ? 'a' : c == 0x82 ? 'e' : c == 0xA1 ? 'i' : c == 0xA2 ? 'o' : c == 0xA3 || c == 0x81 ? 'u' :
                c == 0x90 ? 'E' : c == 0x9A ? 'U' : c == 0xA8 || c == 0xAD ? ' ' : c;
        buf[i] = (char)c;
    }
    buf[i] = 0;
    uiText(col, row, pal, "%s", buf);
}

/* ---- dibujitos de cada entrada (8x8; sc = 3 para el grande de la pagina) ---- */
static const char *const IC_LARGO[8] = { "..1122..", ".111222.", "11112222", "13412342", "11112222", "11112222", ".111222.", "........" };
static const char *const IC_NOTE[8]  = { ".11111..", ".122211.", ".133321.", ".122221.", ".133331.", ".122221.", ".111111.", "........" };
static const char *const IC_ZONE[8]  = { "...2....", "..222...", ".22322..", "2222322.", "11111111", "13111311", "11111111", "........" };
static const char *const IC_QUEST[8] = { "..1111..", ".11..11.", ".....11.", "....11..", "...11...", "........", "...11...", "........" };
static const char *const IC_BLANK[8] = { "........", "........", "........", "........", "........", "........", "........", "........" };
static void pediaIconPat(int x, int y, const char *const pat[8], const int c[4], int sc)
{
    int i, j;
    if (sc <= 1) { uiIcon(x, y, pat, c); return; }
    for (j = 0; j < 8; j++)
        for (i = 0; i < 8 && pat[j][i]; i++)
            if (pat[j][i] >= '1' && pat[j][i] <= '4') uiFill(x + i * sc, y + j * sc, x + i * sc + sc, y + j * sc + sc, c[pat[j][i] - '1']);
}
static void pediaIcon(int x, int y, int id, int sc)
{
    const PediaEntry *e = &pediaDef[id];
    int c[4];
    if (!PEDIA_HAS(pediaSeen, id)) {
        c[0] = c[1] = c[2] = c[3] = UC_OFF;
        pediaIconPat(x, y, IC_QUEST, c, sc);
        return;
    }
    switch (e->icon) {
    case PI_SLIME: case PI_GORDO:
        c[0] = UC_SLIME0 + e->arg;  c[1] = UC_MOUTH;  c[2] = UC_WHITE;  c[3] = UC_BLACK;
        pediaIconPat(x, y, IC_SLIME, c, sc);
        break;
    case PI_LARGO:
        c[0] = UC_SLIME0 + 0;  c[1] = UC_SLIME0 + 1;  c[2] = UC_WHITE;  c[3] = UC_BLACK;
        pediaIconPat(x, y, IC_LARGO, c, sc);
        break;
    case PI_AMAL:
        c[0] = UC_SLIME0 + 5;  c[1] = UC_BAR;  c[2] = UC_BAR;  c[3] = UC_BLACK;
        pediaIconPat(x, y, IC_AMAL, c, sc);
        break;
    case PI_ITEM:
        if (sc <= 1) { uiItemIcon(x, y, e->arg); break; }
        {                                                      /* el grande: los mismos colores que uiItemIcon */
            int k = e->arg;
            if (IS_RES(k)) {
                int r = k - ITEM_RES0;
                c[0] = UC_RESD0 + r;  c[1] = UC_RES0 + r;  c[2] = UC_WHITE;  c[3] = UC_WHITE;
                if (r == R_PIEZA) { c[0] = UC_OFF;  c[2] = UC_RESD0 + r; }
                pediaIconPat(x, y, IC_RES[r], c, sc);
            } else {
                int f = k - ITEM_FOOD0;
                c[0] = UC_FOOD0 + f;  c[1] = UC_FOODD0 + f;  c[2] = UC_WHITE;  c[3] = UC_BAR;
                pediaIconPat(x, y, FOOD_IS_MEAT(f) ? IC_MEAT : FOOD_IS_FRUIT(f) ? IC_FRUIT : IC_VEG, c, sc);
            }
        }
        break;
    case PI_ZONE:
        c[0] = UC_MAP0 + e->arg * 2;  c[1] = UC_MAP0 + 2;  c[2] = UC_WHITE;  c[3] = UC_WHITE;
        if (e->arg == 0) c[1] = UC_MAP0 + 1;                    /* la cueva: montana oscura */
        else if (e->arg == 2) c[1] = UC_MAP0 + 0;
        pediaIconPat(x, y, IC_ZONE, c, sc);
        break;
    default:
        c[0] = UC_SHADE;  c[1] = UC_WHITE;  c[2] = UC_OFF;  c[3] = UC_OFF;
        pediaIconPat(x, y, IC_NOTE, c, sc);
        break;
    }
}

/* ---- la lista (usa la plantilla de menu de lista) ---- */
#define PEDIA_ARR_Y0  26                    /* flechas < > de la pestana (pagina anterior / siguiente) */
#define PEDIA_ARR_Y1  44
#define PEDIA_ARL_X0  184
#define PEDIA_ARL_X1  212
#define PEDIA_ARR_X0  216
#define PEDIA_ARR_X1  244
static void pediaMenuDef(ListMenu *m)
{
    static char hint[24], tab[24];
    int cat = pediaCat, first = pediaFirst(cat), n = pediaCount(cat), sel = pediaSel[cat];
    int pg = sel / PEDIA_PER, i, id = first + sel;
    memset(m, 0, sizeof *m);
    m->id = 20 + cat * 8 + pg;                                  /* cada pagina es otra pantalla (iconos distintos) */
    m->title = "SLIMEPEDIA";
    snprintf(hint, sizeof hint, "Visto %d/%d", pediaNumSeen(-1, 0), PEDIA_N);
    m->hint = hint;
    if (n > PEDIA_PER) snprintf(tab, sizeof tab, "%s %d/%d", pediaCatName[cat], pg + 1, (n + PEDIA_PER - 1) / PEDIA_PER);
    else snprintf(tab, sizeof tab, "%s", pediaCatName[cat]);
    m->tab = tab;
    m->big = 1;
    m->count = n - pg * PEDIA_PER;
    if (m->count > PEDIA_PER) m->count = PEDIA_PER;
    m->sel = sel % PEDIA_PER;
    for (i = 0; i < m->count; i++) {
        int k = first + pg * PEDIA_PER + i;
        m->icon[i] = IC_BLANK;                                  /* el lugar del icono (el de color se pinta despues) */
        if (!PEDIA_HAS(pediaSeen, k)) { m->name[i] = "???";  m->state[i] = LM_NOTHING; }
        else { m->name[i] = pediaDef[k].name;  m->state[i] = PEDIA_HAS(pediaRead, k) ? LM_NOTHING : LM_NEW; }
    }
    if (PEDIA_HAS(pediaSeen, id)) { m->button = "TOCA PARA LEER";  m->desc = "A:leer B:cerrar L/R:seccion"; }
    else                          { m->button = "SIN DESCUBRIR";   m->desc = pediaDef[id].hint; }
    m->note = NULL;
}
static void pediaDrawList(void)
{
    ListMenu m;
    int i, first, pg;
    pediaMenuDef(&m);
    lmDraw(&m);
    first = pediaFirst(pediaCat);  pg = pediaSel[pediaCat] / PEDIA_PER;
    for (i = 0; i < m.count; i++) pediaIcon(24, (TOUCH_Y0 / 8 + 1 + i * 2) * 8, first + pg * PEDIA_PER + i, 1);
    if (!PEDIA_TILDES) {                                        /* sin acentos: se reescriben los nombres y la pista */
        for (i = 0; i < m.count; i++)
            pediaText(5, TOUCH_Y0 / 8 + 1 + i * 2, i == m.sel ? TX_ONSEL : TX_NORMAL, m.name[i]);
        pediaText(2, 22, TX_DIM, m.desc);
    }
    uiRRect(PEDIA_ARL_X0, PEDIA_ARR_Y0 + 2, PEDIA_ARL_X1, PEDIA_ARR_Y1 - 2, UC_BTN, UC_BTNB, 4, 1, -1);
    uiRRect(PEDIA_ARR_X0, PEDIA_ARR_Y0 + 2, PEDIA_ARR_X1, PEDIA_ARR_Y1 - 2, UC_BTN, UC_BTNB, 4, 1, -1);
    uiText(24, 4, TX_WHITE, "<");
    uiText(28, 4, TX_WHITE, ">");
    uiEnd();
}

/* ---- una pagina para leer ---- */
#define PEDIA_BTN_Y0  158
#define PEDIA_BTN_Y1  186
static void pediaDrawRead(void)
{
    const PediaEntry *e = &pediaDef[pediaRd];
    int pages = pediaPages(), i, r0 = pediaPg * PEDIA_ROWS;
    uiBegin(4, 7, pediaRd, pediaPg, pages);
    uiBackground();
    uiPanel(3, 3, 253, 31);
    pediaIcon(8, 8, pediaRd, 1);
    pediaText(3, 1, TX_ACCENT, e->name);
    uiText(3, 2, TX_DIM, "%s", pediaCatName[e->cat]);
    if (pages > 1) uiText(19, 2, TX_DIM, "pag %d/%d", pediaPg + 1, pages);
    pediaIcon(224, 5, pediaRd, 3);                             /* el dibujito en grande */
    uiPanel(3, 37, 253, 155);
    for (i = 0; i < PEDIA_ROWS && r0 + i < pediaLines; i++)
        pediaText(2, 6 + i, (e->cat == 4 && pediaLn[r0 + i][0] == '-') ? TX_ACCENT : TX_NORMAL, pediaLn[r0 + i]);
    if (pediaPg > 0) { uiButton(21, 8, 64);  uiText(4, 21, TX_WHITE, "<"); }
    uiButton(21, 72, 184);
    uiText(13, 21, TX_WHITE, "VOLVER");
    if (pediaPg + 1 < pages) { uiButton(21, 192, 248);  uiText(27, 21, TX_WHITE, ">"); }
    uiEnd();
}
static void pediaDraw(void) { if (pediaRd >= 0) pediaDrawRead(); else pediaDrawList(); }

/* ---- botones y toques ---- */
static void pediaOpenNow(void) { pediaOpen = 1;  pediaRd = -1;  noteTimer = 0;  hudDirty = 1;  SFX_BLIP(); }
static void pediaClose(void)   { pediaOpen = 0;  pediaRd = -1;  hudDirty = 1;  SFX_BLIP(); }
static void pediaStartRead(void)
{
    int id = pediaFirst(pediaCat) + pediaSel[pediaCat];
    if (!PEDIA_HAS(pediaSeen, id)) { SFX_ERROR();  return; }
    pediaRd = id;  pediaPg = 0;
    pediaWrap(id);
    PEDIA_SET(pediaRead, id);
    hudDirty = 1;  SFX_BLIP();
}
static void pediaSection(int d)
{
    pediaCat = (pediaCat + PEDIA_CATS + d) % PEDIA_CATS;
    hudDirty = 1;  SFX_BLIP();
}
/* pagina anterior / siguiente de la lista: al terminar una seccion pasa a la otra (se hojea todo el libro) */
static void pediaListPage(int d)
{
    int n = pediaCount(pediaCat), pg = pediaSel[pediaCat] / PEDIA_PER + d, pages = (n + PEDIA_PER - 1) / PEDIA_PER;
    if (pg < 0) {
        pediaCat = (pediaCat + PEDIA_CATS - 1) % PEDIA_CATS;
        n = pediaCount(pediaCat);
        pediaSel[pediaCat] = ((n - 1) / PEDIA_PER) * PEDIA_PER;
    } else if (pg >= pages) {
        pediaCat = (pediaCat + 1) % PEDIA_CATS;
        pediaSel[pediaCat] = 0;
    } else pediaSel[pediaCat] = pg * PEDIA_PER;
    hudDirty = 1;  SFX_BLIP();
}
static void pediaKeys(u32 down)
{
    if (!pediaOpen) return;
    if (pediaRd >= 0) {                                         /* leyendo */
        int pages = pediaPages();
        if (down & (KEY_RIGHT | KEY_R | KEY_A | KEY_DOWN)) {
            if (pediaPg + 1 < pages) { pediaPg++;  hudDirty = 1;  SFX_BLIP(); }
            else if (down & KEY_A) { pediaRd = -1;  hudDirty = 1;  SFX_BLIP(); }   /* A en la ultima pagina: a la lista */
        } else if (down & (KEY_LEFT | KEY_L | KEY_UP)) {
            if (pediaPg > 0) { pediaPg--;  hudDirty = 1;  SFX_BLIP(); }
        } else if (down & KEY_B) { pediaRd = -1;  hudDirty = 1;  SFX_BLIP(); }
        return;
    }
    {
        int n = pediaCount(pediaCat);
        if (down & KEY_DOWN) { pediaSel[pediaCat] = (pediaSel[pediaCat] + 1) % n;  hudDirty = 1;  SFX_BLIP(); }
        else if (down & KEY_UP) { pediaSel[pediaCat] = (pediaSel[pediaCat] + n - 1) % n;  hudDirty = 1;  SFX_BLIP(); }
        else if (down & KEY_RIGHT) pediaListPage(1);
        else if (down & KEY_LEFT) pediaListPage(-1);
        else if (down & KEY_R) pediaSection(1);
        else if (down & KEY_L) pediaSection(-1);
        else if (down & KEY_A) pediaStartRead();
        else if (down & KEY_B) pediaClose();
    }
}
/* first = 1 en el primer cuadro del toque (los botones solo responden ahi) */
static void pediaTouch(int px, int py, int first)
{
    if (pediaRd >= 0) {
        int pages = pediaPages();
        if (!first || py < PEDIA_BTN_Y0 || py >= PEDIA_BTN_Y1) return;
        if (px < 68) { if (pediaPg > 0) { pediaPg--;  hudDirty = 1;  SFX_BLIP(); } }
        else if (px >= 188) { if (pediaPg + 1 < pages) { pediaPg++;  hudDirty = 1;  SFX_BLIP(); } }
        else { pediaRd = -1;  hudDirty = 1;  SFX_BLIP(); }
        return;
    }
    if (py >= PEDIA_ARR_Y0 && py < PEDIA_ARR_Y1 && px >= PEDIA_ARL_X0 - 4) {
        if (first) pediaListPage(px < (PEDIA_ARL_X1 + PEDIA_ARR_X0) / 2 ? -1 : 1);
        return;
    }
    {
        ListMenu m;
        int idx, pg = pediaSel[pediaCat] / PEDIA_PER;
        pediaMenuDef(&m);
        idx = lmHit(&m, py);
        if (idx >= 0 && idx < m.count) {
            int s = pg * PEDIA_PER + idx;
            if (s != pediaSel[pediaCat]) { pediaSel[pediaCat] = s;  hudDirty = 1;  SFX_BLIP(); }
            else if (first) pediaStartRead();                  /* tocar otra vez la elegida: leer */
        } else if (idx == LM_BUTTON && first) pediaStartRead();
    }
}

/* ================================================================== */
/* v67: TEXTO EN LA PANTALLA DE ARRIBA (para la pausa)                 */
/* El motor principal dibuja el 3D en BG0. Encima va una consola de    */
/* texto en BG1 (VRAM F, 16 KB: letra en 0..8 KB y mapa en 8 KB).      */
/* Se escribe en topMap (memoria) y se copia en el VBlank.             */
/* ================================================================== */
static u16 topMap[32 * 24];
static u16 *topConMap = NULL;
static int topPending = 0;
static void topInit(void)
{
    static PrintConsole topCon;
    PrintConsole *con;
    vramSetBankF(VRAM_F_MAIN_BG);
    con = consoleInit(&topCon, 1, BgType_Text4bpp, BgSize_T_256x256, 4, 0, true, true);
    topConMap = (u16 *)bgGetMapPtr(con->bgId);
    bgSetPriority(con->bgId, 0);
    bgSetPriority(0, 1);                                     /* el 3D (BG0) queda debajo del texto */
    BG_PALETTE[0 * 16 + 15] = RGB15(31, 31, 31);             /* normal */
    BG_PALETTE[1 * 16 + 15] = RGB15(31, 26, 12);             /* resaltado */
    BG_PALETTE[2 * 16 + 15] = RGB15(22, 22, 20);             /* tenue */
    BG_PALETTE[3 * 16 + 15] = RGB15(8, 5, 2);                /* sobre la opcion elegida */
    BG_PALETTE[5 * 16 + 15] = RGB15(31, 13, 11);             /* aviso */
    memset(topMap, 0, sizeof topMap);
    {
        int i;
        for (i = 0; i < 32 * 24; i++) topMap[i] = ' ';
    }
    topPending = 1;
}
static void topClear(void) { int i; for (i = 0; i < 32 * 24; i++) topMap[i] = ' ';  topPending = 1; }
static void topText(int col, int row, int pal, const char *s)
{
    if ((unsigned)row >= 24) return;
    for (; *s && col < 32; s++, col++)
        if (col >= 0) topMap[row * 32 + col] = (u16)((unsigned char)*s | (pal << 12));
    topPending = 1;
}
static void topTextC(int row, int pal, const char *s) { topText((32 - (int)strlen(s)) / 2, row, pal, s); }
static void topPresent(void)                                 /* justo despues del VBlank */
{
    if (!topPending) return;
    topPending = 0;
    DC_FlushRange(topMap, sizeof topMap);
    if (topConMap) dmaCopy(topMap, topConMap, sizeof topMap);
}

/* ================================================================== */
/* v81: TUTORIAL (como el del original: un cuadrito con lo que toca    */
/* hacer; al hacerlo sale palomita y pasa al siguiente).               */
/* Se apaga y prende en el menu de inicio (boton X) y en la pausa.     */
/* Si esta apagado no se ve nada, pero el paso en que vas se guarda.   */
/* Los TEXTOS estan en tutText (2 renglones de hasta 30 letras).       */
/* ================================================================== */
enum { TUT_MOVE, TUT_VAC, TUT_PUT, TUT_FEED, TUT_PLORT, TUT_MAP, TUT_SELL, TUT_TALLER, TUT_N };
static const char *const tutText[TUT_N + 1][2] = {
    { "Camina con la cruceta.",          "Gira la camara con Y y A." },
    { "Aspira un slime: manten R",       "apuntandole con la mira." },
    { "Dispara el slime en el corral:",  "toca la pantalla de abajo." },   /* v82: ya hay un corral desde el principio */
    { "Dale de comer: aspira fruta o",   "verdura y disparala adentro." },
    { "Comio! Aspira el plort",          "que solto." },
    { "Toca MAPA (abajo) para ver",      "donde esta el Mercado." },
    { "Vende el plort: disparalo en",    "el Mercado, junto a la casa." },
    { "Las Mejoras: en la maquina al",   "pie de la escalera. (SELECT)" },
    { "Listo! Junta mas slimes,",        "explora y gana dinero." },
};
static int tutOn = 1;                       /* la opcion (se guarda en slimeranch.cfg) */
static int tutStep = 0;                     /* el paso en que vas (se guarda en la partida); TUT_N = terminado */
static int tutOkT = 0;                      /* > 0: el paso ya se hizo, se ve la palomita */
static int tutEndT = 0;                     /* > 0: el mensaje final */
static int tutDirty = 1, tutShown = 0;
static f32 tutX0 = 0, tutZ0 = 0;            /* donde empezaste (para "camina") */
static int tutSold = 0;                     /* se vendio un plort */
#define TUT_OK_FRAMES   80
#define TUT_END_FRAMES  420
#define TUT_ROW         2                   /* renglones 2..4 de arriba (el medidor de fps usa el 0 y el 1) */
static int tutVisible(void) { return tutOn && (tutStep < TUT_N || tutEndT > 0); }
static int popT = 0, popRow = -1;
static void tutClear(void)
{
    int r;
    for (r = TUT_ROW; r < TUT_ROW + 3; r++) topText(0, r, 0, "                                ");
    tutShown = 0;
}
static void tutHide(void)                   /* al entrar a la casa o salir al menu: tambien se va el "+$" (v82) */
{
    if (popRow >= 0) { topText(13, popRow, 0, "      ");  popRow = -1; }
    popT = 0;
    tutClear();
}
static void tutText2(void)
{
    char b[34];
    int s = tutEndT > 0 ? TUT_N : tutStep;
    tutClear();
    if (!tutVisible()) { tutDirty = 0;  return; }
    if (tutEndT > 0) snprintf(b, sizeof b, "TUTORIAL TERMINADO");
    else snprintf(b, sizeof b, "%s TUTORIAL %d/%d", tutOkT > 0 ? "[v]" : "[ ]", tutStep + 1, TUT_N);
    topText(1, TUT_ROW, 1, b);                 /* v84: desde la columna 1 (caben 30 letras) */
    if (tutOkT > 0) topText(1, TUT_ROW + 1, 1, "Bien hecho!");
    else { topText(1, TUT_ROW + 1, 0, tutText[s][0]);  topText(1, TUT_ROW + 2, 0, tutText[s][1]); }
    tutShown = 1;  tutDirty = 0;
}
/* El cuadrito: un panel oscuro transparente (verde cuando sale la palomita) */
static void pauseQuad(int x0, int y0, int x1, int y1, double z, int alpha, int id, int col);
static void uiSaveTheme(void);
static void tutOverlay(void)
{
    if (!tutVisible()) return;
    glLoadIdentity();
    /* v85: cuadro azul oscuro casi opaco, franja del titulo un poco mas clara, orilla fina azul claro y
     * rayita verde a la izquierda (v84 tenia una capa dorada detras que lo dejaba amarillo y feo).
     * Cada capa con su ID: en la DS lo translucido con el mismo ID no se dibuja encima de si mismo. */
    {
        const int ok = (tutOkT > 0 || tutEndT > 0);
        const int x0 = 3, x1 = 253, y0 = TUT_ROW * 8 - 4, y1 = TUT_ROW * 8 + 27;
        const int edge = ok ? RGB15(12, 26, 14) : RGB15(13, 19, 27);
        pauseQuad(x0, y0, x1, y1, 0.44, 27, 10, ok ? RGB15(2, 9, 4) : RGB15(2, 3, 8));                 /* el cuadro */
        pauseQuad(x0, y0, x1, TUT_ROW * 8 + 9, 0.43, 29, 12, ok ? RGB15(4, 14, 6) : RGB15(5, 8, 16));    /* franja del titulo */
        pauseQuad(x0, y0 - 1, x1, y0, 0.42, 30, 13, edge);                                              /* orilla fina */
        pauseQuad(x0, y1, x1, y1 + 1, 0.42, 30, 13, edge);
        pauseQuad(x1, y0 - 1, x1 + 1, y1 + 1, 0.42, 30, 13, edge);
        pauseQuad(x0, y0, x0 + 3, y1, 0.41, 31, 11, ok ? RGB15(31, 26, 12) : RGB15(9, 27, 14));          /* rayita (verde; dorada al lograrlo) */
    }
    glPolyFmt(POLY_OPACO);
}

/* ---- v67: PAUSA ---- */
#define PAUSE_X0  210                       /* el boton: debajo del boton MAPA */
#define PAUSE_X1  248
#define PAUSE_Y0  171
#define PAUSE_Y1  187
static int pauseSel = 0, pauseConfirm = 0;
static void drawPauseButton(int paused)
{
    uiRRect(PAUSE_X0, PAUSE_Y0, PAUSE_X1, PAUSE_Y1, UC_BTN, UC_BTNB, 4, 1, -1);
    if (paused) {                                            /* en pausa: triangulo de "seguir" */
        int y;
        for (y = 0; y < 9; y++) uiFill(225, 175 + y, 225 + 1 + (y < 5 ? y : 8 - y) * 2, 176 + y, UC_WHITE);
    } else {
        uiFill(224, 175, 227, 184, UC_WHITE);
        uiFill(231, 175, 234, 184, UC_WHITE);
    }
}
/* Pixel de la pantalla de arriba -> punto pegado a la camara (z = PZ) */
#define PZ_  0.41
#define PXV(x, z)  ((v16)(((x) - 128) * floattov16((z) * 0.6371 * 256.0 / 192.0) / 128))
#define PYV(y, z)  ((v16)((96 - (y)) * floattov16((z) * 0.6371) / 96))
static void pauseQuad(int x0, int y0, int x1, int y1, double z, int alpha, int id, int col)
{
    v16 Z = floattov16(-z);
    glPolyFmt(POLY_ALPHA(alpha) | POLY_CULL_NONE | POLY_ID(id));
    glColor(col);
    glBegin(GL_QUADS);
    glVertex3v16(PXV(x0, z), PYV(y1, z), Z);  glVertex3v16(PXV(x1, z), PYV(y1, z), Z);
    glVertex3v16(PXV(x1, z), PYV(y0, z), Z);  glVertex3v16(PXV(x0, z), PYV(y0, z), Z);
    glEnd();
}
static void pauseOverlay(void)
{
    int row = 10 + pauseSel * 3;
    glLoadIdentity();
    pauseQuad(-8, -8, 264, 200, 0.44, 14, 7, RGB15(0, 0, 2));               /* todo mas oscuro */
    pauseQuad(16, 44, 240, 188, 0.43, 25, 8, RGB15(9, 6, 3));               /* el panel (madera) */
    pauseQuad(24, row * 8 - 4, 232, row * 8 + 12, 0.42, 31, 9, RGB15(29, 23, 8));   /* la opcion elegida */
    glPolyFmt(POLY_OPACO);
}
static void pauseText(void)
{
    topClear();
    topTextC(7, 1, "- PAUSA -");
    topTextC(10, pauseSel == 0 ? 3 : 0, "Seguir jugando");
    topTextC(13, pauseSel == 1 ? 3 : 0, "Volver al menu principal");
    topTextC(16, pauseSel == 2 ? 3 : 0, tutOn ? "Tutorial: SI" : "Tutorial: NO");   /* v81 */
    if (pauseConfirm) {
        topTextC(19, 5, "A otra vez: salir");
        topTextC(21, 5, "Se pierde lo no guardado");
    } else {
        topTextC(19, 2, "A: elegir   B: seguir");
        topTextC(21, 2, "Todo esta detenido");
    }
}
/* La pausa: el juego no avanza; arriba se ve el mundo quieto y oscuro con el menu. 1 = volver al menu principal */
static void renderScene(f32 px, f32 py, f32 pz, int yaw, int pitch, int vac);
static void audioFrame(void);
static void drawHud(int region);
static int pausedNow = 0;
static int pauseMenu(f32 px, f32 py, f32 pz, int yaw, int pitch, int region)
{
    int tf = (keysHeld() & KEY_TOUCH) ? -9999 : 0, dirty = 1, ret = -1;   /* el toque que abrio la pausa no cuenta */
    pauseSel = 0;  pauseConfirm = 0;
    sndStopAll();
    SFX_BLIP();
    pausedNow = 1;
    drawHud(region);                                         /* abajo: el boton cambia a "seguir" */
    while (ret < 0) {
        u32 held, down;
        int act = -1;
        scanKeys();
        held = keysHeld();
        down = keysDown();
        if (down & KEY_DOWN) { pauseSel = (pauseSel + 1) % 3;  pauseConfirm = 0;  dirty = 1;  SFX_BLIP(); }
        if (down & KEY_UP)   { pauseSel = (pauseSel + 2) % 3;  pauseConfirm = 0;  dirty = 1;  SFX_BLIP(); }
        if (down & KEY_A) act = pauseSel;
        if (down & (KEY_B | KEY_START)) act = 0;
        if (held & KEY_TOUCH) tf++; else tf = 0;
        if (tf == 2) {                                       /* abajo solo responde el boton (seguir) */
            touchPosition t;
            touchRead(&t);
            if (t.px >= PAUSE_X0 - 4 && t.px < PAUSE_X1 + 4 && t.py >= PAUSE_Y0 - 4 && t.py < PAUSE_Y1 + 4) act = 0;
        }
        if (act == 0) ret = 0;
        else if (act == 2) {                                 /* v81: prender o apagar el tutorial */
            tutOn ^= 1;  uiSaveTheme();  dirty = 1;  SFX_BLIP();
        } else if (act == 1) {
            if (pauseConfirm) ret = 1;
            else { pauseConfirm = 1;  dirty = 1;  SFX_BLIP(); }
        }
        if (dirty) { pauseText();  dirty = 0; }
        renderScene(px, py, pz, yaw, pitch, -1);             /* sin aspiradora ni mira */
        pauseOverlay();
        audioFrame();
        glFlush(2);
        swiWaitForVBlank();
        uiPresent();
        topPresent();
    }
    topClear();
    swiWaitForVBlank();
    topPresent();
    pausedNow = 0;
    hudDirty = 1;
    tutDirty = 1;                                            /* v81: la pausa borro el cuadrito de texto */
    SFX_BLIP();
    return ret;
}

/* Lo de siempre: hora, dinero, energia, mochila y ayuda */
static int countRanch(void);

/* v80: medidor de cuadros por segundo (L + SELECT en el juego lo prende y apaga).
 * fps = cuadros dibujados en el ultimo segundo; ms = lo que tardo el cuadro mas lento en
 * calcular y mandar el dibujo (si pasa de 16 ms, ya no da para 60 fps). */
#ifdef MUS_CLOCK_STUB
unsigned stubTiming;
#endif
static int showFps = 0, fpsShown = 0, fpsMs = 0, fpsFrames = 0;
static int fpsMsL = 0, fpsMsD = 0;
#define VBL_TICKS 560190u                   /* una pasada de la pantalla en ciclos del reloj (263 lineas x 2130) */
static u32 lastFrameT = 0;                  /* v80: velocidad fija */
static int pace30 = 0;                      /* v84: modo 30 fps parejo (ver pacingUpdate) */
static int fpsStepsSeen = 0, fpsStepsShown = 0;          /* del cuadro mas lento: juego (J) y dibujo (D) */
/* v80: se escribe en la pantalla de ARRIBA (esquina de arriba a la derecha), encima del 3D */
static void fpsTop(void)
{
    char b[16];
    if (showFps) snprintf(b, sizeof b, "%2dfps %2dms", fpsShown, fpsMs > 99 ? 99 : fpsMs);
    else         snprintf(b, sizeof b, "          ");
    topText(21, 0, 1, b);
    if (showFps) snprintf(b, sizeof b, "%sJ%2d D%2d", pace30 ? "30 " : ((fpsStepsShown & 2) ? "x2 " : "   "), mini(fpsMsL, 99), mini(fpsMsD, 99));   /* juego / dibujo; x2 = dio 2 pasos */
    else         snprintf(b, sizeof b, "          ");
    topText(21, 1, 1, b);
}
static u32 fpsT0 = 0, fpsWorst = 0, fpsDraw = 0;

/* v84: RITMO ESTABLE (Emi: los brincos de 60 a 47 se notan). En vez de cambiar de 60 a 30 y de regreso
 * cada vez que un cuadro se pasa un poquito, el juego se queda en un modo:
 *  - modo 60: 1 paso por cuadro. Un pico suelto solo repite una imagen (no se encadena).
 *    Si se tardan 3 cuadros dentro de 1 segundo, pasa al modo 30.
 *  - modo 30: siempre 2 pasos y 2 pasadas de la pantalla por cuadro (30 fps parejos, velocidad normal).
 *    Regresa a 60 solo cuando, por 3 segundos seguidos, UN paso + el dibujo cabria con holgura en 1 pasada. */
static int paceSlow = 0, paceWin = 0, paceFast = 0;
static int paceSkip = 0;                    /* v86: cuadro con un pico conocido (armar el terreno al caminar) */
#define PACE_SLOW_N    3                    /* cuadros lentos en 1 segundo para bajar a 30 */
#define PACE_FAST_N    90                   /* cuadros (a 30 fps = 3 s) holgados para subir a 60 */
static void pacingUpdate(u32 work, u32 draw, int nSteps)
{
    if (paceSkip) { paceSkip = 0;  return; }                            /* v86: el pico de armar trozos no cuenta */
    if (!pace30) {
        if (work > VBL_TICKS - VBL_TICKS / 16) paceSlow++;              /* no alcanzo (o casi) la pasada */
        if (++paceWin >= 60) { paceWin = 0;  paceSlow = 0; }
        if (paceSlow >= PACE_SLOW_N) { pace30 = 1;  paceFast = 0;  paceSlow = 0;  paceWin = 0; }
    } else {
        u32 one = (work - draw) / (u32)nSteps + draw;                   /* lo que costaria con 1 paso */
        if (one < VBL_TICKS * 13 / 16) paceFast++; else paceFast = 0;   /* con holgura (13.5 ms) */
        if (paceFast >= PACE_FAST_N) { pace30 = 0;  paceFast = 0;  paceSlow = 0;  paceWin = 0; }
    }
}

static void fpsFrame(u32 work, u32 draw)
{
    u32 now = cpuGetTiming();
    fpsFrames++;
    if (work > fpsWorst) { fpsWorst = work;  fpsDraw = draw; }
    if (now - fpsT0 >= (u32)BUS_CLOCK) {
        fpsShown = (int)((unsigned long long)fpsFrames * BUS_CLOCK / (now - fpsT0));
        fpsMs = (int)(fpsWorst / (BUS_CLOCK / 1000));
        fpsMsD = (int)(fpsDraw / (BUS_CLOCK / 1000));  fpsMsL = fpsMs - fpsMsD;
        fpsStepsShown = fpsStepsSeen;  fpsStepsSeen = 0;
        fpsFrames = 0;  fpsWorst = 0;  fpsT0 = now;
        if (showFps) fpsTop();
    }
}

static void drawHud(int region)
{
    int i;
    if (pediaOpen && menuPlot < 0 && !tallerOpen) { pediaDraw(); return; }       /* v65 */
    if (mapOpen && menuPlot < 0 && !tallerOpen) { drawMapScreen(gpx, gpz, mapYaw); return; }
    static const int clockC[4] = { UC_WHITE, UC_COIN, UC_WHITE, UC_WHITE };
    static const int boltC[4] = { UC_BOLT, UC_BOLT, UC_BOLT, UC_BOLT };

    if (menuPlot >= 0) {
        ListMenu m;
        plotMenuDef(&m);
        lmDraw(&m);
        uiEnd();
        return;
    }
    if (tallerOpen) {                                        /* v56: las mejoras del taller */
        ListMenu m;
        tallerMenuDef(&m);
        lmDraw(&m);
        uiEnd();
        return;
    }
    {
        int mode = nearSilo >= 0 ? 2 : marketOpen ? 3 : 4;
#define SLOT_ICON(k) (slots[k].count > 0 ? slots[k].item : -1)
        int y0, y1;
        if (mode == 2) {                                     /* en el silo, lo que se elige es la casilla del silo */
            y0 = (19 + (siloSel & 3)) * 8 - 1;  y1 = y0 + 11;
        } else {
            y0 = CARD_Y0(6 + selSlot * 2);  y1 = CARD_Y1(6 + selSlot * 2);
        }
        uiDyn(0, mode == 2 ? siloSel : selSlot, y0, y1);
        uiDyn(1, energy * 36 / ENERGY_MAX + (tired << 6) + (hp * 26 / HP_MAX << 7), 16, 24);   /* energia y vida (v57) */
        int machSig = 0;                                     /* v53: los iconos del alimentador o recolector */
        if (nearMach >= 0 && !marketOpen && nearSilo < 0) {
            int p = nearMach >> 1;
            machSig = (nearMach + 1) * 1000;
            if (nearMach & 1) machSig += (colAmt[p][0] ? colKind[p][0] + 1 : 0) * 10 + (colAmt[p][1] ? colKind[p][1] + 1 : 0);
            else machSig += feedAmt[p] ? feedKind[p] + 1 : 0;
        }
        if (nearTaller && !marketOpen && nearSilo < 0) machSig = 77777;   /* v56: iconos de los recursos */
        uiBegin(9, 1, mode == 2 ? selSlot : -1, SLOT_ICON(0), SLOT_ICON(1), SLOT_ICON(2), SLOT_ICON(3),
                heldLargo >= 0, mode, machSig);
#undef SLOT_ICON
    }
    uiBackground();

    /* arriba: hora, zona, dinero, energia y slimes con hambre */
    hudTop();
    uiIcon(8, 8, IC_CLOCK, clockC);
    uiText(2, 1, TX_NORMAL, "%02d:%02d", clockMinutes() / 60, clockMinutes() % 60);
    uiText(9, 1, TX_ACCENT, "%s", caveIn ? "Cueva A\xA4il" : zoneName[zone]);   /* v57 */
    uiIcon(72, 16, IC_BOLT, boltC);
    uiBar(82, 16, 120, 24, energy, ENERGY_MAX, tired ? UC_BTN : UC_BAR);
    {                                                     /* v57: la vida */
        static const int heartC[4] = { UC_HOUSE, UC_COINL, UC_HOUSE, UC_HOUSE };
        uiIcon(124, 16, IC_HEART, heartC);
        uiBar(134, 16, 162, 24, hp, HP_MAX, UC_HOUSE);
    }
    {
        int hc = countHungry();
        uiSlimeIcon(168, 16, 0);
        uiText(22, 2, hc ? TX_WARN : TX_DIM, "%2d hambre", hc);
    }

    /* la mochila */
    uiPanel(3, 37, 253, 110);
    if (heldLargo >= 0) {                                /* largo pegado: se suelta disparando */
        char nm[24];
        if (IS_AMAL(slimes[heldLargo].type)) snprintf(nm, sizeof nm, "BOQUILLA: AMALGAMA!");   /* v57 */
        else snprintf(nm, sizeof nm, "BOQUILLA: %s+%s", typeShort(partA(slimes[heldLargo].type)), typeShort(partB(slimes[heldLargo].type)));
        uiTab(2, 4, (int)strlen(nm));
        uiText(2, 4, TX_ONTAB, "%s", nm);
    } else {
        uiTab(2, 4, 7);
        uiText(2, 4, TX_ONTAB, "MOCHILA");
    }
    for (i = 0; i < NUM_SLOTS; i++) {
        int row = 6 + i * 2, sel = (i == selSlot);
        int tc = sel ? TX_ONSEL : TX_NORMAL;
        uiCard(row, 9, 247, sel);
        uiText(2, row, tc, "%d", i + 1);
        if (slots[i].count > 0) {
            uiItemIcon(32, row * 8, slots[i].item);
            uiText(5, row, tc, "%s", itemName[slots[i].item]);
            uiText(24, row, tc, "%2d/%d", slots[i].count, capOf(slots[i].item));
        } else
            uiText(5, row, sel ? TX_ONSEL : TX_DIM, "vacio");
    }

    /* el boton */
    uiButton(15, 28, 228);
    if (heldLargo >= 0) uiText(7, 15, TX_WHITE, "TOCA PARA SOLTARLO");
    else                uiText(7, 15, TX_WHITE, "TOCA PARA DISPARAR");

    /* abajo: silo, precios o controles */
    uiPanel(3, 139, 253, 189);
    if (nearSilo >= 0) {                                 /* panel del silo: 5 columnas x 4 filas (9 comidas y 8 plorts) */
        if (noteTimer > 0) uiText(2, 18, TX_WARN, "%.28s", noteText);
        else {
            uiText(2, 18, TX_ACCENT, "SILO");
            uiText(7, 18, TX_NORMAL, "%.13s", itemName[ITEM_FOOD0 + siloSel]);
            uiText(21, 18, TX_DIM, "R:sacar");
        }
        for (i = 0; i < SILO_KINDS; i++) {
            const char *nm = (i < NUM_FOODS) ? foodShort[i] : plortShort[i - NUM_FOODS];
            int col = 2 + (i >> 2) * 6, row = 19 + (i & 3), sel = (i == siloSel);   /* v76: 5 columnas con icono (17 clases) */
            (void)nm;
            if (sel) uiRRect(col * 8 - 2, row * 8 - 1, (col + 3) * 8 + 2, row * 8 + 9, UC_SEL, UC_SEL, 2, 1, -1);
            uiItemIcon(col * 8, row * 8, ITEM_FOOD0 + i);
            uiText(col + 1, row, sel ? TX_ONSEL : (siloAmt[nearSilo][i] ? TX_ACCENT : TX_DIM), "%2d", siloAmt[nearSilo][i]);
        }
        uiEnd();
        return;
    }
    if (marketOpen) {                                    /* junto al mercado con SELECT: los precios */
        uiText(2, 18, TX_ACCENT, "Precios del mercado");
        uiText(2, 21, TX_DIM, "SELECT: cerrar");
        for (i = 0; i < NUM_TYPES; i++) {
            int col = 2 + (i & 3) * 7, row = 19 + (i >> 2);
            uiItemIcon(col * 8, row * 8, ITEM_PLORT0 + i);
            uiText(col + 1, row, price[i] < basePrice[i] ? TX_WARN : TX_NORMAL, "$%d", price[i]);
        }
    } else {
        if (nearMach < 0 && !nearTaller) {
            uiText(2, 18, TX_DIM, upLevel[PU_JET] ? "D-pad mover  L saltar/volar" : "D-pad mover  L saltar");
            uiText(2, 19, TX_DIM, "Y/A girar  X/B mirar");
            uiText(2, 20, TX_DIM, "R aspirar  START correr");
        }
        uiButton(19, MAPBTN_X0 + 4, MAPBTN_X1);                  /* el boton del mapa */
        uiText(26, 19, TX_WHITE, "MAPA");
        drawPauseButton(pausedNow);                              /* v67: la pausa, debajo del mapa */
        if (nearTaller) {                                        /* v56: lo que hay en el deposito del taller */
            uiText(2, 18, TX_ACCENT, "TALLER");
            uiText(9, 18, TX_DIM, "deposito");
            for (i = 0; i < NUM_RES; i++) {
                int col = 2 + i * 4;
                uiItemIcon(col * 8, 19 * 8, ITEM_RES0 + i);
                uiText(col + 1, 19, resStore[i] ? TX_NORMAL : TX_DIM, "%d", resStore[i]);
            }
            uiText(2, 20, TX_DIM, "Dispara recursos aqui");
            uiText(2, 21, TX_ACCENT, "SELECT: mejoras");
        } else if (nearMach >= 0) {                              /* v53: lo que guarda la maquina */
            int p = nearMach >> 1, k;
            if ((nearMach & 1) == 0) {
                uiText(2, 18, TX_ACCENT, "ALIMENTADOR");
                if (feedAmt[p] > 0) {
                    uiItemIcon(16, 19 * 8, ITEM_FOOD0 + feedKind[p]);
                    uiText(4, 19, TX_NORMAL, "%.8s %d/%d", itemName[ITEM_FOOD0 + feedKind[p]], feedAmt[p], FEED_MAX);
                    uiText(2, 20, TX_DIM, "R: sacar");
                } else {
                    uiText(2, 19, TX_DIM, "Vacio:");
                    uiText(2, 20, TX_DIM, "dispara comida");
                }
                uiText(2, 21, TX_ACCENT, "SELECT: soltar comida ya");
            } else {
                uiText(2, 18, TX_ACCENT, "RECOLECTOR");
                uiText(13, 18, TX_DIM, "R: sacar");
                for (k = 0; k < 2; k++) {
                    int row = 19 + k, sel = (k == nearMachK);
                    uiText(2, row, sel ? TX_ACCENT : TX_DIM, "%s", k ? "Der" : "Izq");
                    if (colAmt[p][k] > 0) {
                        uiItemIcon(48, row * 8, ITEM_PLORT0 + colKind[p][k]);
                        uiText(7, row, sel ? TX_ACCENT : TX_NORMAL, "%-5.5s %2d/%d", plortShort[colKind[p][k]], colAmt[p][k], COL_MAX);
                    } else uiText(7, row, TX_DIM, "vacia");
                }
                uiText(2, 21, TX_ACCENT, "SELECT: recoger ya");
            }
        } else if (nearPlot >= 0) {
            if (plotType[nearPlot] == PLOT_EMPTY) uiText(2, 21, TX_ACCENT, "SELECT: construir aqui");
            else uiText(2, 21, TX_ACCENT, "%s SELECT:opciones", plotName[plotType[nearPlot]]);
        } else if (nearHouse)
            uiText(2, 21, TX_ACCENT, "Tu casa  SELECT: entrar");
        else if (nearMarket)
            uiText(2, 21, TX_ACCENT, "Mercado  SELECT: precios");
        else if (nearSign)
            uiText(2, 21, TX_ACCENT, "%s $%d: SELECT", expName[nearSign], expPrice[nearSign]);
        else if (region == 1) {
            int nr = countRanch();
            uiText(2, 21, nr >= RANCH_MAX ? TX_WARN : TX_DIM, "Slimes del rancho: %d/%d", nr, RANCH_MAX);
        } else {                                                 /* v65: lejos de todo, SELECT abre la Slimepedia */
            int nn = pediaNumSeen(-1, 1);
            if (nn) uiText(2, 21, TX_ACCENT, "SELECT: Slimepedia (%d)", nn);
            else    uiText(2, 21, TX_DIM, "SELECT: Slimepedia");
        }
    }
    if (noteTimer > 0)
        uiText(2, 22, TX_WARN, "%.24s", noteText);                /* v67: 24 letras (a la derecha va la pausa) */
    else if (saleMsgTimer > 0)
        uiText(2, 22, TX_GOOD, "Vendiste %s: +$%d", itemName[ITEM_PLORT0 + lastSaleType] + 6, lastSale);
    uiEnd();
}

/* ------------------------------------------------------------------ */
/* Objetos sueltos (comida y plorts)                                   */
/* ------------------------------------------------------------------ */

static int spawnItemIdx(int kind, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz)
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
        it->thrown = 0;
        pullTo[i] = 0;
        return i;
    }
    return -1;
}

static int spawnItem(int kind, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz)
{
    return spawnItemIdx(kind, x, y, z, vx, vy, vz) >= 0;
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
    f32 minIS;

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
            minIS = slimeRad(s->type) + ITEM_R;      /* los largos son mas anchos */

            dy = a->y - s->y;
            if (dy > slimeHgt(s->type) || dy < -floattof32(0.3)) continue;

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
    if (!IS_FOOD(it->kind) || ITEM_IS_MEAT(it->kind) || it->sucked || it->y > DEP_TOP) return;

    for (p = 0; p < NUM_SPOTS; p++) {
        Plant *pl = &plants[p];
        f32 dx, dz;
        if (!pl->active || pl->stage != 0 || pl->plot < 0) continue;
        dx = it->x - I2F(plotCX[pl->plot]);
        dz = it->z - (I2F(plotCZ[pl->plot]) - plotFl(pl->plot) * BTN_DZ);
        if (dx > DEP_R || dx < -DEP_R || dz > DEP_R || dz < -DEP_R) continue;

        pl->food = it->kind - ITEM_FOOD0;
        pl->stage = 1;
        pl->timer = GARDEN_GROW;
        pl->count = 0;
        it->active = 0;
        return;
    }
}

/* Las Hadas solo viven de noche: a la luz del dia se desvanecen a los 30 s,
 * salvo dentro de un corral con la mejora Luz lunar. */
static int hadaKept(const Slime *s)
{
    int i;
    for (i = 0; i < NUM_PLOTS; i++) {
        if (plotType[i] != PLOT_CORRAL || !(plotUp[i] & UP_NIGHT)) continue;
        if (abs(s->x - I2F(plotCX[i])) < I2F(PAD_HALF) && abs(s->z - I2F(plotCZ[i])) < I2F(PAD_HALF)) return 1;
    }
    return 0;
}

static void initSlime(Slime *s, int type, f32 x, f32 z);
/* v57: el jugador recibe dano (de (x, z): sale empujado) */
static void playerHurt(int dmg, f32 x, f32 z, const char *msg)
{
    f32 dx = gpx - x, dz = gpz - z, d = sqrtf32(mulf32(dx, dx) + mulf32(dz, dz));
    hp -= dmg;
    if (hp < 0) hp = 0;
    hurtFlash = 16;  hurtCalm = 300;
    if (d > floattof32(0.05)) { knockX = mulf32(divf32(dx, d), floattof32(0.22));  knockZ = mulf32(divf32(dz, d), floattof32(0.22)); }
    noteText = msg;  noteTimer = 150;
    sfxPlay(DutyCycle_50, 160, 70, 10, 110, 0, 64);
    sfxPlay(SFX_NOISE, 3000, 600, 8, 90, 0, 64);
    hudDirty = 1;
}

/* El amalgama se disuelve (agua) */
static void amalDissolve(Slime *s)
{
    s->active = 0;
    sfxAt(s->x, s->z, SFX_NOISE, 6000, 1500, 20, 100);   /* chhhh */
    noteText = "El amalgama se disolvio!";  noteTimer = 150;
    hudDirty = 1;
}

/* v70: TENTACULO del amalgama. Cuando un slime esta cerca (1.6 a 5.5) lo lanza (TONG_EXT cuadros),
 * lo atrapa y lo jala hasta su boca (se lo come al tocarlo). Si aspiras al slime atrapado, se suelta. */
#define TONG_MIN   floattof32(1.6)
#define TONG_MAX   floattof32(5.5)
#define TONG_EXT   10                                  /* cuadros para estirarse */
#define TONG_PULL  100                                 /* cuadros jalando como mucho */
#define TONG_SPEED floattof32(0.06)                    /* lo que jala por cuadro */
static short tongT[MAX_SLIMES], tongCd[MAX_SLIMES];
static signed char tongTo[MAX_SLIMES];
static int amalGrowlT = 0;
static void amalGrowl(const Slime *s, int vol)
{
    if (!sndAtF(SN_CHILLIDO1 + rand() % 3, s->x, s->z, vol, 16, 5200 + rand() % 1400))   /* su chillido, muy grave: un grunido */
        sfxAt(s->x, s->z, DutyCycle_50, 160 + rand() % 40, 90, 24, vol);
}
static void amalTongue(int i)
{
    Slime *s = &slimes[i];
    int j, best = -1;
    f32 bd = mulf32(TONG_MAX, TONG_MAX), dx, dz;
    if (tongT[i] > 0) {                                   /* ya esta afuera */
        Slime *o = &slimes[(int)tongTo[i]];
        if (!o->active || o->sucked || tongTo[i] == heldLargo || IS_AMAL(o->type) || tongT[i] > TONG_EXT + TONG_PULL) {
            tongT[i] = 0;  tongCd[i] = 120 + rand() % 90;  return;   /* se le escapo (o te lo llevaste) */
        }
        tongT[i]++;
        if (tongT[i] == TONG_EXT) { amalGrowl(s, 90);  sfxAt(o->x, o->z, DutyCycle_25, 1300, 700, 8, 70); }   /* lo atrapo */
        if (tongT[i] > TONG_EXT) {                        /* lo jala hacia la boca */
            f32 d;
            dx = s->x - o->x;  dz = s->z - o->z;
            d = sqrtf32(mulf32(dx, dx) + mulf32(dz, dz));
            if (d > TONG_SPEED) { o->x += mulf32(divf32(dx, d), TONG_SPEED);  o->z += mulf32(divf32(dz, d), TONG_SPEED); }
            o->vx = o->vz = 0;
            if (o->y > 0 && o->vy > 0) o->vy = 0;
            scaredT[(int)tongTo[i]] = 30;
        }
        return;
    }
    if (tongCd[i] > 0) { tongCd[i]--;  return; }
    for (j = 0; j < MAX_SLIMES; j++) {                    /* el slime mas cercano a su alcance */
        const Slime *o = &slimes[j];
        f32 d2;
        if (j == i || !o->active || IS_AMAL(o->type) || o->sucked || j == heldLargo || o->y > floattof32(1.0)) continue;
        dx = o->x - s->x;  dz = o->z - s->z;
        if (abs(dx) > TONG_MAX || abs(dz) > TONG_MAX) continue;
        d2 = mulf32(dx, dx) + mulf32(dz, dz);
        if (d2 < mulf32(TONG_MIN, TONG_MIN) || d2 >= bd) continue;
        bd = d2;  best = j;
    }
    if (best < 0) return;
    for (j = 0; j < MAX_SLIMES; j++) if (tongT[j] > 0 && tongTo[j] == best) return;   /* ya lo tiene otro */
    tongTo[i] = (signed char)best;  tongT[i] = 1;
    sfxAt(s->x, s->z, DutyCycle_25, 500, 1500, 6, 80);    /* fiuu: lanza el tentaculo */
}

/* v57: lo que hace el amalgama cada cuadro (saltar hacia su presa va en updateSlimes) */
static int amalBiteCd = 0, amalHeldT = 0;
static unsigned short amalLife[MAX_SLIMES];           /* v60: cuanto lleva vivo cada amalgama */
static void updateAmalgams(void)
{
    int i, j, nAmal = 0;
    if (amalBiteCd > 0) amalBiteCd--;
    if (amalGrowlT > 0) amalGrowlT--;
    for (i = 0; i < MAX_SLIMES; i++) {                    /* v60: al minuto se disuelve, este donde este */
        if (!slimes[i].active || !IS_AMAL(slimes[i].type)) { amalLife[i] = 0;  tongT[i] = 0;  tongCd[i] = 0;  continue; }
        if (++amalLife[i] >= AMAL_LIFE) {
            if (i == heldLargo) heldLargo = -1;
            slimes[i].sucked = 0;
            amalDissolve(&slimes[i]);
            amalLife[i] = 0;
        }
    }
    for (i = 0; i < MAX_SLIMES; i++) if (slimes[i].active && IS_AMAL(slimes[i].type)) nAmal++;
    /* pegado a la boquilla: al rato te muerde */
    if (heldLargo >= 0 && slimes[heldLargo].active && IS_AMAL(slimes[heldLargo].type)) {
        amalHeldT++;
        if (amalHeldT >= AMAL_HOLD && (amalHeldT - AMAL_HOLD) % 90 == 0)
            playerHurt(10, gpx, gpz, "Te muerde! Disparalo lejos!");
        else if (amalHeldT == AMAL_HOLD - 90) { noteText = "El amalgama se retuerce...";  noteTimer = 90;  hudDirty = 1; }
    } else amalHeldT = 0;
    for (i = 0; i < MAX_SLIMES; i++) {
        Slime *s = &slimes[i];
        f32 dx, dz;
        if (!s->active || !IS_AMAL(s->type) || s->sucked || i == heldLargo) { tongT[i] = 0;  continue; }
        if (isFrozen(s->x, s->z)) continue;
        amalTongue(i);                                       /* v70 */
        if (amalGrowlT <= 0 && abs(s->x - gpx) < I2F(12) && abs(s->z - gpz) < I2F(12)) {   /* v70: grune de vez en cuando */
            amalGrowl(s, 70);
            amalGrowlT = 180 + rand() % 180;
        }
        /* el agua lo disuelve (lago, rio, mar) */
        if (s->y <= floattof32(0.05) && waterAt(s->x, s->z) != W_NONE) { amalDissolve(s);  continue; }
        /* se come los slimes que toca */
        for (j = 0; j < MAX_SLIMES; j++) {
            Slime *o = &slimes[j];
            f32 r;
            if (j == i || !o->active || IS_AMAL(o->type) || o->sucked || j == heldLargo) continue;
            dx = o->x - s->x;  dz = o->z - s->z;  r = LARGO_R + slimeRad(o->type);
            if (abs(o->y - s->y) > LARGO_H || mulf32(dx, dx) + mulf32(dz, dz) > mulf32(r, r)) continue;
            o->active = 0;
            if (tongT[i] > 0 && tongTo[i] == j) { tongT[i] = 0;  tongCd[i] = 150 + rand() % 90; }   /* v70: se lo trago */
            sfxAt(s->x, s->z, DutyCycle_50, 300, 80, 14, 110);     /* ñam oscuro */
            if (++s->owed >= 2 && nAmal < AMAL_MAX) {               /* lleno: se divide en dos */
                int k;
                s->owed = 0;
                for (k = 0; k < MAX_SLIMES; k++) if (!slimes[k].active) {
                    initSlime(&slimes[k], T_AMAL, s->x + LARGO_R * 2, s->z);
                    slimes[k].vy = floattof32(0.2);  slimes[k].vx = floattof32(0.06);  slimes[k].hunger = 0;
                    nAmal++;
                    break;
                }
            }
            break;
        }
        /* te muerde si estas pegado */
        dx = gpx - s->x;  dz = gpz - s->z;
        if (amalBiteCd == 0 && !s->thrown && s->y < floattof32(1.0) && mulf32(dx, dx) + mulf32(dz, dz) < mulf32(floattof32(1.35), floattof32(1.35))) {
            playerHurt(AMAL_BITE, s->x, s->z, "Te mordio un amalgama!");
            amalBiteCd = 70;
        }
    }
}

/* v57: el agua disparada: disuelve al amalgama que toca y se acaba al caer */
static void updateWaterShots(void)
{
    int i, j;
    for (i = 0; i < MAX_ITEMS; i++) {
        Item *it = &items[i];
        if (!it->active || !IS_WATER(it->kind) || it->sucked) continue;
        for (j = 0; j < MAX_SLIMES; j++) {
            Slime *s = &slimes[j];
            f32 dx, dz, r = LARGO_R + floattof32(0.35);
            if (!s->active || !IS_AMAL(s->type) || j == heldLargo) continue;
            dx = it->x - s->x;  dz = it->z - s->z;
            if (it->y > s->y + LARGO_H + floattof32(0.3) || it->y + floattof32(0.3) < s->y) continue;
            if (mulf32(dx, dx) + mulf32(dz, dz) > mulf32(r, r)) continue;
            amalDissolve(s);
            it->active = 0;
            break;
        }
        if (it->active && it->y <= 0) {                       /* toco el suelo: salpica y se acaba */
            sfxAt(it->x, it->z, SFX_NOISE, 4000, 2000, 5, 50);
            it->active = 0;
        }
    }
}

static void updateHadas(void)
{
    int i, day = (skyT >= HADA_DAY_T);

    for (i = 0; i < MAX_SLIMES; i++) {
        Slime *s = &slimes[i];
        if (!s->active || !hasPart(s->type, T_HADA) || s->sucked) continue;   /* tambien los largos con Hada */
        if (!day || hadaKept(s)) s->fade = 0;
        else if (++s->fade >= HADA_FADE) s->active = 0;
    }
}

/* ---- v53: Alimentador y Recolector ---- */
static f32 machX(int p, int m)
{
    const int fl = plotFl(p);                            /* v85: girada 180 si la parcela mira al sur */
    return m ? I2F(plotCX[p]) + fl * (I2F(PAD_HALF) - MACH_GAP - COL_HX) : I2F(plotCX[p]) - fl * (I2F(PAD_HALF) - MACH_GAP - FEED_HX);
}
static f32 machZ(int p)        { return I2F(plotCZ[p]) - plotFl(p) * (I2F(PAD_HALF) + MACH_HZ + floattof32(0.1)); }
static int hasMach(int p, int m)
{
    return plotType[p] == PLOT_CORRAL && !PLOT_LOCKED(p) && (plotUp[p] & (m ? UP_COLLECTOR : UP_FEEDER));
}
/* x de la boquilla k del recolector (0 = la izquierda viendola de frente, 1 = la derecha) */
static f32 nozX(int p, int k) { return machX(p, 1) + plotFl(p) * (k ? -NOZ_DX : NOZ_DX); }
static int inCorral(int p, f32 x, f32 z)
{
    f32 h = I2F(PAD_HALF), cx = I2F(plotCX[p]), cz = I2F(plotCZ[p]);
    return x >= cx - h && x <= cx + h && z >= cz - h && z <= cz + h;
}
/* En que boquilla cabe un plort de tipo t (o -1): primero la que ya tiene ese tipo, luego una vacia */
static int colSlotFor(int p, int t)
{
    int k;
    for (k = 0; k < 2; k++) if (colAmt[p][k] > 0 && colKind[p][k] == t) return colAmt[p][k] < COL_MAX ? k : -1;
    for (k = 0; k < 2; k++) if (colAmt[p][k] == 0) return k;
    return -1;
}
static void machWarn(const char *msg)
{
    if (machWarnCd > 0) return;
    noteText = msg;  noteTimer = 150;  machWarnCd = 90;
    SFX_ERROR();
    hudDirty = 1;
}
/* El alimentador suelta una comida dentro del corral */
static int feedDrop(int p)
{
    f32 z = I2F(plotCZ[p]) - plotFl(p) * (I2F(PAD_HALF) - floattof32(0.9));
    if (feedAmt[p] <= 0) return 0;
    if (spawnItem(ITEM_FOOD0 + feedKind[p], machX(p, 0), floattof32(1.4), z,
                  floattof32(0.01) * ((rand() % 5) - 2), floattof32(0.04), floattof32(0.06) + floattof32(0.01) * (rand() % 4)) < 0) return 0;
    feedAmt[p]--;
    hudDirty = 1;
    return 1;
}
/* El recolector empieza a jalar todos los plorts del corral que le caben. Devuelve cuantos. */
static int colSweep(int p)
{
    int i, n = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        Item *it = &items[i];
        if (!it->active || it->sucked || !IS_PLORT(it->kind) || pullTo[i]) continue;
        if (!inCorral(p, it->x, it->z)) continue;
        if (colSlotFor(p, it->kind - ITEM_PLORT0) < 0) continue;
        pullTo[i] = (signed char)(p + 1);
        n++;
    }
    return n;
}
/* Lo que disparas a la boquilla de una maquina: si es lo que acepta se guarda, si no rebota */
static void machIntake(Item *it)
{
    int p, m;
    for (p = 0; p < NUM_PLOTS; p++) {
        for (m = 0; m < 2; m++) {
            f32 dx, dz, hx = m ? COL_HX : FEED_HX;
            int ok = 0;
            if (!hasMach(p, m)) continue;
            dx = it->x - machX(p, m);
            dz = plotFl(p) * (it->z - (machZ(p) - plotFl(p) * MACH_HZ));   /* v85: medido hacia afuera del frente */
            dx = plotFl(p) * dx;
            if (dx < -hx - floattof32(0.2) || dx > hx + floattof32(0.2) || dz < -floattof32(0.6) || dz > floattof32(0.3)) continue;
            if (it->y < floattof32(0.3) || it->y > floattof32(2.0)) continue;
            if (m == 0) {
                int k = it->kind - ITEM_FOOD0;
                if (!IS_FOOD(it->kind)) machWarn("El alimentador es para comida");
                else if (feedAmt[p] > 0 && feedKind[p] != k) {
                    static char msg[32];
                    snprintf(msg, sizeof msg, "Este alimentador tiene %s", itemName[ITEM_FOOD0 + feedKind[p]]);
                    machWarn(msg);
                } else if (feedAmt[p] >= FEED_MAX) machWarn("El alimentador esta lleno");
                else { feedKind[p] = k;  feedAmt[p]++;  ok = 1; }
            } else {
                int t = it->kind - ITEM_PLORT0, k = (plotFl(p) * (it->x - machX(p, 1)) > 0) ? 0 : 1;
                if (!IS_PLORT(it->kind)) machWarn("El recolector es para plorts");
                else if (colAmt[p][k] > 0 && colKind[p][k] != t) machWarn("Esa boquilla tiene otro plort");
                else if (colAmt[p][k] >= COL_MAX) machWarn("Esa boquilla esta llena");
                else { colKind[p][k] = t;  colAmt[p][k]++;  ok = 1; }
            }
            if (ok) {
                it->active = 0;
                hudDirty = 1;
            } else {                                         /* rebota hacia ti */
                it->z = machZ(p) - plotFl(p) * (MACH_HZ + floattof32(0.65));
                it->vz = -plotFl(p) * floattof32(0.08);
                it->vx = -(it->vx >> 1);
                it->vy = floattof32(0.08);
                it->thrown = 1;
            }
            return;
        }
    }
}

static void updateCorralUpgrades(void)
{
    int p, i;
    if (machWarnCd > 0) machWarnCd--;
    for (p = 0; p < NUM_PLOTS; p++) {
        if (machFlash[p][0] > 0) machFlash[p][0]--;
        if (machFlash[p][1] > 0) machFlash[p][1]--;
        if (plotType[p] != PLOT_CORRAL || PLOT_LOCKED(p)) continue;

        /* alimentador: suelta comida mientras haya slimes con hambre (sin llenar el corral de comida) */
        if (hasMach(p, 0) && feedAmt[p] > 0 && (tick % FEED_FRAMES) == (p * 7) % FEED_FRAMES) {
            int hungry = 0, food = 0;
            for (i = 0; i < MAX_SLIMES; i++) {
                Slime *s = &slimes[i];
                if (!s->active || s->sucked || s->hunger < HUNGER_EAT) continue;
                if (inCorral(p, s->x, s->z)) hungry++;
            }
            for (i = 0; i < MAX_ITEMS; i++)
                if (items[i].active && !items[i].sucked && IS_FOOD(items[i].kind) && inCorral(p, items[i].x, items[i].z)) food++;
            if (hungry > 0 && food < (hungry < 4 ? hungry : 4)) feedDrop(p);
        }
        /* recolector: cada 20 s jala todos los plorts del corral */
        if (hasMach(p, 1) && (tick % COL_EVERY) == (p * 97) % COL_EVERY) colSweep(p);
    }

    /* los plorts que va jalando un recolector viajan flotando hasta el */
    for (i = 0; i < MAX_ITEMS; i++) {
        Item *it = &items[i];
        int p, k;
        f32 tx, tz, dx, dz, d, st;
        if (!pullTo[i]) continue;
        p = pullTo[i] - 1;
        if (!it->active || it->sucked || !hasMach(p, 1)) { pullTo[i] = 0; continue; }
        tx = machX(p, 1);                                    /* hasta la maquina, por dentro del muro */
        tz = I2F(plotCZ[p]) - plotFl(p) * (I2F(PAD_HALF) - floattof32(0.8));
        dx = tx - it->x;  dz = tz - it->z;
        d = sqrtf32(mulf32(dx, dx) + mulf32(dz, dz));
        if (d < floattof32(0.5)) {
            k = colSlotFor(p, it->kind - ITEM_PLORT0);
            if (k >= 0) {
                colKind[p][k] = it->kind - ITEM_PLORT0;
                colAmt[p][k]++;
                it->active = 0;
                hudDirty = 1;
            }
            pullTo[i] = 0;
            continue;
        }
        st = d < PULL_SPEED ? d : PULL_SPEED;
        it->x += divf32(mulf32(dx, st), d);
        it->z += divf32(mulf32(dz, st), d);
        it->y = floattof32(0.35);
        it->vx = it->vy = it->vz = 0;
        it->ignoreVac = 4;
    }
    /* lo que llega a la boquilla de una maquina */
    for (i = 0; i < MAX_ITEMS; i++) {
        Item *it = &items[i];
        if (!it->active || it->sucked || pullTo[i] || it->kind < ITEM_FOOD0) continue;
        machIntake(it);
    }
}

/* SELECT junto a una maquina: el alimentador suelta 3 comidas ya y el recolector pasa ya */
static void machButton(int nm)
{
    int p = nm >> 1, m = nm & 1;
    machFlash[p][m] = 30;
    if (m == 0) {
        int n = 0;
        while (n < 3 && feedDrop(p)) n++;
        if (n) { noteText = "El alimentador solto comida";  SFX_BLIP(); }
        else   { noteText = "El alimentador esta vacio";  SFX_ERROR(); }
    } else {
        if (colSweep(p)) { noteText = "Recolectando plorts...";  SFX_BLIP(); }
        else             { noteText = "No hay plorts que recoger";  SFX_ERROR(); }
    }
    noteTimer = 150;
    hudDirty = 1;
}

/* Aspirar frente a una maquina saca lo que guarda (del recolector: la boquilla a la que apuntas) */
static void machExtract(int vac)
{
    int p, m, k;
    if (machTimer > 0) machTimer--;
    if (!vac || nearMach < 0 || machTimer > 0) return;
    p = nearMach >> 1;  m = nearMach & 1;
    if (m == 0) {
        if (feedAmt[p] <= 0 || !storeItem(ITEM_FOOD0 + feedKind[p])) return;
        feedAmt[p]--;
    } else {
        k = nearMachK;
        if (colAmt[p][k] <= 0) return;
        if (!storeItem(ITEM_PLORT0 + colKind[p][k])) return;
        colAmt[p][k]--;
    }
    machTimer = SILO_EJECT;
    nozAbsorb = ABSORB_FRAMES;
    hudDirty = 1;
}

/* Maquina cuyo frente tienes cerca (o -1). Tambien elige la boquilla a la que apuntas. */
static int machNear(f32 px, f32 pz)
{
    int p, m, best = -1;
    f32 bd = mulf32(MACH_NEAR, MACH_NEAR);
    for (p = 0; p < NUM_PLOTS; p++)
        for (m = 0; m < 2; m++) {
            f32 dx, dz, d2, fz;
            if (!hasMach(p, m)) continue;
            fz = machZ(p) - plotFl(p) * MACH_HZ;
            if (plotFl(p) * (pz - fz) > 0) continue;         /* solo desde el frente (fuera del corral) */
            dx = px - machX(p, m);
            if (dx > (m ? COL_HX : FEED_HX)) dx -= (m ? COL_HX : FEED_HX);
            else if (dx < -(m ? COL_HX : FEED_HX)) dx += (m ? COL_HX : FEED_HX);
            else dx = 0;
            dz = pz - fz;
            d2 = mulf32(dx, dx) + mulf32(dz, dz);
            if (d2 < bd) { bd = d2; best = p * 2 + m; }
        }
    if (best >= 0 && (best & 1)) {
        int p2 = best >> 1, k;
        f32 ax = px + mulf32(camFX, floattof32(1.5)), b0, b1;
        b0 = abs(ax - nozX(p2, 0));  b1 = abs(ax - nozX(p2, 1));
        k = (b1 < b0) ? 1 : 0;
        if (k != nearMachK) { nearMachK = k;  hudDirty = 1; }
    }
    return best;
}

/* Cuantas gallinas y gallos hay dentro de un gallinero */
static void coopCount(int p, int *nG, int *nR)
{
    int i;
    f32 h = I2F(PAD_HALF), cx = I2F(plotCX[p]), cz = I2F(plotCZ[p]);
    *nG = *nR = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        Item *it = &items[i];
        if (!it->active || it->sucked || !ITEM_IS_MEAT(it->kind)) continue;
        if (it->x < cx - h || it->x > cx + h || it->z < cz - h || it->z > cz + h) continue;
        if (it->kind == ITEM_FOOD0 + F_GALLO) (*nR)++; else (*nG)++;
    }
}

/* Gallinero (v46):
 *  - Gallina + gallo: cada COOP_FRAMES nace una gallina (a veces un gallo). Con 3 gallinas o mas, dos.
 *  - Solo gallinas (2 o mas): mucho mas lento (1 de cada 3 veces) y solo nacen gallinas.
 *  - Solo gallos: nada. Hasta COOP_MAX en total. */
static int coopTurn[NUM_PLOTS];
/* v60: el nido esta frente a la puertita de la casita */
#define NEST_X(p)  I2F(plotCX[p])
#define NEST_Z(p)  (I2F(plotCZ[p] + PAD_HALF - 2) - floattof32(1.7))
/* Cada manana el nido se llena segun las gallinas que viven en el gallinero:
 * con gallo, 10 por gallina (hasta 4); solo gallinas (2 o mas), 2 por gallina. */
static void coopMorning(void)
{
    int p, nG, nR, add;
    for (p = 0; p < NUM_PLOTS; p++) {
        if (plotType[p] != PLOT_COOP) continue;
        coopCount(p, &nG, &nR);
        add = (nG >= 1 && nR >= 1) ? 10 * mini(nG, 4) : (nG >= 2) ? 2 * nG : 0;
        coopStock[p] = mini(COOP_STOCK, coopStock[p] + add);
    }
}
/* v60: 6:00 = todo se llena; 18:00 = solo los huertos con irrigador */
static void ranchRefill(int evening)
{
    int i;
    for (i = 0; i < NUM_SPOTS; i++) {
        Plant *p = &plants[i];
        if (!p->active || p->plot < 0 || plotType[p->plot] != PLOT_GARDEN || p->stage != 2) continue;
        if (evening && !(plotUp[p->plot] & UP_IRRIG)) continue;
        p->count = gardenCap(p->plot);
        p->timer = 0;                                    /* v68: todas las piezas de vuelta */
    }
    if (!evening) coopMorning();
    hudDirty = 1;
}
static void updateCoops(void)
{
    int p, k;
    for (p = 0; p < NUM_PLOTS; p++) {
        int nG, nR, births = 0;
        f32 cx, cz;
        if (plotType[p] != PLOT_COOP || (tick % COOP_FRAMES) != p * 17) continue;
        coopCount(p, &nG, &nR);
        coopTurn[p]++;
        if (nG >= 1 && nR >= 1) births = (nG >= 3) ? 2 : 1;
        else if (nG >= 2 && coopTurn[p] % 3 == 0) births = 1;
        cx = I2F(plotCX[p]);
        cz = I2F(plotCZ[p]);
        for (k = 0; k < births && nG + nR < COOP_MAX; k++) {
            int br = (nR >= 1 && nR < 2 && (rand() & 3) == 0) ? F_GALLO : F_GALLINA;   /* pocos gallos: 1 de cada 4 */
            if (spawnItemIdx(ITEM_FOOD0 + br, cx + I2F((rand() % 7) - 3), floattof32(0.3), cz + I2F((rand() % 5) - 4), 0, 0, 0) < 0) break;
            if (br == F_GALLO) nR++; else nG++;
        }
    }
}

static int corralOnlyAt(f32 x, f32 z);
static int corralAt(f32 x, f32 z);
static int clampInCorral(int p, f32 *x, f32 *z, f32 r);

static void updateItems(void)
{
    int i;
    static signed char prevCorral[MAX_ITEMS];    /* corral donde estaba cada objeto al empezar el cuadro */
    static u8 wasFrozen[MAX_ITEMS];              /* v59: congelado al empezar el cuadro */

    for (i = 0; i < MAX_ITEMS; i++) {
        prevCorral[i] = (signed char)((items[i].active && !items[i].sucked) ? corralAt(items[i].x, items[i].z) : -1);
        wasFrozen[i] = 0;
    }

    for (i = 0; i < MAX_ITEMS; i++) {
        Item *it = &items[i];
        if (!it->active) continue;

        if (it->ignoreVac > 0) it->ignoreVac--;
        wasFrozen[i] = (u8)isFrozen(it->x, it->z);
        if (wasFrozen[i]) continue;

        /* las gallinas dan saltitos por su cuenta */
        if (ITEM_IS_MEAT(it->kind) && !it->sucked && it->y == 0 && it->vy == 0 && it->vx == 0 && it->vz == 0) {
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
                    it->thrown = 0;
                }
            }
        }
    }

    collideItems();

    for (i = 0; i < MAX_ITEMS; i++) {
        Item *it = &items[i];
        if (!it->active) continue;
        if (wasFrozen[i]) continue;                    /* v59: igual que los slimes, se mira al empezar el cuadro */
        clampWorld(&it->x, &it->z);
        pushOutObstacles(&it->x, &it->z, ITEM_R, it->y, (ITEM_IS_MEAT(it->kind) && !it->thrown) ? OB_WALKER : 0);
        /* igual que con los slimes: la barrera del corral deja entrar lo disparado, pero nada sale
         * (salvo por encima de una barrera baja, o en la mochila) */
        if (!it->sucked && prevCorral[i] >= 0 && it->y < barrierTop(prevCorral[i]) &&
            corralAt(it->x, it->z) != prevCorral[i]) {
            int hit = clampInCorral(prevCorral[i], &it->x, &it->z, ITEM_R);
            if (hit & 1) it->vx = -it->vx / 2;             /* rebota contra la barrera */
            if (hit & 2) it->vz = -it->vz / 2;
        }
        if (IS_PLORT(it->kind)) {                     /* v86: ya no gira solo: da maromas en el aire y se queda acostado */
            if (it->y > 0 || it->vy != 0 || it->sucked) it->spin = (it->spin + 700) & 0x7FFF;
            else {
                int t = it->spin & 0x7FFF, tg = t < 16384 ? 8192 : 24576;
                it->spin = (t + (tg - t) / 3) & 0x7FFF;
            }
        }
        else                    tryPlant(it);
    }
}

/* ------------------------------------------------------------------ */
/* Slimes                                                              */
/* ------------------------------------------------------------------ */

/* ---- v76: Slime de Agua: su casa es un estanque del rancho o una poza de La Playa ---- */
static const short aguaPool[2][2] = { { -112, 32 }, { -106, -80 } };   /* v78: ~10 tierra adentro (antes -122,46 y -119,-67) */
/* las pozas de agua dulce de la playa */
#define AGUA_PER_POOL 3
static int pondAt(f32 x, f32 z)                    /* estanque con (x, z) dentro del agua, o -1 */
{
    int i;
    for (i = 0; i < NUM_PLOTS; i++) {
        if (plotType[i] != PLOT_POND || PLOT_LOCKED(i)) continue;
        if (abs(x - I2F(plotCX[i])) < I2F(POND_IN) && abs(z - I2F(plotCZ[i])) < I2F(POND_IN)) return i;
    }
    return -1;
}
static int aguaWet(const Slime *s) { return !s->sucked && (waterAt(s->x, s->z) == W_FRESH || pondAt(s->x, s->z) >= 0); }
/* Hacia donde queda su casa: 1 si esta lejos de ella (y deja el vector en dx, dz) */
static int aguaHome(const Slime *s, f32 *dx, f32 *dz)
{
    int i;
    f32 bd = AGUA_HOME_R, bx = 0, bz = 0, r = 0;
    for (i = 0; i < NUM_PLOTS + 2; i++) {
        f32 x, z, d;
        if (i < NUM_PLOTS) {
            if (plotType[i] != PLOT_POND || PLOT_LOCKED(i)) continue;
            x = I2F(plotCX[i]) - s->x;  z = I2F(plotCZ[i]) - s->z;
        } else {
            x = I2F(aguaPool[i - NUM_PLOTS][0]) - s->x;  z = I2F(aguaPool[i - NUM_PLOTS][1]) - s->z;
        }
        if (abs(x) >= bd || abs(z) >= bd) continue;
        d = sqrtf32(mulf32(x, x) + mulf32(z, z));
        if (d < bd) { bd = d;  bx = x;  bz = z;  r = (i < NUM_PLOTS) ? I2F(POND_IN) - floattof32(1.5) : I2F(4); }
    }
    if (r == 0 || bd <= r) return 0;
    *dx = bx;  *dz = bz;
    return 1;
}
/* Los silvestres: hasta 3 en cada poza, cuando andas cerca (pero no encima) */
static void spawnAgua(void)
{
    int p, i, n;
    for (p = 0; p < 2; p++) {
        f32 cx = I2F(aguaPool[p][0]), cz = I2F(aguaPool[p][1]), dx = cx - gpx, dz = cz - gpz;
        if (abs(dx) > I2F(38) || abs(dz) > I2F(38)) continue;
        if (abs(dx) < I2F(12) && abs(dz) < I2F(12)) continue;
        for (n = 0, i = 0; i < MAX_SLIMES; i++)
            if (slimes[i].active && slimes[i].type == T_AGUA && abs(slimes[i].x - cx) < I2F(12) && abs(slimes[i].z - cz) < I2F(12)) n++;
        if (n >= AGUA_PER_POOL) continue;
        for (i = 0; i < MAX_SLIMES; i++) if (!slimes[i].active) break;
        if (i >= MAX_SLIMES) return;
        {
            int a = rand() & 0x7FFF;
            f32 r = I2F(1) + (rand() % 3) * 4096;
            initSlime(&slimes[i], T_AGUA, cx + mulf32(sinLerp(a), r), cz + mulf32(cosLerp(a), r));
        }
        return;
    }
}

static void initSlime(Slime *s, int type, f32 x, f32 z)
{
    if (s >= slimes && s < slimes + MAX_SLIMES) {          /* v61: lo de la cara empieza de cero */
        int k_ = (int)(s - slimes);
        scaredT[k_] = landT[k_] = wasAir[k_] = plortPop[k_] = lookOn[k_] = 0;
    }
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
    s->hunger = (type == T_AGUA) ? 0 : HUNGER_START;
    s->bumped = 0;
    s->fade = 0;
}

/* Gallinas y gallos silvestres: viven en Cantera Anil */
static void spawnWildHen(void)
{
    int tries, i, n = 0;

    for (i = 0; i < MAX_ITEMS; i++)
        if (items[i].active && ITEM_IS_MEAT(items[i].kind) && !inRanchM(items[i].x, items[i].z, 0)) n++;
    if (n >= MAX_HENS) return;

    for (tries = 0; tries < 8; tries++) {
        int a = rand() & 0x7FFF;
        int dist = 18 + rand() % 14;
        f32 x = gpx + mulf32(sinLerp(a), I2F(dist));
        f32 z = gpz + mulf32(cosLerp(a), I2F(dist));
        f32 g;
        int zn;

        if (x > I2F(140) || x < -I2F(140) || z > I2F(140) || z < -I2F(140)) continue;
        if (inRanchM(x, z, 10)) continue;
        if (mountDist(F2I(x), F2I(z)) > 0 || caveArea(x, z)) continue;
        zn = zoneAt(F2I(x), F2I(z));
        if (zn != Z_QUARRY) continue;
        g = terrainY(x, z);
        if (g > I2F(3)) continue;
        if (abs(terrainY(x + I2F(2), z) - g) > floattof32(0.5)) continue;
        if (abs(terrainY(x, z + I2F(2)) - g) > floattof32(0.5)) continue;
        spawnItem(ITEM_FOOD0 + ((rand() % 3) == 0 ? F_GALLO : F_GALLINA), x, 0, z, 0, 0, 0);   /* 1 gallo por cada 2 gallinas */
        return;
    }
}

/* Slimes que ocupan lugar del rancho (el largo pegado a la boquilla tambien cuenta) */
static int countRanch(void)
{
    int i, n = 0;
    for (i = 0; i < MAX_SLIMES; i++)
        if (slimes[i].active && (i == heldLargo || inRanchM(slimes[i].x, slimes[i].z, 0))) n++;
    return n;
}

/* Si ya no quedan lugares, se va el slime de afuera mas lejano (nunca uno del rancho) */
static int freeWildSlot(void)
{
    int i, best = -1;
    f32 bd = -1;
    for (i = 0; i < MAX_SLIMES; i++) {
        const Slime *s = &slimes[i];
        f32 dx, dz, d;
        if (!s->active) return i;
        if (s->sucked || i == heldLargo || inRanchM(s->x, s->z, 0)) continue;
        dx = (s->x - gpx) >> 6;  dz = (s->z - gpz) >> 6;
        d = dx * dx + dz * dz;
        if (d > bd) { bd = d; best = i; }
    }
    if (best >= 0) slimes[best].active = 0;
    return best;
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
static const int zoneSlime[6][2] = { {0, 0}, {0, 0}, {2, 4}, {1, 3}, {5, 5}, {0, 1} };   /* v54: Playa: Fresa y Arandano (v76: el de Agua sale aparte, en las pozas) */   /* Reef: Fresa, Moss: Ambar+Limon, Quarry: Arandano+Lava, Ruinas: Antiguo */

static void spawnWild(void)
{
    int tries, i;

    if (countWild() >= MAX_WILD) return;
    if (inRanchM(gpx, gpz, 0)) return;                    /* v60: en el rancho (o La Canada) no salen silvestres: el lugar es para los tuyos */

    for (i = 0; i < MAX_SLIMES; i++) {
        if (slimes[i].active) continue;

        for (tries = 0; tries < 8; tries++) {
            int a = rand() & 0x7FFF;
            int dist = 22 + rand() % 12;
            f32 x = gpx + mulf32(sinLerp(a), I2F(dist));
            f32 z = gpz + mulf32(cosLerp(a), I2F(dist));
            f32 g;

            if (x > I2F(140) || x < -I2F(140) || z > I2F(140) || z < -I2F(140)) continue;
            if (inRanchM(x, z, 10)) continue;                /* ni dentro ni junto a los muros del rancho */
            if (caveArea(x, z)) continue;                    /* v57: ni en la cueva */
            if (mountDist(F2I(x) - 2, F2I(z) - 2) > 0 || mountDist(F2I(x) + 2, F2I(z) + 2) > 0 ||
                mountDist(F2I(x) - 2, F2I(z) + 2) > 0 || mountDist(F2I(x) + 2, F2I(z) - 2) > 0) continue;
            g = terrainY(x, z);
            if (g > I2F(3) || g < WATER_Y + floattof32(0.2)) continue;   /* v54: ni en el agua */
            if (abs(terrainY(x + I2F(2), z) - g) > floattof32(0.5)) continue;
            if (abs(terrainY(x, z + I2F(2)) - g) > floattof32(0.5)) continue;

            {
                int zn = zoneAt(F2I(x), F2I(z));
                int ty = zoneSlime[zn][rand() % 2];
                if (skyT <= 8 && rand() % 3 == 0) ty = T_HADA;      /* de noche salen las Hadas */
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
        else if (s->y <= 0 && waterAt(s->x, s->z) == W_SEA && terrainY(s->x, s->z) < WATER_Y - floattof32(0.5)) s->active = 0;   /* v54: se hundio en el mar */
    }
    for (i = 0; i < MAX_ITEMS; i++) {
        Item *it = &items[i];
        f32 dx, dz;
        if (!it->active || it->sucked || inRanchM(it->x, it->z, 0)) continue;
        dx = it->x - gpx;  dz = it->z - gpz;
        if (mulf32(dx, dx) + mulf32(dz, dz) > I2F(DESPAWN_R * DESPAWN_R)) it->active = 0;
        else if (it->y <= 0 && waterAt(it->x, it->z) == W_SEA && terrainY(it->x, it->z) < WATER_Y - floattof32(0.5)) it->active = 0;
    }
}

static int dietAllowsPure(int t, int food)
{
    return slimeCat[t] == -1 || (slimeCat[t] >= 0 && slimeCat[t] == foodCat[food]);   /* v76: -2 (Agua) no come */
}

/* Un slime PURO se come el plort de otro tipo (y se vuelve largo).
 * v57: un largo se come un plort que no es de los suyos... y se vuelve Slime amalgama. */
static int canEatPlort(int slimeType, int plortType)
{
    if (IS_AMAL(slimeType)) return 0;
    if (slimeType == T_AGUA || plortType == T_AGUA) return 0;   /* v76: el Agua ni come plorts ni hace largos */
    if (IS_LARGO(slimeType)) return !hasPart(slimeType, plortType);
    return plortType != slimeType;
}

/* Un largo come lo que come cualquiera de sus dos partes */
static int dietAllows(int slimeType, int food)
{
    if (IS_AMAL(slimeType)) return 0;                    /* el amalgama solo come slimes */
    return dietAllowsPure(partA(slimeType), food) || dietAllowsPure(partB(slimeType), food);
}

/*
 * Busca la comida mas cercana que este slime come, dentro de SEEK_R.
 * Solo si tiene hambre suficiente. Deja en (*dx, *dz) el vector hacia la comida.
 */
static int findFood(const Slime *s, f32 *dx, f32 *dz)
{
    int j, found = 0;
    f32 best = mulf32(SEEK_R, SEEK_R);
    if (!IS_AMAL(s->type) && hasPart(s->type, 1)) best = mulf32(SEEK_R * 8 / 5, SEEK_R * 8 / 5);   /* v64: el Arandano huele la comida de mas lejos (y se la gana a los demas) */

    int hungry = s->hunger >= HUNGER_EAT;              /* v70: los plorts se los comen aunque esten llenos */

    for (j = 0; j < MAX_ITEMS; j++) {
        const Item *it = &items[j];
        f32 ex, ez, d2;
        if (!it->active || it->sucked) continue;
        if (IS_PLORT(it->kind)) { if (!canEatPlort(s->type, it->kind - ITEM_PLORT0)) continue; }
        else if (!hungry || !IS_FOOD(it->kind) || !dietAllows(s->type, it->kind - ITEM_FOOD0)) continue;
        ex = it->x - s->x;
        ez = it->z - s->z;
        d2 = mulf32(ex, ex) + mulf32(ez, ez);
        if (d2 < best) { best = d2; *dx = ex; *dz = ez; found = 1; }
    }
    return found;
}

/* v64: el Antiguo duerme a media tarde (de 10:00 a 17:00) si no tiene mucha hambre */
static int antiguoNap(const Slime *s)
{
    int m = clockMinutes();
    return !IS_AMAL(s->type) && hasPart(s->type, 5) && m >= 10 * 60 && m < 17 * 60 && s->hunger < HUNGER_AGIT;
}
static int slimeAsleep(const Slime *s)
{
    f32 fx, fz;
    if (!antiguoNap(s)) return 0;
    return !amalFlee(s, &fx, &fz) && !findFood(s, &fx, &fz);   /* el susto o la comida lo despiertan */
}

/* v68: la comida silvestre se cae o brota sola: la fruta cae del arbusto y la verdura sale de la tierra.
 * Un slime silvestre con hambre junto a una planta de lo que come la sacude (o la escarba);
 * y cada 12-22 s algo cae solo cerca de ti. Asi los slimes de afuera comen, sueltan plorts
 * y, si otro se come ese plort, se forman largos solos. Sin pasarse: 6 comidas sueltas como mucho. */
#define NAT_FOOD_MAX  6
#define NAT_DROP_T    720
static int natDropT = NAT_DROP_T, natDrops = 0;
static int natDrop(Plant *p)
{
    f32 vx = ((rand() % 9) - 4) * floattof32(0.012), vz = ((rand() % 9) - 4) * floattof32(0.012);
    if (!p->active || p->plot >= 0 || p->stage != 2) return 0;
    if (FOOD_IS_FRUIT(p->food)) {
        if (p->count <= 0) return 0;
        int ang = rand() & 0x7FFF;                         /* v70: cae a un lado del arbusto (no debajo, donde no la alcanzan) */
        f32 sx = sinLerp(ang), cz = cosLerp(ang);
        f32 rr = (p->plot == PLANT_TREE) ? floattof32(1.5) : floattof32(0.9), fy = (p->plot == PLANT_TREE) ? floattof32(2.2) : floattof32(0.8);   /* v75: del arbol cae de la copa */
        if (!spawnItem(ITEM_FOOD0 + p->food, p->x + mulf32(sx, rr), fy, p->z + mulf32(cz, rr),
                       mulf32(sx, floattof32(0.03)), 0, mulf32(cz, floattof32(0.03)))) return 0;
        if (p->count == FRUIT_MAX(p)) p->timer = BERRY_REGROW;
        p->count--;
    } else {
        if (!spawnItem(ITEM_FOOD0 + p->food, p->x, floattof32(0.3), p->z, vx, floattof32(0.12), vz)) return 0;
        p->stage = 0;
        p->timer = WILD_REGROW;
    }
    natDrops++;
    return 1;
}
static void updateNatural(void)
{
    int i, j, loose = 0, used = 0, shake = (tick % 30) == 0, timed = (--natDropT <= 0);
    if (!shake && !timed) return;
    if (timed) natDropT = NAT_DROP_T + rand() % 600;
    for (i = 0; i < MAX_ITEMS; i++) {
        const Item *it = &items[i];
        if (!it->active) continue;
        used++;
        if (IS_FOOD(it->kind) && !ITEM_IS_MEAT(it->kind) && !inRanchM(it->x, it->z, 0)) loose++;
    }
    if (loose >= NAT_FOOD_MAX || used > MAX_ITEMS - 16) return;
    if (shake) {
        for (i = 0; i < MAX_SLIMES; i++) {
            const Slime *s = &slimes[i];
            f32 fx, fz;
            if (!s->active || s->sucked || s->y > 0 || IS_AMAL(s->type) || s->hunger < HUNGER_EAT) continue;
            if (inRanchM(s->x, s->z, 0) || isFrozen(s->x, s->z) || findFood(s, &fx, &fz)) continue;
            for (j = FIRST_WILD; j < MAX_PLANTS; j++) {
                Plant *p = &plants[j];
                if (!p->active || p->stage != 2 || !dietAllows(s->type, p->food)) continue;
                if (abs(p->x - s->x) > floattof32(3.5) || abs(p->z - s->z) > floattof32(3.5)) continue;
                if (natDrop(p)) return;
            }
        }
    }
    if (timed) {
        int n = MAX_PLANTS - FIRST_WILD, st = rand() % n;
        for (i = 0; i < n; i++) {
            Plant *p = &plants[FIRST_WILD + (st + i) % n];
            if (!p->active || abs(p->x - gpx) > I2F(28) || abs(p->z - gpz) > I2F(28)) continue;
            if (natDrop(p)) return;
        }
    }
}

/* Los slimes que se tocan se separan; si uno viene volando, empuja al otro */
/* v84: choque entre dos slimes (antes dentro del doble ciclo) */
static void collidePair(Slime *a, Slime *b)
{
    f32 dx, dz, dy, d2, d, nx, nz, half, minD;
    minD = slimeRad(a->type) + slimeRad(b->type);      /* los largos ocupan mas lugar */

    dy = a->y - b->y;
    if (dy < 0) dy = -dy;
    if (dy > ((IS_LARGO(a->type) || IS_LARGO(b->type)) ? LARGO_H : SLIME_H)) return;

    dx = b->x - a->x;
    dz = b->z - a->z;
    d2 = mulf32(dx, dx) + mulf32(dz, dz);
    if (d2 >= mulf32(minD, minD)) return;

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

/* v84: los slimes ordenados por x (casi no cambia de un cuadro a otro: el orden se guarda) y solo se
 * comparan los que estan a menos de 2 en x. Antes eran todos contra todos (92 x 91 / 2 = 4186 parejas). */
static u8 colOrd[MAX_SLIMES];
static int colOrdInit = 0;
static void collideSlimes(void)
{
    int i, j, n = 0;
    static f32 key[MAX_SLIMES];
    static u8 fro[MAX_SLIMES];
    if (!colOrdInit) { for (i = 0; i < MAX_SLIMES; i++) colOrd[i] = (u8)i;  colOrdInit = 1; }
    for (i = 0; i < MAX_SLIMES; i++) {
        Slime *s = &slimes[colOrd[i]];
        key[i] = (s->active && !s->sucked) ? s->x : 0x7FFFFFFF;
    }
    for (i = 1; i < MAX_SLIMES; i++) {                 /* ordenar por insercion (casi ordenado: rapido) */
        f32 k = key[i];  u8 v = colOrd[i];
        for (j = i - 1; j >= 0 && key[j] > k; j--) { key[j + 1] = key[j];  colOrd[j + 1] = colOrd[j]; }
        key[j + 1] = k;  colOrd[j + 1] = v;
    }
    while (n < MAX_SLIMES && key[n] != 0x7FFFFFFF) n++;
    for (i = 0; i < n; i++) fro[i] = (u8)isFrozen(slimes[colOrd[i]].x, slimes[colOrd[i]].z);
    for (i = 0; i < n - 1; i++) {
        Slime *a = &slimes[colOrd[i]];
        for (j = i + 1; j < n; j++) {
            Slime *b = &slimes[colOrd[j]];
            if (b->x - a->x > I2F(2)) break;           /* los demas estan mas lejos en x */
            if (fro[i] && fro[j]) continue;
            if (b->z - a->z > I2F(2) || a->z - b->z > I2F(2)) continue;
            collidePair(a, b);
        }
    }
}

/* Corral (solo corrales) en el que esta el punto, o -1 */
static int corralOnlyAt(f32 x, f32 z)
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

/* Mete (x, z) dentro del corral p, a "r" de la barrera. Devuelve 1 en x, 2 en z si choco. */
static int clampInCorral(int p, f32 *x, f32 *z, f32 r)
{
    f32 lim = I2F(PAD_HALF) - FENCE_T - r;
    f32 cx = I2F(plotCX[p]), cz = I2F(plotCZ[p]);
    int hit = 0;
    if (*x < cx - lim) { *x = cx - lim; hit |= 1; }
    if (*x > cx + lim) { *x = cx + lim; hit |= 1; }
    if (*z < cz - lim) { *z = cz - lim; hit |= 2; }
    if (*z > cz + lim) { *z = cz + lim; hit |= 2; }
    return hit;
}

/* v57: a quien persigue un amalgama: el slime mas cercano (no amalgama), o tu si estas cerca */
static int amalTarget(const Slime *s, f32 *dx, f32 *dz)
{
    int j, found = 0;
    f32 best = mulf32(AMAL_SEEK, AMAL_SEEK), ex, ez, d2;
    for (j = 0; j < MAX_SLIMES; j++) {
        const Slime *o = &slimes[j];
        if (!o->active || IS_AMAL(o->type) || o->sucked || j == heldLargo) continue;
        ex = o->x - s->x;  ez = o->z - s->z;
        d2 = mulf32(ex, ex) + mulf32(ez, ez);
        if (d2 < best) { best = d2;  *dx = ex;  *dz = ez;  found = 1; }
    }
    ex = gpx - s->x;  ez = gpz - s->z;
    d2 = mulf32(ex, ex) + mulf32(ez, ez);
    if (d2 < mulf32(AMAL_HUNT, AMAL_HUNT) && (!found || d2 < best)) { *dx = ex;  *dz = ez;  found = 1; }
    return found;
}

/* v58: los slimes le tienen miedo al amalgama: (dx, dz) apunta LEJOS del mas cercano */
static int amalAlive = 0;
static int amalFlee(const Slime *s, f32 *dx, f32 *dz)
{
    int j, found = 0;
    f32 best = mulf32(AMAL_FLEE, AMAL_FLEE), ex, ez, d2;
    if (!amalAlive || IS_AMAL(s->type)) return 0;
    for (j = 0; j < MAX_SLIMES; j++) {
        const Slime *o = &slimes[j];
        if (!o->active || !IS_AMAL(o->type) || o->sucked || j == heldLargo) continue;
        ex = s->x - o->x;  ez = s->z - o->z;
        d2 = mulf32(ex, ex) + mulf32(ez, ez);
        if (d2 < best) { best = d2;  *dx = ex;  *dz = ez;  found = 1; }
    }
    if (found && *dx == 0 && *dz == 0) *dx = I2F(1);
    return found;
}

static u8 liveItems[MAX_ITEMS];             /* v80: lista de los objetos sueltos (para no revisar los 64 por slime) */
static int nLiveItems = 0;
static void fxBurst(f32 x, f32 y, f32 z, int n, int r, int g, int b, int big, f32 spd);   /* v82 */
static int fxFree(void);
enum { FXK_SPARK, FXK_DUST, FXK_HEART, FXK_DROP, FXK_FLY, FXK_LEAF, FXK_SPLASH, FXK_CONFETTI, FXK_TRAIL, FXK_GLINT };
static struct Fx_ *fxOne(int kind, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, int life, int r, int g, int b, int big);
static void updateSlimes(void)
{
    int i;
    static signed char prevCorral[MAX_SLIMES];   /* corral donde estaba cada slime al empezar el cuadro */
    static f32 prevX[MAX_SLIMES], prevZ[MAX_SLIMES];   /* y su posicion (para rebotar en las montanas) */

    amalAlive = 0;
    nLiveItems = 0;                                     /* v80: los objetos sueltos, una sola vez por cuadro */
    for (i = 0; i < MAX_ITEMS; i++) if (items[i].active && !items[i].sucked) liveItems[nLiveItems++] = (u8)i;
    for (i = 0; i < MAX_SLIMES; i++) if (slimes[i].active && IS_AMAL(slimes[i].type) && i != heldLargo) amalAlive++;
    for (i = 0; i < MAX_SLIMES; i++) {
        prevCorral[i] = (signed char)(slimes[i].active ? corralOnlyAt(slimes[i].x, slimes[i].z) : -1);
        prevX[i] = slimes[i].x;
        prevZ[i] = slimes[i].z;
    }

    for (i = 0; i < MAX_SLIMES; i++) {
        Slime *s = &slimes[i];
        if (!s->active) continue;

        if (s->ignoreVac > 0) s->ignoreVac--;
        if (isFrozen(s->x, s->z)) continue;

        if (s->type != T_AGUA && s->hunger < HUNGER_MAX && (int)((tick + i) % HUNGER_TICK) == 0) s->hunger++;   /* v60: mas lento (v76: el Agua no tiene hambre) */

        if (s->sucked) {
            /* en la succion: la aspiradora lo mueve, sin gravedad */
        } else if (s->y > 0 || s->vy != 0) {
            /* en el aire */
            f32 ox = s->x, oz = s->z;
            s->vy += hasPart(s->type, T_HADA) ? GRAVITY / 3 : GRAVITY;      /* la Hada (y sus largos) planea */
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
                if (s->vy < -floattof32(0.1) && abs(s->x - gpx) < I2F(11) && abs(s->z - gpz) < I2F(11) &&
                    terrainY(s->x, s->z) >= WATER_Y && fxFree() > 14)                     /* v86: polvito al caer */
                    fxDust(s->x, terrainY(s->x, s->z), s->z, s->thrown ? 4 : 2, s->thrown);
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
                    s->timer = (s->hunger >= HUNGER_AGIT) ? 12 + rand() % 45 : 40 + rand() % 120;   /* con mucha hambre se agitan */
                    if (IS_AMAL(s->type)) s->timer = 18 + rand() % 30;              /* v57: el amalgama no descansa */
                    /* con comida cerca y hambre, salta pronto hacia ella */
                    if (s->digest == 0 && findFood(s, &fx, &fz)) s->timer = 14;
                    if (amalFlee(s, &fx, &fz)) { s->timer = 4 + rand() % 6;  scaredT[i] = 90; }   /* v58: un amalgama cerca: sigue huyendo */
                }
            }
        } else {
            /* en el suelo: esperar y saltar */
            if (--s->timer <= 0 && slimeAsleep(s)) s->timer = 40;   /* v64: dormido no salta */
            else if (s->timer <= 0) {
                f32 fx, fz, d;
                f32 hs = (s->hunger >= HUNGER_AGIT) ? HOP_SPEED * 13 / 10 : HOP_SPEED;     /* y se mueve mas */
                if (amalFlee(s, &fx, &fz) && (d = sqrtf32(mulf32(fx, fx) + mulf32(fz, fz))) > 0) {
                    if (!scaredT[i] && voiceCool == 0 && sndData[SN_SUSTO]) { sndAt(SN_SUSTO, s->x, s->z, 90, 14);  voiceCool = 30; }   /* v61: "iiih!" */
                    scaredT[i] = 90;
                    /* v58: huye del amalgama (un poco chueco, para que no sea en linea recta) */
                    int a = (angleFromDir(divf32(fx, d), divf32(fz, d)) + (rand() % 4096) - 2048) & 0x7FFF;
                    s->heading = a;
                    s->vx = mulf32(sinLerp(a), HOP_SPEED * 14 / 10);
                    s->vz = mulf32(cosLerp(a), HOP_SPEED * 14 / 10);
                } else if (((IS_AMAL(s->type) && amalTarget(s, &fx, &fz)) || (s->digest == 0 && findFood(s, &fx, &fz))) &&
                    (d = sqrtf32(mulf32(fx, fx) + mulf32(fz, fz))) > 0) {
                    /* salta hacia la comida */
                    f32 nx = divf32(fx, d);
                    f32 nz = divf32(fz, d);
                    if (!IS_AMAL(s->type) && hasPart(s->type, 1)) hs = hs * 5 / 4;   /* v64: el Arandano corre por ella */
                    s->heading = angleFromDir(nx, nz);
                    s->vx = mulf32(nx, hs);
                    s->vz = mulf32(nz, hs);
                } else if (s->type == T_AGUA && aguaHome(s, &fx, &fz) && (d = sqrtf32(mulf32(fx, fx) + mulf32(fz, fz))) > 0) {
                    /* v76: el Agua vuelve a su estanque (o a su poza) */
                    f32 nx = divf32(fx, d), nz = divf32(fz, d);
                    s->heading = angleFromDir(nx, nz);
                    s->vx = mulf32(nx, hs * 3 / 2);
                    s->vz = mulf32(nz, hs * 3 / 2);
                } else {
                    /* salto al azar */
                    s->heading = (s->heading + (rand() % 16384) - 8192) & 0x7FFF;
                    if (s->type == T_AGUA) hs = hs * 2 / 5;                /* v76: en casa se mueve poquito */
                    s->vx = mulf32(sinLerp(s->heading), hs);
                    s->vz = mulf32(cosLerp(s->heading), hs);
                }
                s->vy = mulf32(HOP_VY, slimeJumpOf(s->type));
                if (s->hunger >= HUNGER_AGIT) s->vy = s->vy * 11 / 10;         /* agitado: salta un poco mas (sin pasar la cerca) */
                sndHop(s, i);
            }
        }
    }

    collideSlimes();

    for (i = 0; i < MAX_SLIMES; i++) {
        Slime *s = &slimes[i];
        /* v59: se mira donde estaba AL EMPEZAR el cuadro: si salto justo en el borde de la zona activa
         * (a 64 del jugador) y cayo afuera, igual tiene que chocar con la cerca (antes se escapaban) */
        if (!s->active || isFrozen(prevX[i], prevZ[i])) continue;

        /* limites y obstaculos */
        if (s->x >  I2F(LIMIT) || s->x < -I2F(LIMIT) ||
            s->z >  I2F(LIMIT) || s->z < -I2F(LIMIT)) {
            clampWorld(&s->x, &s->z);
            s->heading = (s->heading + ANG(180)) & 0x7FFF;
        }
        pushOutObstacles(&s->x, &s->z, slimeRad(s->type), s->y, (s->thrown && !s->bumped) ? 0 : OB_WALKER);
        /* la barrera del corral es de un solo sentido: lo disparado entra, pero no sale
         * (solo sale por encima si la barrera es baja: muros altos y techo lo evitan) */
        if (!s->sucked && s->thrown && prevCorral[i] >= 0 && s->y < barrierTop(prevCorral[i]) &&
            corralOnlyAt(s->x, s->z) != prevCorral[i]) {
            int hit = clampInCorral(prevCorral[i], &s->x, &s->z, slimeRad(s->type));
            if (hit & 1) s->vx = -s->vx / 2;               /* rebota contra la barrera */
            if (hit & 2) s->vz = -s->vz / 2;
        }
        /* v50: con techo nadie sale por arriba (las Hadas lo atravesaban) */
        if (!s->sucked && prevCorral[i] >= 0 && (plotUp[prevCorral[i]] & UP_ROOF) &&
            corralOnlyAt(s->x, s->z) == prevCorral[i]) {
            f32 cap = roofTop(prevCorral[i]) - slimeHgt(s->type);
            if (s->y > cap) { s->y = cap;  if (s->vy > 0) s->vy = 0; }
        }
        /* las montanas de los limites: el slime rebota (antes desaparecia) */
        if (!s->sucked && !inRanchM(s->x, s->z, 0) && mountDist(F2I(s->x), F2I(s->z)) > 0) {
            if (inRanchM(prevX[i], prevZ[i], 0) || mountDist(F2I(prevX[i]), F2I(prevZ[i])) == 0) {
                s->x = prevX[i];  s->z = prevZ[i];           /* vuelve a donde estaba y sale rebotado */
                s->vx = -s->vx / 2;
                s->vz = -s->vz / 2;
                s->heading = (s->heading + ANG(180)) & 0x7FFF;
            } else {
                /* ya estaba metido (raro): se acerca a ti, que siempre estas en terreno libre */
                f32 dx = gpx - s->x, dz = gpz - s->z;
                f32 d = sqrtf32(mulf32(dx, dx) + mulf32(dz, dz));
                if (d > floattof32(0.2)) {
                    s->x += mulf32(divf32(dx, d), floattof32(0.2));
                    s->z += mulf32(divf32(dz, d), floattof32(0.2));
                }
                s->vx = s->vz = 0;
            }
        }
    }
}

/* Comer y soltar plorts */
static void updateEating(void)
{
    int i, j, hungry;
    f32 eatR;

    for (i = 0; i < MAX_SLIMES; i++) {
        Slime *s = &slimes[i];
        if (!s->active || s->sucked || IS_AMAL(s->type)) continue;   /* v57: el amalgama va aparte */
        if (isFrozen(s->x, s->z)) continue;

        /* digiriendo: cuando termina, suelta un plort */
        if (s->digest > 0) {
            if (--s->digest == 0 && s->owed > 0) {
                f32 vx = ((rand() % 9) - 4) * floattof32(0.01);
                f32 vz = ((rand() % 9) - 4) * floattof32(0.01);
                int pt = (s->owed & 1) ? partA(s->type) : partB(s->type);   /* un largo alterna sus dos plorts */
                f32 ox = s->x, oz = s->z;
                int cp = corralOnlyAt(ox, oz);
                if (cp >= 0) {                                   /* en un corral: el plort nace dentro, lejos de la barrera */
                    clampInCorral(cp, &ox, &oz, ITEM_R + floattof32(0.3));
                    if (ox != s->x) vx = 0;
                    if (oz != s->z) vz = 0;
                }
                if (spawnItem(ITEM_PLORT0 + pt, ox, s->y + floattof32(0.4), oz,
                              vx, floattof32(0.14), vz)) {
                    if (!sndAt(SN_PLORT, s->x, s->z, 95, 14))
                        sfxAt(s->x, s->z, DutyCycle_25, 700, 1100, 5, 60);        /* pop del plort */
                    plortPop[i] = 12;                                             /* v61: se encoge al soltarlo */
                    fxBurst(ox, terrainY(ox, oz) + s->y + floattof32(0.5), oz, 5,      /* v82: chispitas del color del plort */
                            slimeCol[pt][0], slimeCol[pt][1], slimeCol[pt][2], 0, floattof32(0.045));
                    s->owed--;
                    if (s->owed > 0) s->digest = PLORT_GAP;
                } else {
                    s->digest = 30;          /* no hay lugar: reintentar luego */
                }
            }
            continue;
        }
        if (s->owed > 0) continue;
        if (s->type == T_AGUA) {                          /* v76: filtra el agua y suelta su plort solo (mojado) */
            if (aguaWet(s) && ++s->fade >= AGUA_PLORT_T) { s->fade = 0;  s->owed = 1;  s->digest = 40; }
            continue;
        }

        /* sin hambre suficiente no come comida, aunque la tenga enfrente (v70: los plorts si) */
        hungry = s->hunger >= HUNGER_EAT;
        eatR = IS_LARGO(s->type) ? EAT_R + floattof32(0.35) : EAT_R;   /* el largo es mas ancho */

        for (j = 0; j < nLiveItems; j++) {
            Item *it = &items[liveItems[j]];
            f32 dx, dz, dy, d2;
            int food;

            if (!it->active || it->sucked) continue;
            if (IS_PLORT(it->kind)) {                            /* plort de otro tipo: se vuelve largo */
                if (!canEatPlort(s->type, it->kind - ITEM_PLORT0)) continue;
                food = -1;
            } else {
                if (!hungry || !IS_FOOD(it->kind)) continue;
                food = it->kind - ITEM_FOOD0;
                if (!dietAllows(s->type, food)) continue;
            }

            dy = it->y - s->y;
            if (dy < 0) dy = -dy;
            if (dy > EAT_DY) continue;

            dx = it->x - s->x;
            dz = it->z - s->z;
            d2 = mulf32(dx, dx) + mulf32(dz, dz);
            if (d2 > mulf32(eatR, eatR)) continue;

            it->active = 0;                  /* se la comio */
            if (!sndAt(SN_COMER, s->x, s->z, 100, 16))
                sfxAt(s->x, s->z, SFX_NOISE, 2500, 800, 5, 70);                  /* nom */
            if (food >= 0) {                 /* v70: un plort no llena */
                s->hunger -= HUNGER_FOOD;
                if (s->hunger < 0) s->hunger = 0;
            }
            s->digest = DIGEST_FRAMES;
            if (food < 0 && IS_LARGO(s->type)) {
                /* v57: un largo con un tercer plort: se vuelve Slime amalgama */
                s->type = T_AMAL;
                s->owed = 0;  s->digest = 0;  s->fade = 0;  s->hunger = 0;
                if (s->y == 0 && s->vy == 0) s->vy = floattof32(0.26);
                noteText = "Un largo se volvio AMALGAMA!";
                noteTimer = 240;
                sfxAt(s->x, s->z, DutyCycle_50, 220, 90, 30, 110);             /* gruñido */
                sfxPlay(SFX_NOISE, 1200, 300, 24, 80, 4, 64);
            } else if (food < 0) {
                /* se comio un plort: se transforma en largo; no suelta plorts por esto */
                s->type = largoType(s->type, it->kind - ITEM_PLORT0);
                s->owed = 0;
                s->fade = 0;
                if (s->y == 0 && s->vy == 0) s->vy = floattof32(0.22);   /* saltito al crecer */
                noteText = "Nacio un slime largo!";
                if (!sndAtF(SN_LARGO, s->x, s->z, 120, 20, SND_RATE)) {           /* v71: campanitas que brillan (sfx_largo) */
                    sfxAt(s->x, s->z, DutyCycle_25, 523, 523, 6, 90);           /* sin el archivo: el arpegio de chip */
                    sfxPlay(DutyCycle_25, 659, 659, 6, 80, 6, 64);
                    sfxPlay(DutyCycle_25, 784, 1047, 12, 80, 12, 64);
                }
                noteTimer = 150;
            } else if (IS_LARGO(s->type)) {
                /* largo: 1 plort de cada parte; con la favorita de cualquiera, 2 de cada una */
                int fav = (slimeFav[partA(s->type)] == food || slimeFav[partB(s->type)] == food);
                s->owed = fav ? 4 : 2;
            } else {
                s->owed = (slimeFav[s->type] == food) ? 2 : 1;
            }
            if (food >= 0 && s->owed >= (IS_LARGO(s->type) ? 4 : 2)) {   /* v86: su favorita: corazones */
                int k;
                for (k = 0; k < 3; k++)
                    fxOne(FXK_HEART, s->x + (k - 1) * floattof32(0.35), terrainY(s->x, s->z) + s->y + floattof32(0.9) + k * floattof32(0.15), s->z,
                          0, floattof32(0.018), 0, 50 + k * 6, 31, 10 + k * 3, 18, 0);
            }
            hudDirty = 1;
            break;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Aspiradora y disparo                                                */
/* ------------------------------------------------------------------ */

/* v68: donde esta cada pieza de un huerto (y = altura sobre el suelo).
 * Verduras: 16 matas en 4 surcos por toda la parcela. Frutas: 16 frutas en la copa del arbol. */
static const signed char gFruitPos[GARDEN_SPOTS][3] = {        /* en decimas, en el tamano del arbol (antes de GTREE_SC) */
    {  13, 24,  6 }, {  13, 24, -6 }, { -13, 24,  6 }, { -13, 24, -6 },
    {   6, 24, 13 }, {  -6, 24, 13 }, {   6, 24, -13 }, {  -6, 24, -13 },
    {   7, 29,  0 }, {  -7, 29,  0 }, {   0, 29,  7 }, {   0, 29, -7 },
    {   8, 19,  3 }, {  -8, 19, -3 }, {   3, 19, -8 }, {  -3, 19,  8 },
};
static void gardenPiece(const Plant *p, int k, f32 *x, f32 *y, f32 *z)
{
    if (FOOD_IS_FRUIT(p->food)) {
        *x = p->x + mulf32(gFruitPos[k][0] * 410, GTREE_SC);
        *y = mulf32(gFruitPos[k][1] * 410, GTREE_SC);
        *z = p->z + mulf32(gFruitPos[k][2] * 410, GTREE_SC);
    } else {
        *x = p->x + I2F(-9 + 6 * (k & 3)) / 2 + ((k * 37) % 5 - 2) * floattof32(0.08);
        *y = 0;
        *z = p->z + I2F(-9 + 6 * (k >> 2)) / 2 + ((k * 53) % 5 - 2) * floattof32(0.08);
    }
}
#define GARDEN_HAS(p, k)  (!(((p)->timer >> (k)) & 1))
/* Cosecha la pieza mas cercana (al alcance y enfrente). 1 = salio algo */
static int gardenHarvest(Plant *p, f32 px, f32 pz, f32 fx, f32 fz)
{
    int k, best = -1, n, y2 = gardenYield(p->plot), ok = 0;
    f32 bd = mulf32(HARV_R, HARV_R), bx = 0, by = 0, bz = 0;
    for (k = 0; k < GARDEN_SPOTS; k++) {
        f32 x, y, z, dx, dz, d2, d;
        if (!GARDEN_HAS(p, k)) continue;
        gardenPiece(p, k, &x, &y, &z);
        dx = x - px;  dz = z - pz;
        d2 = mulf32(dx, dx) + mulf32(dz, dz);
        if (d2 >= bd || d2 <= 0) continue;
        d = sqrtf32(d2);
        if (mulf32(dx, fx) + mulf32(dz, fz) <= mulf32(d, VAC_CONE)) continue;
        bd = d2;  best = k;  bx = x;  by = y;  bz = z;
    }
    if (best < 0) return 0;
    for (n = 0; n < y2; n++) {                            /* con Tierra nutritiva salen 2 */
        f32 vx = ((rand() % 9) - 4) * floattof32(0.012), vz = ((rand() % 9) - 4) * floattof32(0.012);
        if (FOOD_IS_FRUIT(p->food)) { if (spawnItem(ITEM_FOOD0 + p->food, bx, by, bz, vx / 2, 0, vz / 2)) ok = 1; }
        else if (spawnItem(ITEM_FOOD0 + p->food, bx, floattof32(0.3), bz, vx, floattof32(0.12), vz)) ok = 1;   /* sale de la tierra */
    }
    if (ok) {
        p->timer |= 1 << best;
        p->count--;
        harvestCd = HARVEST_CD;
        hudDirty = 1;
    }
    return 1;
}

/* Cosecha: la succion arranca bayas de los arbustos y desentierra verduras */
static void harvest(f32 px, f32 pz, f32 fx, f32 fz)
{
    int i;

    if (harvestCd > 0) return;

    for (i = 0; i < NUM_PLOTS; i++) {                         /* v60: gallinas del nido del gallinero */
        f32 dx, dz, d2, d, ny;
        if (plotType[i] != PLOT_COOP || coopStock[i] <= 0) continue;
        dx = NEST_X(i) - px;  dz = NEST_Z(i) - pz;
        d2 = mulf32(dx, dx) + mulf32(dz, dz);
        if (d2 > mulf32(HARV_R, HARV_R) || d2 <= 0) continue;
        d = sqrtf32(d2);
        if (mulf32(dx, fx) + mulf32(dz, fz) <= mulf32(d, VAC_CONE)) continue;
        ny = terrainY(NEST_X(i), NEST_Z(i)) + floattof32(0.6);
        if (spawnItem(ITEM_FOOD0 + F_GALLINA, NEST_X(i), ny, NEST_Z(i), 0, 0, 0)) {
            coopStock[i]--;
            harvestCd = HARVEST_CD;
            hudDirty = 1;
        }
        return;
    }

    for (i = 0; i < MAX_PLANTS; i++) {
        Plant *p = &plants[i];
        f32 dx, dz, d2, d;

        if (!p->active || p->stage != 2) continue;
        if ((FOOD_IS_FRUIT(p->food) || p->plot >= 0) && p->count <= 0) continue;
        if (p->plot >= 0) {                                   /* v68: la pieza del huerto mas cercana que este enfrente */
            if (gardenHarvest(p, px, pz, fx, fz)) return;
            continue;
        }

        dx = p->x - px;
        dz = p->z - pz;
        d2 = mulf32(dx, dx) + mulf32(dz, dz);
        if (d2 > mulf32(HARV_R, HARV_R) || d2 <= 0) continue;
        d = sqrtf32(d2);
        if (mulf32(dx, fx) + mulf32(dz, fz) <= mulf32(d, VAC_CONE)) continue;

        if (FOOD_IS_FRUIT(p->food)) {
            f32 hx = p->x, hy = floattof32(1.1), hz = p->z;
            if (p->plot == PLANT_TREE) {                     /* v75: se desprende de la copa, del lado donde estas */
                hx -= mulf32(divf32(dx, d), floattof32(1.4));  hz -= mulf32(divf32(dz, d), floattof32(1.4));  hy = floattof32(2.2);
            }
            if (spawnItem(ITEM_FOOD0 + p->food, hx, hy, hz, 0, 0, 0)) {
                if (p->count == FRUIT_MAX(p)) p->timer = BERRY_REGROW;
                p->count--;
                harvestCd = HARVEST_CD;
            }
        } else {
            int n = (p->plot >= 0) ? 2 : 1, k, ok = 0;
            for (k = 0; k < n; k++) {
                f32 vx = ((rand() % 9) - 4) * floattof32(0.012);
                f32 vz = ((rand() % 9) - 4) * floattof32(0.012);
                if (spawnItem(ITEM_FOOD0 + p->food, p->x, floattof32(0.3), p->z, vx, floattof32(0.12), vz)) ok = 1;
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
        if (plotType[i] != PLOT_CORRAL && plotType[i] != PLOT_COOP) continue;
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
/* v57: aspirar agua: apuntando hacia abajo a un lago o rio (agua normal; el mar slime es muy denso) */
static int waterSuckT = 0, waterWarnCd = 0;
static void waterSuck(f32 px, f32 py, f32 pz, f32 fx, f32 fz, int pitch)
{
    int k, hit = 0;
    if (waterWarnCd > 0) waterWarnCd--;
    if (pitch < ANG(8)) { waterSuckT = 0; return; }       /* hay que mirar hacia abajo */
    for (k = 1; k <= 4 && !hit; k++) {
        f32 d = I2F(k), x = px + mulf32(fx, d), z = pz + mulf32(fz, d);
        f32 eyeY = py + EYE_H - mulf32(d, divf32(sinLerp(pitch), cosLerp(pitch)));   /* a que altura va la mirada ahi */
        if (waterAt(x, z) == W_FRESH && eyeY < WATER_Y + I2F(1)) hit = 1;
    }
    if (TERRACE_DECO && abs(px - WELL_X) < I2F(3) && abs(pz - WELL_Z) < I2F(3)) hit = 1;   /* v73: el pozo del rancho (v83: quitado) */
    if (!hit) { waterSuckT = 0; return; }
    if (upLevel[PU_TANK] == 0) {
        if (waterWarnCd == 0) { noteText = "Te falta el tanque de agua";  noteTimer = 120;  waterWarnCd = 200;  hudDirty = 1; }
        return;
    }
    if (++waterSuckT < 6) return;
    waterSuckT = 0;
    if (storeItem(ITEM_WATER)) nozAbsorb = ABSORB_FRAMES;
    else if (waterWarnCd == 0) { noteText = "El tanque esta lleno";  noteTimer = 90;  waterWarnCd = 200;  hudDirty = 1; }
}

/* v56: aspirar una veta: despues de VEIN_FRAMES sale un recurso volando hacia ti (y la aspiradora lo jala) */
static void veinMine(f32 px, f32 pz, f32 fx, f32 fz)
{
    int i, best = -1;
    f32 bd = mulf32(VEIN_RANGE, VEIN_RANGE);
    for (i = 0; i < numObjs; i++) {
        const Obj *o = &objs[i];
        f32 dx, dz, d2, d;
        if (o->kind != OBJ_VEIN || veinLeft(o) <= 0) continue;
        dx = o->x - px;  dz = o->z - pz;
        d2 = mulf32(dx, dx) + mulf32(dz, dz);
        if (d2 >= bd || d2 <= 0) continue;
        d = sqrtf32(d2);
        if (mulf32(dx, fx) + mulf32(dz, fz) <= mulf32(d, VAC_CONE)) continue;
        bd = d2;  best = i;
    }
    if (best != veinPullObj) { veinPullObj = best;  veinPull = 0; }
    if (best < 0 || ++veinPull < VEIN_FRAMES) return;
    veinPull = 0;
    {
        const Obj *o = &objs[best];
        f32 dx = px - o->x, dz = pz - o->z, d = sqrtf32(mulf32(dx, dx) + mulf32(dz, dz));
        f32 ux = d > 0 ? divf32(dx, d) : 0, uz = d > 0 ? divf32(dz, d) : 0;
        int idx = spawnItemIdx(ITEM_RES0 + VEIN_RES(o), o->x + mulf32(ux, floattof32(0.8)), floattof32(0.9),
                               o->z + mulf32(uz, floattof32(0.8)), mulf32(ux, floattof32(0.05)), floattof32(0.1), mulf32(uz, floattof32(0.05)));
        if (idx >= 0) {
            veinTake(o);
            sfxAt(o->x, o->z, DutyCycle_25, 600, 1400, 5, 60);   /* "pop" */
        }
    }
}

static void vacuum(f32 px, f32 py, f32 pz, int yaw, int pitch, int turn, int on)
{
    int i;
    f32 fx = -sinLerp(yaw);
    f32 fz = -cosLerp(yaw);
    f32 nx, ny, nz, gyN;

    nozzlePos(px, py, pz, yaw, pitch, &nx, &ny, &nz);
    gyN = terrainY(nx, nz);

    /* largo pegado a la boquilla: va contigo y tapa la aspiradora hasta que lo dispares */
    if (heldLargo >= 0) {
        Slime *h = &slimes[heldLargo];
        if (!h->active) heldLargo = -1;
        else {
            h->x = nx;  h->z = nz;
            h->y = ny - SLIME_CY - terrainY(nx, nz);
            if (h->y < 0) h->y = 0;
            h->vx = h->vy = h->vz = 0;
            h->thrown = 0;  h->bumped = 0;
            h->sucked = 1;
            on = 0;                                       /* con la boquilla tapada no aspira nada mas */
        }
    }

    /* slimes */
    for (i = 0; i < MAX_SLIMES; i++) {
        Slime *s = &slimes[i];
        int was = s->sucked;
        f32 dx, dz, d2, d, ty, rem, ay;

        if (i == heldLargo) continue;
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
            if ((IS_LARGO(s->type) || IS_AMAL(s->type)) && heldLargo < 0) {
                heldLargo = i;                /* muy grande para la mochila: se queda pegado a la boquilla */
                s->sucked = 1;
                nozAbsorb = ABSORB_FRAMES;
                hudDirty = 1;
            } else if (!IS_LARGO(s->type) && !IS_AMAL(s->type) && storeItemH(ITEM_SLIME0 + s->type, s->hunger)) {
                voiceCool = 0;  slimeSqueak(s, 110);       /* v61: "uii!" al entrar */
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
    if (on) veinMine(px, pz, fx, fz); else veinPull = 0;  /* v56: las vetas */
    if (on) waterSuck(px, py, pz, fx, fz, pitch);         /* v57: el agua */
}

/*
 * Efecto de disparo: lo disparado sale de verdad desde delante de tus ojos (asi la
 * trayectoria no cambia), pero se DIBUJA saliendo de la boquilla y en pocos cuadros
 * se junta con su trayectoria real. Solo cambia el dibujo, no la fisica.
 */
#define SHOT_FX      4
#define SHOT_FRAMES  8
typedef struct { int isSlime, idx, t; f32 ox, oy, oz; } ShotFx;
static ShotFx shotFx[SHOT_FX];

static void addShotFx(int isSlime, int idx, f32 fromX, f32 fromY, f32 fromZ, f32 x, f32 yAbs, f32 z)
{
    int k, best = 0;
    for (k = 0; k < SHOT_FX; k++) if (shotFx[k].t < shotFx[best].t) best = k;
    shotFx[best].isSlime = isSlime;  shotFx[best].idx = idx;  shotFx[best].t = SHOT_FRAMES;
    shotFx[best].ox = fromX - x;  shotFx[best].oy = fromY - yAbs;  shotFx[best].oz = fromZ - z;
}

static void updateShotFx(void)
{
    int k;
    for (k = 0; k < SHOT_FX; k++) if (shotFx[k].t > 0) shotFx[k].t--;
}

/* Cuanto mover el dibujo de un slime o un objeto recien disparado (0 si no aplica) */
static void shotOffset(int isSlime, int idx, f32 *dx, f32 *dy, f32 *dz)
{
    int k;
    *dx = *dy = *dz = 0;
    for (k = 0; k < SHOT_FX; k++) {
        f32 f;
        if (shotFx[k].t <= 0 || shotFx[k].isSlime != isSlime || shotFx[k].idx != idx) continue;
        f = shotFx[k].t * 4096 / SHOT_FRAMES;             /* 1 al salir .. 0 al juntarse */
        f = mulf32(f, f);                                 /* se junta suave al final */
        *dx = mulf32(shotFx[k].ox, f);  *dy = mulf32(shotFx[k].oy, f);  *dz = mulf32(shotFx[k].oz, f);
        return;
    }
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
    f32 horiz, x, y, z, vx, vy, vz, nx, ny, nz;

    if (heldLargo < 0 && sl->count <= 0) return 0;
    nozzlePos(px, py, pz, yaw, pitch, &nx, &ny, &nz);   /* de aqui se ve salir (solo el dibujo) */

    horiz = mulf32(FIRE_SPEED, cosLerp(pitch));
    x  = px - mulf32(sinLerp(yaw), floattof32(0.6));
    z  = pz - mulf32(cosLerp(yaw), floattof32(0.6));
    y  = py + floattof32(1.0) - terrainY(x, z);      /* altura sobre el terreno */
    if (y < floattof32(0.1)) y = floattof32(0.1);
    vx = mulf32(-sinLerp(yaw), horiz);
    vz = mulf32(-cosLerp(yaw), horiz);
    vy = mulf32(-sinLerp(pitch), FIRE_SPEED) + FIRE_LIFT;

    if (heldLargo >= 0 || IS_SLIME(sl->item)) {            /* disparando desde dentro de un corral, el slime sale dentro */
        int cp = corralOnlyAt(px, pz);
        if (cp >= 0) clampInCorral(cp, &x, &z, (heldLargo >= 0) ? LARGO_R : SLIME_R);
    }

    if (heldLargo >= 0) {                                 /* primero sale el largo pegado a la boquilla */
        Slime *s = &slimes[heldLargo];
        heldLargo = -1;
        if (s->active) {
            s->x = x;  s->z = z;  s->y = y;
            s->vx = vx;  s->vy = vy;  s->vz = vz;
            s->heading = yaw & 0x7FFF;
            s->sucked = 0;
            s->thrown = 1;
            s->bumped = 0;
            s->timer = 60;
            s->ignoreVac = BUMP_IGNORE;                   /* que no se vuelva a pegar enseguida */
            if (IS_AMAL(s->type)) amalBiteCd = AMAL_SHOT_CALM;   /* v58: al dispararlo no te muerde de inmediato */
            addShotFx(1, (int)(s - slimes), nx, ny - SLIME_CY, nz, x, terrainY(x, z) + y, z);
            nozFire = FIRE_FRAMES;
            hudDirty = 1;
            return 1;
        }
        hudDirty = 1;
        if (sl->count <= 0) return 0;
    }

    if (IS_SLIME(sl->item)) {
        if (inRanchM(px, pz, 0) && countRanch() >= RANCH_MAX) {   /* el rancho ya esta lleno */
            noteText = "Rancho lleno: 64 slimes";
            noteTimer = 150;
            hudDirty = 1;
            return 0;
        }
        freeWildSlot();                                   /* asegura un lugar libre */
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
            addShotFx(1, i, nx, ny - SLIME_CY, nz, x, terrainY(x, z) + y, z);
            ok = 1;
            break;
        }
    } else {
        {
            int idx = spawnItemIdx(sl->item, x, y, z, vx, vy, vz);
            ok = (idx >= 0);
            if (ok) {
                items[idx].thrown = 1;
                addShotFx(0, idx, nx, ny - ITEM_CY, nz, x, terrainY(x, z) + y, z);
            }
        }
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

/* ================================================================== */
/* v82: EFECTOS (chispitas). Pocas a la vez (FX_MAX), cada una es un   */
/* rombo que mira a la camara, brilla aunque sea de noche y se encoge. */
/*  - estrellitas amarillas al meter un slime en un corral             */
/*  - monedas doradas al vender en el mercado                          */
/*  - chispitas del color del plort cuando un slime suelta uno         */
/* ================================================================== */
#define FX_MAX   48                         /* v86: 48 (mas tipos de efectos) */
static void fogFor(f32 x, f32 z);
static void setColor(int r, int g, int b);
#define FX_NEAR  I2F(26)                    /* mas lejos no se ven (ni se gastan) */
/* v86: tipos de efecto (como se mueven y su forma) */
typedef struct Fx_ { f32 x, y, z, vx, vy, vz; short life, life0; u8 r, g, b, big, kind; } Fx;
static Fx fxs[FX_MAX];
static int fxN = 0;                         /* cuantas vivas (para no recorrer de mas) */
static int fxFree(void) { int n = 0, i; for (i = 0; i < FX_MAX; i++) if (fxs[i].life <= 0) n++; return n; }
/* Una sola particula (v86). big: tamano (0 chico, 1 grande, 2 polvo) */
static struct Fx_ *fxOne(int kind, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, int life, int r, int g, int b, int big)
{
    int i;
    if (abs(x - gpx) > FX_NEAR || abs(z - gpz) > FX_NEAR) return NULL;
    for (i = 0; i < FX_MAX; i++) {
        Fx *f = &fxs[i];
        if (f->life > 0) continue;
        f->x = x;  f->y = y;  f->z = z;  f->vx = vx;  f->vy = vy;  f->vz = vz;
        f->life = f->life0 = (short)life;
        f->r = (u8)r;  f->g = (u8)g;  f->b = (u8)b;  f->big = (u8)big;  f->kind = (u8)kind;
        if (i >= fxN) fxN = i + 1;
        return f;
    }
    return NULL;
}
static void fxBurst(f32 x, f32 y, f32 z, int n, int r, int g, int b, int big, f32 spd)
{
    int k;
    for (k = 0; k < n; k++) {
        int a = (k * 32768 / n + (rand() & 2047)) & 0x7FFF;
        if (!fxOne(FXK_SPARK, x, y, z, mulf32(sinLerp(a), spd), spd + (rand() % 400), mulf32(cosLerp(a), spd),
                   34 + (rand() & 7), r, g, b, big)) return;
    }
}
/* v86: polvito al caer (n bolitas que salen a los lados, crecen y se desvanecen) */
static void fxDust(f32 x, f32 y, f32 z, int n, int strong)
{
    int k, a0 = rand() & 0x7FFF;
    f32 sp = strong ? floattof32(0.05) : floattof32(0.03);
    for (k = 0; k < n; k++) {
        int a = (a0 + k * 32768 / n) & 0x7FFF;
        if (!fxOne(FXK_DUST, x + mulf32(sinLerp(a), floattof32(0.3)), y + floattof32(0.08), z + mulf32(cosLerp(a), floattof32(0.3)),
                   mulf32(sinLerp(a), sp), floattof32(0.008), mulf32(cosLerp(a), sp), 26 + (rand() & 7), 25, 22, 17, 2)) return;
    }
}
static void fxUpdate(void)
{
    int i, last = 0;
    for (i = 0; i < fxN; i++) {
        Fx *f = &fxs[i];
        if (f->life <= 0) continue;
        f->life--;
        f->x += f->vx;  f->y += f->vy;  f->z += f->vz;
        switch (f->kind) {
        case FXK_DUST:     f->vx = f->vx * 13 / 16;  f->vz = f->vz * 13 / 16;  f->vy = f->vy * 14 / 16;  break;
        case FXK_HEART:    f->vx = (sinLerp((f->life * 900 + i * 3000) & 0x7FFF) >> 9);  break;   /* sube meciendose */
        case FXK_DROP:     f->vy -= floattof32(0.008);  break;
        case FXK_SPLASH:   f->vy -= floattof32(0.012);  break;
        case FXK_FLY:                                                                           /* luciernaga: vaga */
            if ((f->life & 15) == 0) { f->vx = (rand() % 161) - 80;  f->vz = (rand() % 161) - 80;  f->vy = (rand() % 81) - 40; }
            break;
        case FXK_LEAF:     f->vy = -floattof32(0.012);  f->vx = sinLerp((f->life * 700 + i * 2000) & 0x7FFF) >> 7;  break;
        case FXK_CONFETTI: f->vy -= floattof32(0.005);  f->vx = f->vx * 15 / 16;  f->vz = f->vz * 15 / 16;
                           if (f->vy < -floattof32(0.04)) f->vy = -floattof32(0.04);  break;   /* cae como papelito */
        case FXK_TRAIL: case FXK_GLINT: break;
        default:           f->vy -= floattof32(0.006);  f->vx = f->vx * 15 / 16;  f->vz = f->vz * 15 / 16;  break;
        }
        if (f->kind != FXK_FLY && f->kind != FXK_LEAF && f->y < terrainY(f->x, f->z) - floattof32(0.3)) f->life = 0;   /* debajo del suelo: se acaba */
        if (f->life > 0) last = i + 1;
    }
    fxN = last;
}
static void fxDraw(void)
{
    int i, saved = lightK, curA = -1;
    v16 rx = (v16)(-camFZ), rz = (v16)camFX;               /* a la derecha de la camara */
    if (fxN == 0) return;
    for (i = 0; i < fxN; i++) {
        Fx *f = &fxs[i];
        int s, a, age;
        v16 ex, ez, ey;
        if (f->life <= 0) continue;
        age = f->life0 - f->life;
        a = 31;  lightK = 32;                              /* brillan aunque sea de noche */
        switch (f->kind) {
        case FXK_DUST:   s = 700 + age * 40;  a = clampi(f->life * 2, 2, 18);  lightK = saved;  break;   /* crece y se desvanece */
        case FXK_TRAIL:  s = 380 * f->life / f->life0 + 80;  a = clampi(f->life * 2, 2, 20);  break;
        case FXK_HEART:  s = 1350 * mini(age + 4, 12) / 12;  break;
        case FXK_FLY:    s = (((f->life + i * 5) & 31) < 18) ? 700 : 250;  a = 28;  break;              /* parpadea */
        case FXK_GLINT:  s = 1400 * (f->life < 8 ? f->life : 16 - mini(f->life, 16) + 1) / 8;  break;  /* sale y se va */
        case FXK_LEAF: case FXK_CONFETTI: s = 520;  lightK = saved;  break;
        case FXK_DROP:   s = 650;  break;
        case FXK_SPLASH: s = 800 * mini(f->life, 10) / 10;  a = 26;  break;
        default:         s = (f->big ? 1300 : 650) * mini(f->life, 12) / 12;  break;               /* al final se encoge */
        }
        if (a != curA) { glPolyFmt(POLY_ALPHA(a) | POLY_CULL_NONE | POLY_ID(a < 31 ? 60 + (i & 1) : PID_NONE));  curA = a; }
        ex = (v16)((rx * s) >> 12);  ez = (v16)((rz * s) >> 12);  ey = (v16)s;
        if (f->kind == FXK_LEAF || f->kind == FXK_CONFETTI) {   /* papelito u hoja: se voltea (se ve mas angosto) */
            int w = sinLerp((f->life * 1500 + i * 4000) & 0x7FFF);
            ex = (v16)((ex * (abs(w) + 600)) >> 12);  ez = (v16)((ez * (abs(w) + 600)) >> 12);  ey = (v16)(ey * 2 / 3);
        }
        fogFor(f->x, f->z);
        if (f->kind == FXK_FLY) fogK = 0;                  /* las luciernagas brillan sin niebla */
        glPushMatrix();
        glTranslatef32(f->x, f->y, f->z);
        glBegin(GL_QUADS);
        setColor(f->r, f->g, f->b);
        if (f->kind == FXK_HEART) {                        /* corazon: dos rombos arriba y uno grande abajo */
            v16 hx = ex / 2, hz = ez / 2, hy = ey / 2;
            glVertex3v16(-hx, -ey, -hz);  glVertex3v16(ex / 8, -hy / 2, ez / 8);  glVertex3v16(-hx, hy, -hz);  glVertex3v16(-ex, 0, -ez);
            glVertex3v16(hx, -ey, hz);    glVertex3v16(ex, 0, ez);              glVertex3v16(hx, hy, hz);    glVertex3v16(-ex / 8, -hy / 2, -ez / 8);
        } else if (f->kind == FXK_DROP) {                  /* gota: rombo alto */
            glVertex3v16(0, -ey, 0);  glVertex3v16(ex * 2 / 3, -ey / 3, ez * 2 / 3);  glVertex3v16(0, ey * 3 / 2, 0);  glVertex3v16(-ex * 2 / 3, -ey / 3, -ez * 2 / 3);
        } else {
            glVertex3v16(0, -ey, 0);  glVertex3v16(ex, 0, ez);  glVertex3v16(0, ey, 0);  glVertex3v16(-ex, 0, -ez);
        }
        if (f->big == 1 || f->kind == FXK_GLINT) {         /* la estrella: un rombo blanco chico encima */
            setColor(31, 31, 28);
            glVertex3v16(0, -ey / 3, 0);  glVertex3v16(ex / 3, 0, ez / 3);  glVertex3v16(0, ey / 3, 0);  glVertex3v16(-ex / 3, 0, -ez / 3);
        }
        glEnd();
        glPopMatrix(1);
    }
    lightK = saved;
    fogK = 0;
    glPolyFmt(POLY_OPACO);
}
/* v86: efectos de ambiente y de "juguete" (se llama una vez por paso del juego):
 * estelas de lo disparado, salpicadas al caer al agua, brillito de los plorts, gotitas de sudor
 * de los slimes con mucha hambre, luciernagas de noche, hojitas de los arboles y humito del jetpack. */
static u8 fxAirI[MAX_ITEMS], fxAirS[MAX_SLIMES];
static int shakeT = 0;                      /* v86: temblor de camara (el Gordo al reventar) */
static void fxSplash(f32 x, f32 z)
{
    int k;
    for (k = 0; k < 9; k++) {
        int a = (k * 3641 + (rand() & 1023)) & 0x7FFF;
        if (!fxOne(FXK_SPLASH, x, WATER_Y + floattof32(0.05), z, mulf32(sinLerp(a), floattof32(0.035)), floattof32(0.11) + (rand() & 255),
                   mulf32(cosLerp(a), floattof32(0.035)), 22 + (rand() & 7), 22, 28, 31, 0)) return;
    }
}
static void fxAmbient(f32 px, f32 py, f32 pz)
{
    int i;
    const f32 NEAR = I2F(16);
    for (i = 0; i < MAX_ITEMS; i++) {                     /* objetos: estela y salpicada */
        Item *it = &items[i];
        int air;
        if (!it->active || it->sucked) { fxAirI[i] = 0;  continue; }
        if (abs(it->x - px) > NEAR || abs(it->z - pz) > NEAR) { fxAirI[i] = 0;  continue; }
        air = it->y > 0;
        if (it->thrown && air && ((tick + i) & 1) == 0)
            fxOne(FXK_TRAIL, it->x, terrainY(it->x, it->z) + it->y + floattof32(0.2), it->z, 0, 0, 0, 12, 30, 30, 31, 0);
        if (fxAirI[i] && !air && terrainY(it->x, it->z) < WATER_Y && waterAt(it->x, it->z) != W_NONE) fxSplash(it->x, it->z);
        fxAirI[i] = (u8)air;
    }
    for (i = 0; i < MAX_SLIMES; i++) {                    /* slimes: estela, salpicada y sudor */
        Slime *s = &slimes[i];
        int air;
        if (!s->active || s->sucked) { fxAirS[i] = 0;  continue; }
        if (abs(s->x - px) > NEAR || abs(s->z - pz) > NEAR) { fxAirS[i] = 0;  continue; }
        air = s->y > 0;
        if (s->thrown && air && ((tick + i) & 1) == 0)
            fxOne(FXK_TRAIL, s->x, terrainY(s->x, s->z) + s->y + floattof32(0.3), s->z, 0, 0, 0, 12, 30, 30, 31, 0);
        if (fxAirS[i] && !air && terrainY(s->x, s->z) < WATER_Y && waterAt(s->x, s->z) != W_NONE && s->type != T_AGUA) fxSplash(s->x, s->z);
        fxAirS[i] = (u8)air;
        if (s->hunger >= HUNGER_AGIT && ((tick + i * 37) % 70) == 0 && !IS_AMAL(s->type)) {   /* gotita de sudor: tengo hambre! */
            int k = (rand() & 1) ? 1 : -1;
            fxOne(FXK_DROP, s->x + k * floattof32(0.3), terrainY(s->x, s->z) + s->y + floattof32(0.85), s->z,
                  k * floattof32(0.02), floattof32(0.05), 0, 24, 14, 24, 31, 0);
        }
    }
    if ((tick % 23) == 0) {                                /* brillito en un plort cercano al azar */
        int k = rand() % MAX_ITEMS;
        for (i = 0; i < 8; i++, k = (k + 1) % MAX_ITEMS) {
            Item *it = &items[k];
            if (it->active && !it->sucked && IS_PLORT(it->kind) && it->y == 0 && abs(it->x - px) < I2F(12) && abs(it->z - pz) < I2F(12)) {
                fxOne(FXK_GLINT, it->x, terrainY(it->x, it->z) + floattof32(0.4), it->z, 0, 0, 0, 16, 31, 31, 31, 0);
                break;
            }
        }
    }
    if (!caveIn && skyT < 16 && (tick % 19) == 0 && fxFree() > 16) {   /* luciernagas de noche (pasto) */
        int zn = zoneAt(F2I(px), F2I(pz));
        if (zn == Z_REEF || zn == Z_MOSS || zn == Z_RANCH) {
            int a = rand() & 0x7FFF;
            f32 d = I2F(3) + (rand() & 0x7FFF), x = px + mulf32(sinLerp(a), d), z = pz + mulf32(cosLerp(a), d);
            fxOne(FXK_FLY, x, terrainY(x, z) + floattof32(0.6) + (rand() & 0x1FFF), z, 0, 0, 0, 200 + (rand() & 63), 22, 31, 8, 0);
        }
    }
    if (!caveIn && (tick % 31) == 0 && objOrdN != 0) {    /* una hojita de un arbol cercano */
        int k = rand() % (numObjs > 0 ? numObjs : 1);
        for (i = 0; i < 6 && numObjs > 0; i++, k = (k + 7) % numObjs) {
            Obj *o = &objs[k];
            if (o->kind == OBJ_TREE && abs(o->x - px) < I2F(14) && abs(o->z - pz) < I2F(14)) {
                int a = rand() & 0x7FFF;
                fxOne(FXK_LEAF, o->x + mulf32(sinLerp(a), I2F(1)), o->gy + I2F(3) + (rand() & 0x1FFF), o->z + mulf32(cosLerp(a), I2F(1)),
                      0, 0, 0, 150, 8, 20 + (rand() & 7), 5, 0);
                break;
            }
        }
    }
    {                                                      /* "pop" de chispitas en la boquilla al guardar algo */
        static int lastAbs = 0;
        if (nozAbsorb > lastAbs) {
            f32 nx = px + mulf32(camFX, floattof32(1.1)) - mulf32(camFZ, floattof32(0.25));
            f32 nz = pz + mulf32(camFZ, floattof32(1.1)) + mulf32(camFX, floattof32(0.25));
            int k;
            for (k = 0; k < 5; k++) {
                int a = (k * 6553 + (rand() & 2047)) & 0x7FFF;
                fxOne(FXK_SPARK, nx, py + EYE_H - floattof32(0.35), nz, mulf32(sinLerp(a), floattof32(0.03)), floattof32(0.025) + (rand() & 127),
                      mulf32(cosLerp(a), floattof32(0.03)), 14 + (rand() & 3), 16, 31, 22, 0);
            }
        }
        lastAbs = nozAbsorb;
    }
    if (jetOn && (tick & 3) == 0)                          /* humito del jetpack bajo los pies */
        fxOne(FXK_DUST, px - mulf32(camFX, floattof32(0.3)), py - floattof32(0.1), pz - mulf32(camFZ, floattof32(0.3)),
              (rand() % 120) - 60, -floattof32(0.03), (rand() % 120) - 60, 18, 26, 26, 27, 2);
}
/* "+$14" que sube en la pantalla de arriba al vender (renglones 16 a 11) */
static char popTxt[12];
static void popUpdate(void)
{
    int row;
    if (popT <= 0) return;
    popT--;
    row = popT > 0 ? 11 + popT / 12 : -1;
    if (row != popRow) {
        if (popRow >= 0) topText(13, popRow, 0, "      ");
        if (row >= 0) topText(16 - (int)strlen(popTxt) / 2, row, 1, popTxt);
        popRow = row;
    }
}
static void popSale(int amount)
{
    int n = 0;
    if (popT > 0 && popRow >= 0) sscanf(popTxt, "+$%d", &n);      /* varias ventas seguidas: se suman */
    snprintf(popTxt, sizeof popTxt, "+$%d", n + amount);
    if (popRow >= 0) topText(13, popRow, 0, "      ");
    popRow = -1;
    popT = 60;
}

/* Vende los plorts que llegan volando al panel del mercado */
static void updateMarket(void)
{
    int i;

    if (saleFlash > 0) saleFlash--;

    for (i = 0; i < MAX_ITEMS; i++) {
        Item *it = &items[i];
        f32 dx, dz;
        int t;

        if (!it->active || it->sucked || !IS_PLORT(it->kind)) continue;
        if (it->y < SELL_Y0 || it->y > SELL_Y1) continue;

        dx = it->x - SELL_X;
        dz = it->z - SELL_Z;
        if (mulf32(dx, dx) + mulf32(dz, dz) > mulf32(SELL_R, SELL_R)) continue;

        t = it->kind - ITEM_PLORT0;
        money += price[t];
        lastSale = price[t];
        lastSaleType = t;
        saleMsgTimer = 180;
        saleFlash = 20;
        tutSold = 1;                                     /* v81: para el tutorial */
        fxBurst(SELL_X, terrainY(SELL_X, SELL_Z) + it->y, SELL_Z, 8, 31, 25, 4, 0, floattof32(0.07));   /* v82: monedas */
        popSale(lastSale);                               /* v82: "+$14" arriba */
        soldToday[t]++;                                  /* v50: el precio baja hasta el dia siguiente */

        it->active = 0;
        hudDirty = 1;
    }
}

/* ------------------------------------------------------------------ */
/* v56: Taller. Los recursos disparados a su boquilla se guardan; con  */
/* ellos y dinero se compran las mejoras del jugador (SELECT enfrente) */
/* ------------------------------------------------------------------ */
static void tallerIntake(void)
{
    int i;
    if (tallerFlash > 0) tallerFlash--;
    for (i = 0; i < MAX_ITEMS; i++) {
        Item *it = &items[i];
        f32 dx, dz;
        if (!it->active || it->sucked) continue;
        dx = it->x - TPOD_X;
        dz = it->z - (TPOD_Z - MACH_HZ);
        if (dx < -floattof32(0.8) || dx > floattof32(0.8) || dz < -floattof32(0.6) || dz > floattof32(0.3)) continue;
        if (it->y < floattof32(0.3) || it->y > floattof32(2.0)) continue;
        if (IS_RES(it->kind)) {
            int r = it->kind - ITEM_RES0;
            if (resStore[r] < RES_MAX) {
                resStore[r]++;
                it->active = 0;
                tallerFlash = 12;
                hudDirty = 1;
                SFX_ABSORB();
                continue;
            }
            machWarn("El deposito esta lleno");
        } else machWarn("El taller guarda recursos");
        it->z = TPOD_Z - MACH_HZ - floattof32(0.65);       /* rebota hacia ti */
        it->vz = -floattof32(0.08);
        it->vx = -(it->vx >> 1);
        it->vy = floattof32(0.08);
        it->thrown = 1;
    }
}

/* Compra el siguiente nivel: 0 listo, 1 falta dinero, 2 ya esta al maximo, 3 faltan recursos */
static int pupBuy(int k)
{
    int lvl = upLevel[k];
    const PupCost *c;
    if (lvl >= pupMax[k]) return 2;
    c = &pupCost[k][lvl];
    if (money < c->money) return 1;
    if ((c->r1 >= 0 && resStore[c->r1] < c->n1) || (c->r2 >= 0 && resStore[c->r2] < c->n2)) return 3;
    money -= c->money;
    if (c->r1 >= 0) resStore[c->r1] -= c->n1;
    if (c->r2 >= 0) resStore[c->r2] -= c->n2;
    upLevel[k]++;
    if (k == PU_ENERGY) { energy = ENERGY_MAX;  tired = 0; }
    if (k == PU_HEALTH) hp = HP_MAX;
    hudDirty = 1;
    return 0;
}

/* Los precios se recuperan poco a poco */
/* v50: el mercado cambia de un dia para otro. Lo que vendiste mucho hoy vale menos todo manana
 * (cada 5 plorts, un 10% menos; como mucho a la mitad). Lo que no vendiste se recupera un 20%. */
static void newMarketDay(void)
{
    int t;
    veinsRefill();                                        /* v56: las vetas se rellenan cada dia */
    for (t = 0; t < NUM_TYPES; t++) {
        int step = basePrice[t] / 10;
        if (step < 1) step = 1;
        /* v60: baja 10% por cada 15 vendidos (antes 5) y nunca de 65% (antes 50%): invita a cambiar de plort */
        if (soldToday[t] > 0) price[t] -= ((soldToday[t] + 14) / 15) * step;
        else                  price[t] += maxi(1, basePrice[t] / 5);
        price[t] = clampi(price[t], basePrice[t] * 65 / 100, basePrice[t]);
        soldToday[t] = 0;
    }
    hudDirty = 1;
}

/* ------------------------------------------------------------------ */
/* Dibujo                                                              */
/* ------------------------------------------------------------------ */

/* v82: COLORES MAS VIVOS. Separa cada color de su gris (saturacion) por SAT_K/16 antes de la luz y
 * la niebla. 16 = como antes. Toca todo lo que pasa por setColor y el suelo (no el cielo ni el GUI). */
#ifndef SAT_K
#define SAT_K  22
#endif
static inline void satBoost(int *r, int *g, int *b)
{
    int l = (*r * 5 + *g * 9 + *b * 2) >> 4;
    *r = clampi(l + (((*r - l) * SAT_K) >> 4), 0, 31);
    *g = clampi(l + (((*g - l) * SAT_K) >> 4), 0, 31);
    *b = clampi(l + (((*b - l) * SAT_K) >> 4), 0, 31);
}
/* Color con niebla: mezcla con el color del cielo segun fogK (0..32) */
static void setColor(int r, int g, int b)
{
    satBoost(&r, &g, &b);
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

#define GT_GRASS 0
#define GT_DIRT  1
#define GT_WOOD  2                          /* v52: madera (veta vertical, tablas) */
#define GT_STONE 3                          /* v52: piedra (manchas y grietas) */
#define GT_BARK  4                          /* v55: corteza (surcos verticales) */
#define GT_LEAF  5                          /* v55: hojas (manchitas de hojas con luz y sombra) */
#define GT_COUNT 6
#define GT_OBJ_NEAR 22                      /* objetos con textura hasta esta distancia */
/* v52: si boxTexOn, drawBox pone coordenadas de textura (32 pixeles por unidad).
 * boxTexSwap = 1: la veta va a lo largo (para tablas acostadas). Ver texBegin/texEnd. */
static int boxTexOn = 0, boxTexSwap = 0;
#define TC(a, b)  do { if (boxTexOn) { if (boxTexSwap) glTexCoord2t16((t16)((b) >> 3), (t16)((a) >> 3)); \
                                        else glTexCoord2t16((t16)((a) >> 3), (t16)((b) >> 3)); } } while (0)
static int boxBottom = 0;                  /* v80: 1 = drawBox/drawPyramid tambien ponen la tapa de abajo (objetos en el aire) */
static void drawBox(v16 hx, v16 h, v16 hz, int r, int g, int b)
{
    glBegin(GL_QUADS);
    setColor(r, g, b);                                    /* arriba */
    TC(-hx, -hz); glVertex3v16(-hx, h, -hz); TC(-hx, hz); glVertex3v16(-hx, h, hz);    /* v78: caras hacia afuera (culling) */
    TC(hx, hz);   glVertex3v16(hx, h, hz);   TC(hx, -hz); glVertex3v16(hx, h, -hz);

    setColor(SH(r, 85), SH(g, 85), SH(b, 85));            /* frente y atras */
    TC(-hx, 0); glVertex3v16(-hx, 0, hz);  TC(hx, 0); glVertex3v16(hx, 0, hz);
    TC(hx, h);  glVertex3v16(hx, h, hz);   TC(-hx, h); glVertex3v16(-hx, h, hz);
    TC(-hx, 0); glVertex3v16(-hx, 0, -hz); TC(-hx, h); glVertex3v16(-hx, h, -hz);
    TC(hx, h);  glVertex3v16(hx, h, -hz);  TC(hx, 0); glVertex3v16(hx, 0, -hz);

    setColor(SH(r, 68), SH(g, 68), SH(b, 68));            /* lados */
    TC(-hz, 0); glVertex3v16(hx, 0, -hz);  TC(-hz, h); glVertex3v16(hx, h, -hz);
    TC(hz, h);  glVertex3v16(hx, h, hz);   TC(hz, 0); glVertex3v16(hx, 0, hz);
    TC(-hz, 0); glVertex3v16(-hx, 0, -hz); TC(hz, 0); glVertex3v16(-hx, 0, hz);
    TC(hz, h);  glVertex3v16(-hx, h, hz);  TC(-hz, h); glVertex3v16(-hx, h, -hz);
    if (boxBottom) {                                      /* v80: abajo */
        setColor(SH(r, 50), SH(g, 50), SH(b, 50));
        TC(-hx, -hz); glVertex3v16(-hx, 0, -hz); TC(hx, -hz); glVertex3v16(hx, 0, -hz);
        TC(hx, hz);   glVertex3v16(hx, 0, hz);   TC(-hx, hz); glVertex3v16(-hx, 0, hz);
    }
    glEnd();
}
static void texBegin(int t, f32 x, f32 z);
static void texBeginAny(int t);
static void texEnd(void);

static void drawPyramid(v16 hw, v16 y0, v16 y1, int r, int g, int b)
{
    v16 s = (y1 > y0) ? hw : -hw;                         /* v78: caras hacia afuera, apunte arriba o abajo */
    glBegin(GL_TRIANGLES);
    setColor(r, g, b);                                    /* v55: TC por si lleva textura (hojas) */
    TC(-hw, -y0); glVertex3v16(-s, y0, hw);   TC(hw, -y0); glVertex3v16(s, y0, hw);    TC(0, -y1); glVertex3v16(0, y1, 0);
    TC(-hw, -y0); glVertex3v16(s, y0, -hw);   TC(hw, -y0); glVertex3v16(-s, y0, -hw);  TC(0, -y1); glVertex3v16(0, y1, 0);
    setColor(SH(r, 75), SH(g, 75), SH(b, 75));
    TC(-hw, -y0); glVertex3v16(hw, y0, s);    TC(hw, -y0); glVertex3v16(hw, y0, -s);   TC(0, -y1); glVertex3v16(0, y1, 0);
    TC(-hw, -y0); glVertex3v16(-hw, y0, -s);  TC(hw, -y0); glVertex3v16(-hw, y0, s);   TC(0, -y1); glVertex3v16(0, y1, 0);
    glEnd();
    if (boxBottom) {                                      /* v80: la base (mira al lado contrario de la punta) */
        glBegin(GL_QUADS);
        setColor(SH(r, 50), SH(g, 50), SH(b, 50));
        glVertex3v16(-hw, y0, -s); glVertex3v16(hw, y0, -s); glVertex3v16(hw, y0, s); glVertex3v16(-hw, y0, s);
        glEnd();
    }
}

/* Copa de dos conos (arriba y abajo), como un diamante */
static void drawBlob(v16 hw, v16 y0, v16 ym, v16 y1, int r, int g, int b)
{
    drawPyramid(hw, ym, y1, r, g, b);
    drawPyramid(hw, ym, y0, SH(r, 80), SH(g, 80), SH(b, 80));
}

/* Cuatro tipos de arbol segun o->var: pino, pino alto, redondo y arbolito chaparro */
static int treeScale(const Obj *o);
/* v78: las copas de los arboles se ven de los 2 lados (te puedes parar debajo o adentro de la copa) */
static void leafBegin(void) { texBeginAny(GT_LEAF);  glPolyFmt(POLY_2CARAS); }
static void leafEnd(void)   { texEnd();  glPolyFmt(POLY_OPACO); }
static void drawTree(const Obj *o)
{
    int type = (o->var >> 10) & 3;
    int sc = treeScale(o);                                /* v54: mas grandes (ver treeScale) */
    int tint = (o->var >> 2) & 3;
    f32 dx = o->x - gpx, dz = o->z - gpz;
    int far_ = (mulf32(dx, dx) + mulf32(dz, dz)) > I2F(20 * 20);   /* v54: de lejos, mas simple */
    int zn = zoneAt(F2I(o->x), F2I(o->z));

    glPushMatrix();
    glTranslatef32(o->x, o->gy, o->z);
    glRotateYi((o->var * 53) & 0x7FFF);
    glScalef32(sc, sc, sc);
    if (zn == Z_BEACH) {                                  /* v54: palmera (tronco alto y copa plana) */
        texBeginAny(GT_BARK);  drawBox(floattov16(0.13), floattov16(2.6), floattov16(0.13), 20, 14, 7);  texEnd();
        leafBegin();  drawBlob(floattov16(1.3), floattov16(2.3), floattov16(2.65), floattov16(2.9), 8 + tint, 22, 6);  leafEnd();
        glPopMatrix(1);
        return;
    }
    if (far_) {                                           /* de lejos: tronco y una copa */
        texBeginAny(GT_BARK);  drawBox(floattov16(0.22), floattov16(1.1), floattov16(0.22), 17, 10, 4);  texEnd();
        leafBegin();                             /* v58: la copa de lejos tambien con textura (Emi) */
        if (type == 2 || type == 3) drawPyramid(floattov16(1.1), floattov16(0.9), floattov16(3.0), 10 + tint, 24, 6);
        else drawPyramid(floattov16(0.95), floattov16(0.9), floattov16(type ? 4.2 : 3.1), 5, 19 + tint, 7);
        leafEnd();
        glPopMatrix(1);
        return;
    }
    if (type == 0) {                                      /* pino de dos pisos */
        texBeginAny(GT_BARK);  drawBox(floattov16(0.22), floattov16(1.1), floattov16(0.22), 17, 10, 4);  texEnd();
        leafBegin();  drawPyramid(floattov16(1.0),  floattov16(0.9), floattov16(2.4), 6, 20 + tint, 6);  leafEnd();
        leafBegin();  drawPyramid(floattov16(0.75), floattov16(1.9), floattov16(3.1), 8, 24 + tint, 8);  leafEnd();
    } else if (type == 1) {                               /* pino alto y delgado */
        texBeginAny(GT_BARK);  drawBox(floattov16(0.16), floattov16(1.0), floattov16(0.16), 15, 9, 4);  texEnd();
        leafBegin();  drawPyramid(floattov16(0.7),  floattov16(0.8), floattov16(2.8), 4, 15 + tint, 8);  leafEnd();
        leafBegin();  drawPyramid(floattov16(0.5),  floattov16(2.2), floattov16(4.4), 5, 18 + tint, 9);  leafEnd();
    } else if (type == 2) {                               /* arbol redondo */
        texBeginAny(GT_BARK);  drawBox(floattov16(0.26), floattov16(1.5), floattov16(0.26), 19, 12, 5);  texEnd();
        leafBegin();  drawBlob(floattov16(1.25), floattov16(1.3), floattov16(2.4), floattov16(3.3), 10 + tint, 25, 5);  leafEnd();
    } else {                                              /* arbolito chaparro */
        texBeginAny(GT_BARK);  drawBox(floattov16(0.2), floattov16(0.8), floattov16(0.2), 19, 12, 5);  texEnd();
        leafBegin();  drawBlob(floattov16(1.1), floattov16(0.6), floattov16(1.3), floattov16(2.0), 14 + tint, 25, 6);  leafEnd();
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
    texBegin(GT_STONE, o->x, o->z);
    drawBox(floattov16(0.6), floattov16(0.35), floattov16(0.6), 15, 18, 16);
    drawBox(floattov16(0.4), hgt, floattov16(0.4), 17, 21, 17);
    if (!broken) {
        glTranslatef32(0, hgt, 0);
        drawBox(floattov16(0.55), floattov16(0.25), floattov16(0.55), 14, 17, 15);
    }
    texEnd();
    glPopMatrix(1);
}

static int rockBig(const Obj *o);
static void drawRock(const Obj *o)
{
    int zn = zoneAt(F2I(o->x), F2I(o->z));
    rtR = (zn == Z_REEF) ? 9 : (zn == Z_QUARRY) ? -3 : (zn == Z_RUINS) ? 1 : 0;
    rtG = (zn == Z_REEF) ? 2 : (zn == Z_QUARRY) ? -1 : (zn == Z_RUINS) ? 2 : 0;
    rtB = (zn == Z_REEF) ? -5 : (zn == Z_QUARRY) ? 6 : (zn == Z_RUINS) ? 0 : 0;
    if (zn == Z_BEACH) { rtR = 6;  rtG = 4;  rtB = 0; }     /* v54: rocas de playa, claras */

    int sc = 3300 + ((o->var >> 3) & 0x7FF);              /* tamano 0.8 .. 1.3 */
    if (rockBig(o)) sc = sc * 9 / 5;                      /* v54: penascos */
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

    texBegin(GT_STONE, o->x, o->z);                       /* v52: textura de piedra de cerca */
#define RTC(x, y, z) TC((x) + (z), (y))
    glBegin(GL_QUADS);
    for (i = 0; i < 6; i++) {
        j = (i + 1) % 6;
        rockColor(gr - (i & 1) * 2 + 2, gr - (i & 1) * 2 + 2, gr + 3 - (i & 1) * 2);
        RTC(bx[i], 0, bz[i]); glVertex3v16(bx[i], ROCK_FOOT, bz[i]); RTC(sx[i], sy[i], sz[i]); glVertex3v16(sx[i], sy[i], sz[i]);   /* v78: hacia afuera */
        RTC(sx[j], sy[j], sz[j]); glVertex3v16(sx[j], sy[j], sz[j]); RTC(bx[j], 0, bz[j]); glVertex3v16(bx[j], ROCK_FOOT, bz[j]);
    }
    glEnd();
    glBegin(GL_TRIANGLES);
    for (i = 0; i < 6; i++) {
        j = (i + 1) % 6;
        rockColor(gr + 5 + (i % 3), gr + 5 + (i % 3), gr + 6 + (i % 3));
        TC(sx[j], sz[j]); glVertex3v16(sx[j], sy[j], sz[j]); TC(sx[i], sz[i]); glVertex3v16(sx[i], sy[i], sz[i]);
        TC(ax, az); glVertex3v16(ax, ay, az);
    }
    glEnd();
#undef RTC
    texEnd();
    glPopMatrix(1);
}

/* Sombra pegada al terreno: cada esquina toma la altura del suelo en su lugar */
#define SHADOW_LIFT floattof32(0.14)
static void drawResShape(int r, int var);
/* v56: veta de recursos. Se ven tantos recursos como le quedan (de 3); vacia queda solo la base.
 * Mientras la aspiras, tiembla. */
static void drawVein(const Obj *o, int idx)
{
    int r = VEIN_RES(o), left = veinLeft(o), k;
    f32 jx = 0, jz = 0;
    f32 dx = o->x - gpx, dz = o->z - gpz;
    int far_ = (mulf32(dx, dx) + mulf32(dz, dz)) > I2F(18 * 18);
    static const short px3[3] = { 0, 1300, -1200 }, pz3[3] = { 0, -1000, 900 };
    if (idx == veinPullObj && veinPull > 0) { jx = (sinLerp(tick * 4000) * veinPull) >> 13;  jz = (cosLerp(tick * 3100) * veinPull) >> 13; }
    glPushMatrix();
    glTranslatef32(o->x + (jx >> 4), o->gy - floattof32(0.05), o->z + (jz >> 4));
    glRotateYi((o->var * 41) & 0x7FFF);
    switch (r) {
    case R_PIEDRA:                                        /* roca gris con piedras de colores clavadas */
        texBegin(GT_STONE, o->x, o->z);
        drawBox(floattov16(0.55), floattov16(0.45), floattov16(0.45), 15, 15, 17);
        texEnd();
        if (!far_) for (k = 0; k < left; k++) {
            const unsigned char *c = stoneCols[(k + (o->var >> 3)) & 3];
            glPushMatrix();
            glTranslatef32(px3[k], floattof32(0.45), pz3[k]);
            drawBlob(floattov16(0.16), 0, floattov16(0.14), floattov16(0.42), c[0], c[1], c[2]);
            glPopMatrix(1);
        }
        break;
    case R_RESINA:                                        /* tocon con gotas de resina */
        texBegin(GT_BARK, o->x, o->z);
        drawBox(floattov16(0.42), floattov16(0.75), floattov16(0.42), 17, 11, 5);
        texEnd();
        drawBox(floattov16(0.36), floattov16(0.77), floattov16(0.36), 24, 19, 10);   /* la cara cortada */
        if (!far_) for (k = 0; k < left; k++) {
            glPushMatrix();
            glTranslatef32(k == 0 ? 0 : (k == 1 ? floattof32(0.44) : -floattof32(0.44)), k == 0 ? floattof32(0.77) : floattof32(0.3 + 0.15 * k), 0);
            drawBlob(floattov16(0.13), 0, floattov16(0.08), floattov16(0.26), resCol[r][0], resCol[r][1], resCol[r][2]);
            glPopMatrix(1);
        }
        break;
    case R_CONCHA:                                        /* conchas (o coral) junto a una piedrita */
    case R_CORAL:
        drawBox(floattov16(0.4), floattov16(0.14), floattov16(0.3), 24, 22, 16);   /* piedrita de la playa (la base) */
        for (k = 0; k < left; k++) {
            glPushMatrix();
            glTranslatef32(px3[k], 0, pz3[k]);
            glRotateYi(k * ANG(110));
            if (r == R_CORAL) glScalef32(floattof32(2.6), floattof32(2.6), floattof32(2.6));   /* el coral mas grande */
            else glScalef32(I2F(2), I2F(2), I2F(2));
            drawResShape(r, k);
            glPopMatrix(1);
        }
        break;
    case R_CRISTAL:                                       /* v57: roca oscura de la cueva con cristales que brillan */
        texBegin(GT_STONE, o->x, o->z);
        drawBox(floattov16(0.5), floattov16(0.35), floattov16(0.45), 9, 9, 13);
        texEnd();
        {
            int savedLight = lightK;
            lightK = 32;
            for (k = 0; k < left; k++) {
                glPushMatrix();
                glTranslatef32(px3[k] / 2, floattof32(0.33), pz3[k] / 2);
                glRotateZi(((k - 1) * 2400) & 0x7FFF);
                drawBlob(floattov16(0.13), 0, floattov16(0.14), floattov16(0.6) - k * 400, resCol[r][0], resCol[r][1], resCol[r][2]);
                glPopMatrix(1);
            }
            lightK = savedLight;
        }
        break;
    default:                                              /* piedra rota de las ruinas con piezas incrustadas */
        texBegin(GT_STONE, o->x, o->z);
        drawBox(floattov16(0.6), floattov16(0.55), floattov16(0.4), 17, 19, 16);
        texEnd();
        if (!far_) for (k = 0; k < left; k++) {
            glPushMatrix();
            glTranslatef32(px3[k], floattof32(0.42), -floattof32(0.36));
            drawBox(floattov16(0.12), floattov16(0.16), floattov16(0.06), resCol[r][0], resCol[r][1], resCol[r][2]);
            glPopMatrix(1);
        }
        break;
    }
    glPopMatrix(1);
}

static void drawShadow(f32 x, f32 z, v16 s)
{
    f32 gy = terrainY(x, z);
    f32 lift = SHADOW_LIFT;
    v16 a = (v16)(terrainY(x - s, z - s) - gy + lift);
    v16 b = (v16)(terrainY(x + s, z - s) - gy + lift);
    v16 c = (v16)(terrainY(x + s, z + s) - gy + lift);
    v16 d = (v16)(terrainY(x - s, z + s) - gy + lift);

    glPolyFmt(POLY_ALPHA(13) | POLY_CULL_NONE | POLY_ID(3));    /* gris translucido: se ve natural en cualquier suelo */
    glPushMatrix();
    glTranslatef32(x, gy, z);
    glColor(RGB15(9, 9, 10));
    glBegin(GL_QUADS);
    glVertex3v16(-s, a, -s); glVertex3v16(s, b, -s);
    glVertex3v16(s, c, s);   glVertex3v16(-s, d, s);
    glEnd();
    glPopMatrix(1);
    glPolyFmt(POLY_OPACO);
}

/* Detalle de cada slime (v37): 0 completo, 1 lejos (en la niebla: un anillo menos),
 * 2 minimo (cuerpo, cupula y ojos; sin sombra ni rasgos), 3 no se dibuja.
 * Lo decide planDetail() para no pasarse de los 2048 poligonos de la DS. */
#define LOD_FULL 0
#define LOD_LOW  1
#define LOD_TINY 2
#define LOD_SKIP 3
static int slimeLowDetail = 0;

/* v61: animo de la cara (lo pone drawSlime antes de dibujar el modelo) */
#define MOOD_HAPPY   0
#define MOOD_HUNGRY  1
#define MOOD_EAT     2
#define MOOD_SCARED  3
static int slimeMood = MOOD_HAPPY, slimeBlink = 0;
static void drawPlort(int r, int g, int b);   /* v63: la usa la plataforma */

/* un cuadro de la cara (en el plano z) */
static void faceQuad(v16 x0, v16 y0, v16 x1, v16 y1, v16 z)
{
    glVertex3v16(x0, y0, z); glVertex3v16(x1, y0, z);
    glVertex3v16(x1, y1, z); glVertex3v16(x0, y1, z);
}
/* un trazo inclinado: de (x0, y0) a (x1, y1) con grosor t */
static void faceStroke(v16 x0, v16 y0, v16 x1, v16 y1, v16 t, v16 z)
{
    glVertex3v16(x0, (v16)(y0 - t), z); glVertex3v16(x1, (v16)(y1 - t), z);
    glVertex3v16(x1, (v16)(y1 + t), z); glVertex3v16(x0, (v16)(y0 + t), z);
}
/* v61: ojos y boca segun el animo. Completo: ojos con brillo + boca (hasta 7 cuadros);
 * de lejos: solo los ojos (2 cuadros, como antes). */
static void drawFace(void)
{
    const v16 z = floattov16(0.84), zb = floattov16(0.86), y = floattov16(0.45);
    v16 w = floattov16(0.09), h = floattov16(0.15), yc = y;
    int k;
    if (slimeMood == MOOD_HUNGRY)      { h = floattov16(0.11);  yc = (v16)(y - floattov16(0.03)); }   /* ojos caidos */
    else if (slimeMood == MOOD_SCARED) { w = floattov16(0.12);  h = floattov16(0.19); }               /* ojotes */
    if (slimeMood == MOOD_EAT || slimeBlink) { w = floattov16(0.11);  h = floattov16(0.025); }      /* cerrados de gusto (o parpadeo) */
    glBegin(GL_QUADS);
    setColor(2, 2, 3);
    for (k = -1; k <= 1; k += 2) {
        v16 cx = (v16)(floattov16(0.28) * k);
        faceQuad((v16)(cx - w), (v16)(yc - h), (v16)(cx + w), (v16)(yc + h), z);
    }
    if (slimeLowDetail == LOD_FULL) {
        if (!(slimeMood == MOOD_EAT || slimeBlink)) {           /* brillito en cada ojo */
            setColor(31, 31, 31);
            for (k = -1; k <= 1; k += 2) {
                v16 cx = (v16)(floattov16(0.28) * k - floattov16(0.035));
                faceQuad(cx, (v16)(yc + h / 3), (v16)(cx + floattov16(0.05)), (v16)(yc + h / 3 + floattov16(0.06)), zb);
            }
        }
        setColor(2, 2, 3);
        switch (slimeMood) {
        case MOOD_HAPPY:                                        /* sonrisa: U */
            faceStroke(floattov16(-0.17), floattov16(0.27), floattov16(-0.06), floattov16(0.19), floattov16(0.022), z);
            faceQuad(floattov16(-0.06), floattov16(0.168), floattov16(0.06), floattov16(0.212), z);
            faceStroke(floattov16(0.06), floattov16(0.19), floattov16(0.17), floattov16(0.27), floattov16(0.022), z);
            break;
        case MOOD_HUNGRY:                                       /* triste: n */
            faceStroke(floattov16(-0.15), floattov16(0.17), floattov16(-0.05), floattov16(0.23), floattov16(0.02), z);
            faceQuad(floattov16(-0.05), floattov16(0.21), floattov16(0.05), floattov16(0.25), z);
            faceStroke(floattov16(0.05), floattov16(0.23), floattov16(0.15), floattov16(0.17), floattov16(0.02), z);
            break;
        case MOOD_EAT:                                          /* boca abierta, mascando */
            faceQuad(floattov16(-0.12), floattov16(0.15), floattov16(0.12), floattov16(0.31), z);
            setColor(29, 12, 15);
            faceQuad(floattov16(-0.075), floattov16(0.15), floattov16(0.075), floattov16(0.2), zb);
            break;
        default:                                                /* susto: o chiquita */
            faceQuad(floattov16(-0.055), floattov16(0.13), floattov16(0.055), floattov16(0.25), z);
            break;
        }
    }
    glEnd();
}

static void drawEye(v16 cx)
{
    const v16 w = floattov16(0.09);
    const v16 h = floattov16(0.15);
    const v16 y = floattov16(0.45);
    const v16 z = floattov16(0.84);                      /* un poco delante de la cara del cuerpo */
    glVertex3v16(cx - w, y - h, z); glVertex3v16(cx + w, y - h, z);
    glVertex3v16(cx + w, y + h, z); glVertex3v16(cx - w, y + h, z);
}

/* Perfil redondo del slime (como una gota): radio y altura de cada anillo de 6 lados.
 * Abajo se mete hacia adentro (ya no es plano), lo mas ancho queda a un cuarto de la altura. */
#define SB_RINGS 4
static const v16 SB_R[SB_RINGS] = { floattov16(0.55), floattov16(0.92), floattov16(0.95), floattov16(0.62) };
static const v16 SB_Y[SB_RINGS] = { floattov16(0.00), floattov16(0.25), floattov16(0.60), floattov16(0.98) };
#define SB_TOP   floattov16(1.12)
#define ACCENT_DY floattof32(0.15)                      /* los rasgos de arriba suben con la cupula, que es mas alta */

/* Una banda entre el anillo k y el k2: tira de 6 quads (GL_QUAD_STRIP: 14 vertices en vez de 24) */
static void slimeBand(int k, int k2)
{
    int i;
    glBegin(GL_QUAD_STRIP);
    for (i = 0; i <= 6; i++) {
        int m = i % 6;
        glVertex3v16((v16)((HX[m] * SB_R[k]) >> 12), SB_Y[k], (v16)((HZ[m] * SB_R[k]) >> 12));
        glVertex3v16((v16)((HX[m] * SB_R[k2]) >> 12), SB_Y[k2], (v16)((HZ[m] * SB_R[k2]) >> 12));
    }
    glEnd();
}

/* v80: tapa de abajo de un cuerpo de 6 lados (2 cuadros mirando hacia abajo) */
static void slimeBottom(v16 rr, v16 y, int r, int g, int b)
{
    static const u8 ORD[8] = { 0, 1, 2, 3, 3, 4, 5, 0 };
    int i;
    glBegin(GL_QUADS);
    setColor(r, g, b);
    for (i = 0; i < 8; i++) { int m = ORD[i];
        glVertex3v16((v16)((HX[m] * rr) >> 12), y, (v16)((HZ[m] * rr) >> 12)); }
    glEnd();
}

/* Cuerpo del slime: (r,g,b) abajo y (r2,g2,b2) arriba. Un largo lleva un color en cada mitad. */
static void drawSlimeBody2(int r, int g, int b, int r2, int g2, int b2)
{
    v16 rt = SB_R[SB_RINGS - 1], yt = SB_Y[SB_RINGS - 1];
    int i, j;

    if (slimeLowDetail == LOD_TINY) {                    /* minimo: la base y la cupula sale de lo mas ancho */
        setColor(SH(r, 75), SH(g, 75), SH(b, 75));
        slimeBand(0, 2);
        rt = SB_R[2];  yt = SB_Y[2];
    } else if (slimeLowDetail) {                                /* lejos: de la base directo a lo mas ancho de arriba */
        setColor(SH(r, 75), SH(g, 75), SH(b, 75));
        slimeBand(0, 2);
    } else {
        setColor(SH(r, 62), SH(g, 62), SH(b, 62));       /* panza redonda (mas oscura: le da sombra) */
        slimeBand(0, 1);
        setColor(SH(r, 82), SH(g, 82), SH(b, 82));
        slimeBand(1, 2);
    }
    if (slimeLowDetail != LOD_TINY) {
        setColor(SH(r2, 93), SH(g2, 93), SH(b2, 93));
        slimeBand(2, 3);
    }
    slimeBottom(SB_R[0], 0, SH(r, 45), SH(g, 45), SH(b, 45));   /* v80: tapa de abajo (con el culling se veia hueco desde abajo) */

    glBegin(GL_TRIANGLES);                               /* cupula de arriba */
    setColor(r2, g2, b2);
    for (i = 0; i < 6; i++) {
        j = (i + 1) % 6;
        glVertex3v16((v16)((HX[j] * rt) >> 12), yt, (v16)((HZ[j] * rt) >> 12));   /* v78: hacia afuera */
        glVertex3v16((v16)((HX[i] * rt) >> 12), yt, (v16)((HZ[i] * rt) >> 12));
        glVertex3v16(0, SB_TOP, 0);
    }
    glEnd();

    drawFace();                                          /* v61: ojos y boca con animo */
}

static void drawSlimeBody(int r, int g, int b)
{
    drawSlimeBody2(r, g, b, r, g, b);
}

/* v77: el Slime de Agua (diseno de Emi): bajito, plano y ancho de abajo como los slimes de las
 * primeras versiones, y un poco transparente para que se vea liquido. Mismos poligonos que un slime normal. */
static const v16 AG_R[SB_RINGS] = { floattov16(1.10), floattov16(1.02), floattov16(0.86), floattov16(0.52) };
static const v16 AG_Y[SB_RINGS] = { floattov16(0.00), floattov16(0.14), floattov16(0.44), floattov16(0.74) };
#define AG_TOP  floattov16(0.86)
static void aguaBand(int k, int k2)
{
    int i;
    glBegin(GL_QUAD_STRIP);
    for (i = 0; i <= 6; i++) {
        int m = i % 6;
        glVertex3v16((v16)((HX[m] * AG_R[k]) >> 12), AG_Y[k], (v16)((HZ[m] * AG_R[k]) >> 12));
        glVertex3v16((v16)((HX[m] * AG_R[k2]) >> 12), AG_Y[k2], (v16)((HZ[m] * AG_R[k2]) >> 12));
    }
    glEnd();
}
static void drawAguaBody(int phase)
{
    const int r = slimeCol[T_AGUA][0], g = slimeCol[T_AGUA][1], b = slimeCol[T_AGUA][2];
    v16 rt = AG_R[SB_RINGS - 1], yt = AG_Y[SB_RINGS - 1];
    int i, j, ripple = sinLerp(phase & 0x7FFF) >> 7;      /* la punta se mece como agua */
    glPolyFmt(POLY_ALPHA(AGUA_ALPHA) | POLY_CULL_NONE | POLY_ID(8));
    if (slimeLowDetail == LOD_TINY) {
        setColor(SH(r, 80), SH(g, 80), SH(b, 80));
        aguaBand(0, 2);
        rt = AG_R[2];  yt = AG_Y[2];
    } else if (slimeLowDetail) {                          /* lejos: un anillo menos */
        setColor(SH(r, 78), SH(g, 78), SH(b, 78));
        aguaBand(0, 2);
        setColor(r, g, b);
        aguaBand(2, 3);
    } else {
        setColor(SH(r, 70), SH(g, 70), SH(b, 70));       /* el charquito de abajo */
        aguaBand(0, 1);
        setColor(SH(r, 86), SH(g, 86), SH(b, 86));
        aguaBand(1, 2);
        setColor(r, g, b);
        aguaBand(2, 3);
    }
    glBegin(GL_TRIANGLES);                               /* arriba, mas claro (brillo del agua) */
    setColor(mini(31, r + 8), mini(31, g + 4), 31);
    for (i = 0; i < 6; i++) {
        j = (i + 1) % 6;
        glVertex3v16((v16)((HX[i] * rt) >> 12), yt, (v16)((HZ[i] * rt) >> 12));
        glVertex3v16((v16)((HX[j] * rt) >> 12), yt, (v16)((HZ[j] * rt) >> 12));
        glVertex3v16((v16)ripple, AG_TOP, 0);
    }
    glEnd();
    glPolyFmt(POLY_OPACO);
    glPushMatrix();                                      /* la cara, pegada al cuerpo (que es mas bajito) */
    glTranslatef32(0, -floattof32(0.08), -floattof32(0.04));
    drawFace();
    glPopMatrix(1);
}

/* Alas de la Hada: dos triangulos por lado que aletean (se dibujan por los dos lados) */
static void drawHadaWings(int flap)
{
    const v16 a = floattov16(0.20), b = floattov16(0.95), c = floattov16(0.30);
    const v16 hi = (v16)(floattov16(0.75) + flap), lo = floattov16(0.10);
    int side;
    glBegin(GL_TRIANGLES);
    for (side = -1; side <= 1; side += 2) {
        v16 xa = (v16)(a * side), xb = (v16)(b * side);
        setColor(27, 29, 31);
        glVertex3v16(xa, floattov16(0.15), 0);  glVertex3v16(xb, hi, -c);  glVertex3v16(xb, lo, c);
        glVertex3v16(xa, floattov16(0.15), 0);  glVertex3v16(xb, lo, c);   glVertex3v16(xb, hi, -c);
        setColor(20, 24, 31);
        glVertex3v16(xa, floattov16(0.15), 0);  glVertex3v16(xb, lo, c);   glVertex3v16((v16)(xb * 3 / 4), floattov16(-0.25), c);
        glVertex3v16(xa, floattov16(0.15), 0);  glVertex3v16((v16)(xb * 3 / 4), floattov16(-0.25), c);  glVertex3v16(xb, lo, c);
    }
    glEnd();
}

/* Rasgo propio de cada slime (se dibuja en el espacio del cuerpo). La Fresa es el slime "basico" y no lleva nada. */
static void drawSlimeAccent(int type, int phase)
{
    int i, savedLight = lightK;
    boxBottom = 1;                                       /* v80: las piedras del Antiguo flotan */
    switch (type) {
    case 1: {                                            /* Arandano: corona de hojas oscuras como el caliz de un arandano */
        twoSidedDepth++;  glPolyFmt(POLY_2CARAS);         /* v80: hojas planas */
        glBegin(GL_TRIANGLES);
        for (i = 0; i < 5; i++) {
            int a = i * 6554, a0 = a - 1500, a1 = a + 1500;
            setColor(i & 1 ? 4 : 6, i & 1 ? 9 : 12, i & 1 ? 20 : 24);
            glVertex3v16((v16)mulf32(sinLerp(a1), 410), floattov16(0.92), (v16)mulf32(cosLerp(a1), 410));   /* v80: hacia arriba */
            glVertex3v16((v16)mulf32(sinLerp(a0), 410), floattov16(0.92), (v16)mulf32(cosLerp(a0), 410));
            glVertex3v16((v16)mulf32(sinLerp(a), 1300), floattov16(1.12), (v16)mulf32(cosLerp(a), 1300));
        }
        glEnd();
        twoSidedDepth--;  glPolyFmt(POLY_OPACO);
        break;
    }
    case 2:                                              /* Ambar: cristal de resina en la cabeza */
        drawPyramid(floattov16(0.2), floattov16(0.8), floattov16(1.6), 31, 27, 12);
        glPushMatrix();
        glTranslatef32(floattof32(0.32), floattof32(-0.05), floattof32(0.1));
        drawPyramid(floattov16(0.11), floattov16(0.7), floattov16(1.1), 28, 20, 6);
        glPopMatrix(1);
        break;
    case 3:                                              /* Lava: llamas que bailan, brillan siempre */
        lightK = 32;
        for (i = 0; i < 3; i++) {
            int w = sinLerp((phase * 3 + i * 11000) & 0x7FFF) >> 7;
            glPushMatrix();
            glTranslatef32(floattof32(0.22) * (i - 1), 0, floattof32(0.05) * (i == 1 ? -2 : 1));
            drawPyramid(floattov16(0.14), floattov16(0.82), (v16)(floattov16(1.35) + (i == 1 ? floattov16(0.3) : 0) + w), 31, i == 1 ? 24 : 12, 2);
            glPopMatrix(1);
        }
        lightK = savedLight;
        break;
    case 4:                                              /* Limon: punta de limon arriba y una hojita */
        drawPyramid(floattov16(0.16), floattov16(0.88), floattov16(1.35), 31, 31, 9);
        glBegin(GL_TRIANGLES);
        setColor(6, 22, 6);
        glVertex3v16(floattov16(0.06), floattov16(1.0), 0);
        glVertex3v16(floattov16(0.5), floattov16(1.25), floattov16(0.06));
        glVertex3v16(floattov16(0.1), floattov16(0.95), floattov16(0.16));
        glVertex3v16(floattov16(0.06), floattov16(1.0), 0);
        glVertex3v16(floattov16(0.1), floattov16(0.95), floattov16(0.16));
        glVertex3v16(floattov16(0.5), floattov16(1.25), floattov16(0.06));
        glEnd();
        break;
    case 5:                                              /* Antiguo: piedras que lo orbitan y una runa que brilla */
        for (i = 0; i < 3; i++) {
            int a = (phase * 2 + i * 10923) & 0x7FFF;
            glPushMatrix();
            glTranslatef32(mulf32(sinLerp(a), 2900), floattof32(0.95) + (i * 700 & 0xFFF) / 4, mulf32(cosLerp(a), 2900));
            glRotateYi(a);
            drawBox(floattov16(0.09), floattov16(0.18), floattov16(0.09), 14, 13, 18);
            glPopMatrix(1);
        }
        lightK = 32;
        drawPyramid(floattov16(0.1), floattov16(0.98), floattov16(1.3), 27, 12, 31);
        lightK = savedLight;
        break;
    default:
        break;
    }
    boxBottom = 0;
}

/* v70: los tentaculos del amalgama: una cinta en cruz (se ve desde cualquier lado) y la punta */
static int tongDrawn = 0;                   /* (pruebas) */
static void drawTongues(void)
{
    int i;
    tongDrawn = 0;
    for (i = 0; i < MAX_SLIMES; i++) {
        const Slime *s = &slimes[i], *o;
        f32 dx, dz, d, ex, ez, ey, px, pz, y0;
        int k;
        if (tongT[i] <= 0 || !s->active || i == heldLargo) continue;
        o = &slimes[(int)tongTo[i]];
        if (!o->active || culled(s->x, s->z, 6)) continue;
        dx = o->x - s->x;  dz = o->z - s->z;
        d = sqrtf32(mulf32(dx, dx) + mulf32(dz, dz));
        if (d < floattof32(0.3)) continue;
        k = tongT[i] < TONG_EXT ? tongT[i] * 4096 / TONG_EXT : 4096;   /* estirandose */
        y0 = s->y + floattof32(0.45);
        ex = mulf32(dx, k);  ez = mulf32(dz, k);  ey = mulf32(o->y + floattof32(0.3) - y0, k);
        px = mulf32(divf32(-dz, d), floattof32(0.15));  pz = mulf32(divf32(dx, d), floattof32(0.15));
        fogFor(s->x, s->z);
        glPushMatrix();
        glTranslatef32(s->x, terrainY(s->x, s->z) + y0, s->z);
        glBegin(GL_QUADS);
        setColor(26, 7, 18);                              /* acostada */
        glVertex3v16((v16)px, 0, (v16)pz);  glVertex3v16((v16)-px, 0, (v16)-pz);
        glVertex3v16((v16)(ex - px / 2), (v16)ey, (v16)(ez - pz / 2));  glVertex3v16((v16)(ex + px / 2), (v16)ey, (v16)(ez + pz / 2));
        setColor(20, 5, 15);                              /* parada */
        glVertex3v16(0, floattov16(0.15), 0);  glVertex3v16(0, -floattov16(0.15), 0);
        glVertex3v16((v16)ex, (v16)(ey - floattof32(0.07)), (v16)ez);  glVertex3v16((v16)ex, (v16)(ey + floattof32(0.07)), (v16)ez);
        glEnd();
        glTranslatef32(ex, ey - floattof32(0.1), ez);   /* la punta: una bolita que se pega */
        drawBox(floattov16(0.13), floattov16(0.2), floattov16(0.13), 28, 10, 22);
        glPopMatrix(1);
        tongDrawn++;
    }
}

/* v57: Slime amalgama (diseno propio): cuerpo morado lodoso con la cupula verde enfermo,
 * tres ojos amarillos que brillan (desparejos) y una corona de puas chuecas que se mueven */
#define AMAL_ACC_P  32
static void drawAmalModel(int phase)
{
    int i, savedLight = lightK;
    v16 open_ = (v16)((sinLerp((phase * 3) & 0x7FFF) + 4096) * 90 >> 12);   /* la boca se abre y se cierra un poco */
    v16 mx = floattov16(0.48), mt = floattov16(0.60), mb = (v16)(floattov16(0.14) - open_);
    v16 zt = floattov16(0.91), zb = floattov16(0.88);
    drawSlimeBody2(9, 2, 13, 13, 4, 18);                  /* todo morado: abajo oscuro, arriba un poco mas claro */
    if (slimeLowDetail == LOD_TINY) return;
    lightK = 32;                                          /* la boca y los ojos brillan hasta de noche */
    twoSidedDepth++;  glPolyFmt(POLY_2CARAS);             /* v80: la bocota sale del cuerpo: se ve de los 2 lados */
    glBegin(GL_QUADS);
    setColor(9, 0, 4);                                    /* la bocota: tapa los ojitos del cuerpo */
    glVertex3v16(-mx, mb, zb);  glVertex3v16(mx, mb, zb);  glVertex3v16(mx, mt, zt);  glVertex3v16(-mx, mt, zt);
    setColor(31, 28, 6);                                  /* ojos enojados (chuecos hacia el centro) */
    glVertex3v16(-floattov16(0.40), floattov16(0.76), floattov16(0.80));  glVertex3v16(-floattov16(0.12), floattov16(0.68), floattov16(0.82));
    glVertex3v16(-floattov16(0.12), floattov16(0.76), floattov16(0.81));  glVertex3v16(-floattov16(0.40), floattov16(0.86), floattov16(0.79));
    glVertex3v16(floattov16(0.12), floattov16(0.68), floattov16(0.82));   glVertex3v16(floattov16(0.40), floattov16(0.76), floattov16(0.80));
    glVertex3v16(floattov16(0.40), floattov16(0.86), floattov16(0.79));   glVertex3v16(floattov16(0.12), floattov16(0.76), floattov16(0.81));
    glEnd();
    lightK = savedLight;
    glBegin(GL_TRIANGLES);                                /* dientes: 5 arriba, 4 abajo */
    setColor(29, 27, 22);
    for (i = 0; i < 5; i++) {
        v16 x0 = (v16)(-mx + i * (2 * mx) / 5), x1 = (v16)(x0 + (2 * mx) / 5), xc = (v16)((x0 + x1) / 2);
        glVertex3v16(x1, mt, zt + 40);  glVertex3v16(x0, mt, zt + 40);  glVertex3v16(xc, (v16)(mt - floattov16(0.17)), zt + 20);   /* v80: hacia afuera */
    }
    for (i = 0; i < 4; i++) {
        v16 x0 = (v16)(-mx + floattov16(0.06) + i * (2 * mx - floattov16(0.12)) / 4), x1 = (v16)(x0 + (2 * mx - floattov16(0.12)) / 4), xc = (v16)((x0 + x1) / 2);
        glVertex3v16(x0, mb, zb + 40);  glVertex3v16(x1, mb, zb + 40);  glVertex3v16(xc, (v16)(mb + floattov16(0.14)), zb + 30);
    }
    glEnd();
    twoSidedDepth--;  glPolyFmt(POLY_OPACO);
    for (i = 0; i < 5; i++) {                             /* puas chuecas */
        int a = i * 6554 + 1200, w = sinLerp((phase * 2 + i * 9000) & 0x7FFF) >> 8;
        glPushMatrix();
        glTranslatef32(mulf32(sinLerp(a), floattof32(0.45)), floattof32(0.75), mulf32(cosLerp(a), floattof32(0.45)));
        glRotateZi((i * 2300 - 4600 + w * 8) & 0x7FFF);
        drawPyramid(floattov16(0.12), 0, floattov16(0.42) + (v16)(i & 1 ? 700 : 0), 6, 1, 9);
        glPopMatrix(1);
    }
}

/* Cuerpo y rasgos de un slime (puro o largo), en el espacio del cuerpo. Las alas de la Hada van aparte. */
static void drawSlimeModel(int type, int phase)
{
    int ta, tb;
    if (IS_AMAL(type)) { drawAmalModel(phase);  return; }   /* v57 */
    if (type == T_AGUA) { drawAguaBody(phase);  return; }  /* v77: cuerpo liquido */
    ta = partA(type);  tb = partB(type);
    drawSlimeBody2(slimeCol[ta][0], slimeCol[ta][1], slimeCol[ta][2],
                   slimeCol[tb][0], slimeCol[tb][1], slimeCol[tb][2]);
    if (slimeLowDetail == LOD_TINY) return;              /* minimo: sin rasgos */
    if (ta == tb) {
        glPushMatrix();
        glTranslatef32(0, ACCENT_DY, 0);
        drawSlimeAccent(ta, phase);
        glPopMatrix(1);
        return;
    }
    /* largo: los rasgos de los dos tipos, uno a cada lado */
    twoSidedDepth++;  glPolyFmt(POLY_2CARAS);             /* v80: van de lado y salen del cuerpo: de los 2 lados */
    glPushMatrix();
    glTranslatef32(-floattof32(0.24), ACCENT_DY, 0);
    drawSlimeAccent(ta, phase);
    glPopMatrix(1);
    glPushMatrix();
    glTranslatef32(floattof32(0.24), ACCENT_DY, 0);
    drawSlimeAccent(tb, phase + 5000);
    glPopMatrix(1);
    twoSidedDepth--;  glPolyFmt(POLY_OPACO);
}

/* v68: el animo de la cara. Afuera (los silvestres) siempre contentos aunque tengan hambre (Emi) */
static int moodOf(const Slime *s, int idx)
{
    if (s->type == T_AGUA && !scaredT[idx] && s->digest == 0) return aguaWet(s) ? MOOD_HAPPY : MOOD_HUNGRY;   /* v76: seco esta triste */
    return scaredT[idx] ? MOOD_SCARED : (s->digest > 0) ? MOOD_EAT :
           (s->hunger >= HUNGER_EAT && inRanchM(s->x, s->z, 0)) ? MOOD_HUNGRY : MOOD_HAPPY;
}
static void drawSlime(const Slime *s, int lod)
{
    int largo = IS_LARGO(s->type) || IS_AMAL(s->type);
    f32 base = IS_AMAL(s->type) ? AMAL_SCALE : largo ? LARGO_SCALE : floattof32(0.75);
    f32 sx, sy, gy, ox, oy, oz;
    v16 sh;
    f32 shr;

    int idx = (int)(s - slimes), yaw;
    if (lod >= LOD_SKIP || culled(s->x, s->z, 2)) return;
    fogFor(s->x, s->z);
    slimeLowDetail = lod;

    /* v61: animo de la cara */
    slimeMood = moodOf(s, idx);
    slimeBlink = ((tick + s->wob) % 211) < 6;
    if (slimeMood != MOOD_SCARED && slimeMood != MOOD_EAT && antiguoNap(s) && s->y == 0 && !s->sucked) slimeBlink = 1;   /* v64: dormido */
    if (scaredT[idx]) scaredT[idx]--;
    /* v61: aterriza: se aplasta un momento */
    if (s->y > 0 && !s->sucked) wasAir[idx] = 1;
    else if (wasAir[idx]) { wasAir[idx] = 0;  if (!s->sucked) landT[idx] = 10; }
    /* v61: te voltea a ver si estas cerca (y no anda huyendo) */
    yaw = s->heading & 0x7FFF;
    {
        f32 dx = gpx - s->x, dz = gpz - s->z;
        int want = yaw, near_ = 0, diff;
        if (!s->sucked && !s->thrown && s->y == 0 && !scaredT[idx] && !IS_AMAL(s->type) &&
            abs(dx) < I2F(6) && abs(dz) < I2F(6) && mulf32(dx, dx) + mulf32(dz, dz) < I2F(36) && mulf32(dx, dx) + mulf32(dz, dz) > 0) {
            f32 d = sqrtf32(mulf32(dx, dx) + mulf32(dz, dz));
            want = angleFromDir(divf32(dx, d), divf32(dz, d)) & 0x7FFF;
            near_ = 1;
        }
        if (near_ && !lookOn[idx] && slimeMood == MOOD_HAPPY && (rand() & 3) == 0) slimeSqueak(s, 70);   /* "hola" */
        lookOn[idx] = (unsigned char)near_;
        if (s->y > 0 || s->sucked) faceYaw[idx] = (unsigned short)yaw;         /* saltando: mira a donde va */
        else {
            diff = ((want - faceYaw[idx] + 0x4000) & 0x7FFF) - 0x4000;          /* el camino corto */
            if (diff > 700) diff = 700; else if (diff < -700) diff = -700;
            faceYaw[idx] = (unsigned short)((faceYaw[idx] + diff) & 0x7FFF);
        }
        yaw = faceYaw[idx];
    }

    if (s->sucked) {
        sy = mulf32(base, 5300);
        sx = mulf32(base, 3600);
    } else if (s->y > 0) {
        f32 a = abs(s->vy) * 3 / 2;                                            /* v61: se estira mas al volar */
        sy = mulf32(base, 4096 + a);
        sx = mulf32(base, 4096 - (a >> 1));
    } else if (plortPop[idx] > 0) {                                            /* v61: suelta el plort: se encoge y rebota */
        int k = plortPop[idx]--;
        sy = mulf32(base, 4096 - k * 60);
        sx = mulf32(base, 4096 + k * 40);
    } else if (landT[idx] > 0) {                                               /* v61: recien caido: aplastado */
        int k = landT[idx]--;
        sy = mulf32(base, 4096 - k * 95);
        sx = mulf32(base, 4096 + k * 70);
    } else if (s->digest > 0) {
        /* digiriendo: se hincha y late mas rapido */
        int w = sinLerp((tick * 1800 + s->wob) & 0x7FFF);
        sy = mulf32(base, 4400 + (w >> 3));
        sx = mulf32(base, 4400 - (w >> 4));
    } else {
        int w = sinLerp((tick * ((s->hunger >= HUNGER_AGIT) ? 1100 : 500) + s->wob) & 0x7FFF);   /* agitado: tiembla mas rapido */
        sy = mulf32(base, 4096 + (w >> 4));
        sx = mulf32(base, 4096 - (w >> 5));
    }

    shr = (largo ? floattof32(1.35) : floattof32(0.8)) - (s->y >> 2);
    if (shr < 800) shr = 800;
    sh = (v16)shr;
    if (lod < LOD_TINY) drawShadow(s->x, s->z, sh);

    gy = terrainY(s->x, s->z);
    shotOffset(1, (int)(s - slimes), &ox, &oy, &oz);     /* recien disparado: se ve saliendo de la boquilla */

    if (hasPart(s->type, T_HADA)) {                       /* flota, brilla y titila cuando se esta por ir */
        int savedLight = lightK;
        int bob = sinLerp((tick * 420 + s->wob) & 0x7FFF) >> 5;
        if (s->fade > HADA_FADE - 360 && (tick & 4)) return;
        lightK = 32;
        glPushMatrix();
        glTranslatef32(s->x + ox, gy + s->y + SHADOW_LIFT + floattof32(0.45) + bob + oy, s->z + oz);
        glRotateYi(yaw);
        glPushMatrix();
        glScalef32(sx, sy, sx);
        drawSlimeModel(s->type, tick * 400 + s->wob);
        glPopMatrix(1);
        glTranslatef32(0, mulf32(base, floattof32(0.6)), 0);
        if (largo) glScalef32(5461, 5461, 5461);          /* alas mas grandes para el largo */
        if (lod < LOD_TINY) drawHadaWings(sinLerp((tick * 3000) & 0x7FFF) >> 6);
        glPopMatrix(1);
        lightK = savedLight;
        slimeMood = MOOD_HAPPY;  slimeBlink = 0;
        return;
    }

    if (s->type == T_AGUA && gy < WATER_Y - floattof32(0.3)) gy = WATER_Y - floattof32(0.3);   /* v76: flota en la poza */
    glPushMatrix();
    glTranslatef32(s->x + ox, gy + s->y + SHADOW_LIFT + oy, s->z + oz);    /* sobre la sombra: no la atraviesa */
    glRotateYi(yaw);
    glScalef32(sx, sy, sx);
    drawSlimeModel(s->type, tick * 400 + s->wob);
    glPopMatrix(1);
    slimeMood = MOOD_HAPPY;  slimeBlink = 0;                   /* lo demas (menus, boquilla) con cara contenta */
}

/* ------------------------------------------------------------------ */
/* v63: GORDOS y TELETRANSPORTADORES                                   */
/* ------------------------------------------------------------------ */
static void gordoBurst(int g)
{
    const GordoDef *d = &gordoDef[g];
    f32 x = I2F(d->x), z = I2F(d->z);
    int k;
    static char msg[40];
    gordoDone |= 1 << g;
    for (k = 0; k < GORDO_PLORTS + GORDO_RES; k++) {           /* todo sale volando en circulo */
        int a = (k * 0x8000 / (GORDO_PLORTS + GORDO_RES) + (rand() & 0x3FF)) & 0x7FFF;
        f32 sp = floattof32(0.10) + (rand() & 0x1FF);
        int kind = k < GORDO_PLORTS ? ITEM_PLORT0 + d->type : ITEM_RES0 + d->res;
        spawnItem(kind, x + sinLerp(a) * 2, floattof32(1.6), z + cosLerp(a) * 2,
                  mulf32(sinLerp(a), sp), floattof32(0.16) + (rand() & 0xFF), mulf32(cosLerp(a), sp));
    }
    if (!sndAtF(SN_PLORT, x, z, 127, 40, 8200)) sfxAt(x, z, DutyCycle_50, 300, 90, 20, 100);
    sndAtF(SN_CHILLIDO1, x, z, 120, 40, 10500);                 /* un "uiii" grave de gigante */
    {                                                          /* v86: confeti y temblor */
        static const u8 cc[6][3] = { { 31, 10, 14 }, { 31, 26, 6 }, { 8, 26, 31 }, { 12, 30, 10 }, { 26, 12, 31 }, { 31, 31, 31 } };
        for (k = 0; k < 24; k++) {
            int a = (k * 1365 + (rand() & 1023)) & 0x7FFF;
            f32 sp = floattof32(0.06) + (rand() & 0x1FF);
            fxOne(FXK_CONFETTI, x, terrainY(x, z) + floattof32(2.2), z, mulf32(sinLerp(a), sp), floattof32(0.14) + (rand() & 0x1FF),
                  mulf32(cosLerp(a), sp), 90 + (rand() & 31), cc[k % 6][0], cc[k % 6][1], cc[k % 6][2], 0);
        }
        fxBurst(x, terrainY(x, z) + floattof32(1.5), z, 8, slimeCol[d->type][0], slimeCol[d->type][1], slimeCol[d->type][2], 1, floattof32(0.12));
        if (abs(x - gpx) < I2F(24) && abs(z - gpz) < I2F(24)) shakeT = 18;
    }
    snprintf(msg, sizeof msg, "El Gordo %s revento!", typeShort(d->type));
    noteText = msg;  noteTimer = 300;  hudDirty = 1;
}

/* Come la comida que le llega (disparada o que rueda hasta el) */
static void updateGordos(void)
{
    int g, i;
    for (g = 0; g < NUM_GORDOS; g++) {
        const GordoDef *d = &gordoDef[g];
        f32 gx = I2F(d->x), gz = I2F(d->z), r;
        if (gordoEatT[g] > 0) gordoEatT[g]--;
        if ((gordoDone >> g) & 1) continue;
        if (gordoBurstT[g] > 0) {                                /* temblando antes de reventar */
            if (--gordoBurstT[g] == 0) gordoBurst(g);
            continue;
        }
        if (abs(gpx - gx) > I2F(40) || abs(gpz - gz) > I2F(40)) continue;
        r = mulf32(gordoScale(g), floattof32(0.92)) + ITEM_R + floattof32(0.7);   /* lo que lo toca */
        for (i = 0; i < MAX_ITEMS; i++) {
            Item *it = &items[i];
            f32 dx, dz;
            int food;
            if (!it->active || it->sucked || !IS_FOOD(it->kind)) continue;
            dx = it->x - gx;  dz = it->z - gz;
            if (abs(dx) > r || abs(dz) > r || mulf32(dx, dx) + mulf32(dz, dz) > mulf32(r, r)) continue;
            if (it->y > mulf32(gordoScale(g), floattof32(1.3))) continue;   /* le paso por encima */
            food = it->kind - ITEM_FOOD0;
            if (!dietAllowsPure(d->type, food)) continue;              /* no le gusta: rebota y se queda ahi */
            it->active = 0;
            gordoFed[g] += (food == slimeFav[d->type]) ? 2 : 1;
            gordoEatT[g] = 45;
            if (!sndAtF(SN_COMER, gx, gz, 120, 30, 11000)) sfxAt(gx, gz, DutyCycle_25, 200, 120, 6, 90);
            if (gordoFed[g] >= d->need) {
                gordoFed[g] = d->need;
                gordoBurstT[g] = 75;                                    /* 1 segundo y cachito temblando */
                sndAtF(SN_SUSTO, gx, gz, 110, 40, 11500);
            } else {
                static char msg[40];
                snprintf(msg, sizeof msg, "Gordo %s: %d/%d", typeShort(d->type), gordoFed[g], d->need);
                noteText = msg;  noteTimer = 150;  hudDirty = 1;
            }
        }
    }
}

/* Una plataforma de teletransporte: piedra hexagonal, centro que brilla y un cristal que gira encima */
static void drawTpPad(f32 x, f32 z, int type, int on)
{
    static const v16 HX[6] = { 0, 3547, 3547, 0, -3547, -3547 }, HZ[6] = { 4096, 2048, -2048, -4096, -2048, 2048 };
    const int *c = slimeCol[type];
    const v16 R = floattov16(1.15), Ri = floattov16(0.72), H = floattov16(0.18), B = floattov16(-0.3);
    int k, savedLight = lightK;
    f32 gy = terrainY(x, z);
    if (culled(x, z, 2)) return;
    fogFor(x, z);
    glPushMatrix();
    glTranslatef32(x, gy, z);
    glBegin(GL_QUADS);
    for (k = 0; k < 6; k++) {                                    /* el costado */
        int k2 = (k + 1) % 6;
        setColor(13 - (k & 1) * 2, 13 - (k & 1) * 2, 15 - (k & 1) * 2);
        glVertex3v16((v16)((HX[k] * R) >> 12), H, (v16)((HZ[k] * R) >> 12));
        glVertex3v16((v16)((HX[k2] * R) >> 12), H, (v16)((HZ[k2] * R) >> 12));
        glVertex3v16((v16)((HX[k2] * R) >> 12), B, (v16)((HZ[k2] * R) >> 12));
        glVertex3v16((v16)((HX[k] * R) >> 12), B, (v16)((HZ[k] * R) >> 12));
    }
    for (k = 0; k < 6; k++) {                                    /* el borde de arriba (anillo) */
        int k2 = (k + 1) % 6;
        setColor(18, 18, 20);
        glVertex3v16((v16)((HX[k] * R) >> 12), H, (v16)((HZ[k] * R) >> 12));
        glVertex3v16((v16)((HX[k2] * R) >> 12), H, (v16)((HZ[k2] * R) >> 12));
        glVertex3v16((v16)((HX[k2] * Ri) >> 12), H, (v16)((HZ[k2] * Ri) >> 12));
        glVertex3v16((v16)((HX[k] * Ri) >> 12), H, (v16)((HZ[k] * Ri) >> 12));
    }
    glEnd();
    if (on) lightK = 32;                                          /* encendida: brilla aunque sea de noche */
    glBegin(GL_TRIANGLES);
    for (k = 0; k < 6; k++) {                                    /* el centro: del color del Gordo (o gris si esta apagada) */
        int k2 = (k + 1) % 6, w = on ? sinLerp((tick * 500 + k * 2000) & 0x7FFF) >> 10 : 0;
        if (on) setColor(clampi(c[0] + w, 0, 31), clampi(c[1] + w, 0, 31), clampi(c[2] + w, 0, 31));
        else setColor(8, 8, 9);
        glVertex3v16(0, H + 40, 0);
        glVertex3v16((v16)((HX[k] * Ri) >> 12), H + 40, (v16)((HZ[k] * Ri) >> 12));
        glVertex3v16((v16)((HX[k2] * Ri) >> 12), H + 40, (v16)((HZ[k2] * Ri) >> 12));
    }
    glEnd();
    if (on) {                                                     /* el cristal flotando y girando */
        glTranslatef32(0, floattof32(1.1) + (sinLerp((tick * 300) & 0x7FFF) >> 3), 0);
        glRotateYi((tick * 180) & 0x7FFF);
        glScalef32(floattof32(1.4), floattof32(1.4), floattof32(1.4));
        drawPlort(c[0], c[1], c[2]);
    }
    glPopMatrix(1);
    lightK = savedLight;
}

static void drawGordos(void)
{
    int g;
    for (g = 0; g < NUM_GORDOS; g++) {
        const GordoDef *d = &gordoDef[g];
        f32 x = I2F(d->x), z = I2F(d->z), sc, sx, sy, dx, dz, dd;
        int yaw = 0, w;
        drawTpPad(I2F(d->padX), I2F(d->padZ), d->type, (gordoDone >> g) & 1);   /* la del rancho */
        if ((gordoDone >> g) & 1) { drawTpPad(x, z, d->type, 1);  continue; }  /* ya revento: su plataforma */
        if (culled(x, z, 4)) continue;
        fogFor(x, z);
        sc = gordoScale(g);
        w = sinLerp((tick * 260 + g * 5000) & 0x7FFF);                      /* respira despacio */
        sy = mulf32(sc, 4096 + (w >> 5));  sx = mulf32(sc, 4096 - (w >> 6));
        if (gordoEatT[g] > 0) { int k = gordoEatT[g]; sy = mulf32(sy, 4096 - (k & 7) * 60); sx = mulf32(sx, 4096 + (k & 7) * 40); }   /* mastica */
        {                                                                   /* v86: mas lleno, mas tiembla */
            int fill = gordoFed[g] * 100 / d->need;
            if (fill > 50 && gordoBurstT[g] <= 0) {
                int j = (fill - 50) * 5;
                x += ((tick >> 1) & 1) ? j : -j;
                sx = mulf32(sx, 4096 + (((tick >> 2) & 1) ? j : -j) / 2);
                if ((tick % 40) == 0 && fill > 75) fxBurst(x, terrainY(x, z) + floattof32(2.5), z, 2, slimeCol[d->type][0], slimeCol[d->type][1], slimeCol[d->type][2], 0, floattof32(0.06));
            }
        }
        if (gordoBurstT[g] > 0) {                                           /* tiembla y se hincha */
            int k = 75 - gordoBurstT[g];
            sx = mulf32(sx, 4096 + k * 20 + ((tick & 2) ? 150 : -150));  sy = mulf32(sy, 4096 + k * 14);
        }
        dx = gpx - x;  dz = gpz - z;  dd = sqrtf32(mulf32(dx, dx) + mulf32(dz, dz));
        if (dd > 0) yaw = angleFromDir(divf32(dx, dd), divf32(dz, dd)) & 0x7FFF;   /* siempre te mira */
        slimeLowDetail = LOD_FULL;
        slimeMood = gordoBurstT[g] > 0 ? MOOD_SCARED : gordoEatT[g] > 0 ? MOOD_EAT :
                    gordoFed[g] * 2 < d->need ? MOOD_HUNGRY : MOOD_HAPPY;
        slimeBlink = ((tick + g * 77) % 233) < 7;
        drawShadow(x, z, (v16)mulf32(sx, floattof32(1.0)));
        glPushMatrix();
        glTranslatef32(x, terrainY(x, z) + SHADOW_LIFT, z);
        glRotateYi(yaw);
        glScalef32(sx, sy, sx);
        drawSlimeModel(d->type, tick * 150 + g * 999);
        glPopMatrix(1);
        slimeMood = MOOD_HAPPY;  slimeBlink = 0;
    }
}

/* Pisas una plataforma: si esta encendida te lleva a la otra punta. Devuelve 1 si te movio. */
static int gordoTeleport(f32 *px, f32 *pz, f32 *py, f32 *pvy)
{
    int g, end, now = -1;
    for (g = 0; g < NUM_GORDOS && now < 0; g++)
        for (end = 0; end < 2; end++) {
            f32 x = I2F(end ? gordoDef[g].padX : gordoDef[g].x), z = I2F(end ? gordoDef[g].padZ : gordoDef[g].z);
            f32 dx = *px - x, dz = *pz - z;
            if (end == 0 && !((gordoDone >> g) & 1)) continue;   /* el Gordo sigue ahi */
            if (abs(dx) < TP_R && abs(dz) < TP_R && mulf32(dx, dx) + mulf32(dz, dz) < mulf32(TP_R, TP_R)) { now = g * 2 + end;  break; }
        }
    if (now == tpNear) return 0;                                  /* sigues parado en la misma: nada */
    tpNear = now;
    if (now < 0) return 0;
    g = now >> 1;  end = now & 1;
    if (!((gordoDone >> g) & 1)) {                                /* la del rancho, apagada: la pista */
        static char msg[44];
        snprintf(msg, sizeof msg, "Apagada. Llena al Gordo %s", typeShort(gordoDef[g].type));
        noteText = msg;  noteTimer = 240;  hudDirty = 1;
        SFX_ERROR();
        return 0;
    }
    {
        int k;
        sfxPlay(DutyCycle_50, 300, 1800, 22, 90, 0, 64);
        for (k = 0; k <= 12; k++) { setBrightness(3, k * 16 / 12); swiWaitForVBlank(); }   /* destello blanco */
        *px = I2F(end ? gordoDef[g].x : gordoDef[g].padX);
        *pz = I2F(end ? gordoDef[g].z : gordoDef[g].padZ);
        *py = terrainY(*px, *pz);  *pvy = 0;
        tpNear = now ^ 1;                                         /* llegas parado en la otra: no te regresa */
        chunkCX = *px >> CHUNK_SHIFT;  chunkCZ = *pz >> CHUNK_SHIFT;
        gpx = *px;  gpz = *pz;
        rebuildChunks(chunkCX, chunkCZ);
        noteText = end ? zoneName[gordoDef[g].zone] : "Rancho";  noteTimer = 180;  hudDirty = 1;
        for (k = 12; k >= 0; k--) { setBrightness(3, k * 16 / 12); swiWaitForVBlank(); }
    }
    return 1;
}

/* v64: abrir una capsula al acercarte */
static int capsCount(void) { int c, n = 0; for (c = 0; c < NUM_CAPS; c++) n += (capsOpen >> c) & 1; return n; }
static void capsUpdate(f32 px, f32 pz)
{
    int c;
    if (capPopT > 0) capPopT--;
    for (c = 0; c < NUM_CAPS; c++) {
        const CapDef *d = &capDef[c];
        f32 x = I2F(d->x), z = I2F(d->z), dx = px - x, dz = pz - z;
        if ((capsOpen >> c) & 1) continue;
        if (abs(dx) > CAP_OPEN_R || abs(dz) > CAP_OPEN_R || mulf32(dx, dx) + mulf32(dz, dz) > mulf32(CAP_OPEN_R, CAP_OPEN_R)) continue;
        capsOpen |= 1 << c;
        capPop = c;  capPopT = 40;
        money += d->money;
        {
            int k;
            for (k = 0; k < d->nres; k++) {                     /* los recursos saltan de adentro */
                int a = (k * 0x8000 / d->nres + (rand() & 0x7FF)) & 0x7FFF;
                spawnItem(ITEM_RES0 + d->res, x + sinLerp(a) / 3, floattof32(1.0), z + cosLerp(a) / 3,
                          mulf32(sinLerp(a), floattof32(0.06)), floattof32(0.14), mulf32(cosLerp(a), floattof32(0.06)));
            }
        }
        {
            static char msg[40];
            snprintf(msg, sizeof msg, "Capsula %d/%d: $%d+nota", capsCount(), NUM_CAPS, d->money);
            pediaUnlock(PE_NOTE0 + c, 0);                              /* v65: la nota de Lupe va a la Slimepedia */
            noteText = msg;  noteTimer = 240;  hudDirty = 1;
        }
        if (!sndPlayF(SN_VENDER2, 120, 64, 15000)) SFX_BUY();
        sndAtF(SN_PLORT, x, z, 110, 20, 19000);
    }
}

/* Capsula: un huevo de metal con franjas doradas; al abrirse la tapa sale volando y queda vacia */
static void drawCapsule(int c)
{
    static const v16 HX[6] = { 0, 3547, 3547, 0, -3547, -3547 }, HZ[6] = { 4096, 2048, -2048, -4096, -2048, 2048 };
    static const v16 RR[4] = { floattov16(0.30), floattov16(0.42), floattov16(0.42), floattov16(0.34) };
    static const v16 YY[4] = { floattov16(0.00), floattov16(0.22), floattov16(0.62), floattov16(0.80) };
    const CapDef *d = &capDef[c];
    f32 x = I2F(d->x), z = I2F(d->z);
    int k, b, open = (capsOpen >> c) & 1, savedLight = lightK;
    if (culled(x, z, 1)) return;
    fogFor(x, z);
    glPushMatrix();
    glTranslatef32(x, terrainY(x, z), z);
    glRotateYi((c * 3000) & 0x7FFF);
    glBegin(GL_QUADS);
    for (b = 0; b < 3; b++)
        for (k = 0; k < 6; k++) {
            int k2 = (k + 1) % 6, sh = (k & 1) ? 80 : 100;
            if (b == 1) setColor(SH(28, sh), SH(22, sh), SH(6, sh));            /* franja dorada */
            else        setColor(SH(21, sh), SH(24, sh), SH(27, sh));           /* metal claro */
            glVertex3v16((v16)((HX[k] * RR[b]) >> 12), YY[b], (v16)((HZ[k] * RR[b]) >> 12));
            glVertex3v16((v16)((HX[k2] * RR[b]) >> 12), YY[b], (v16)((HZ[k2] * RR[b]) >> 12));
            glVertex3v16((v16)((HX[k2] * RR[b + 1]) >> 12), YY[b + 1], (v16)((HZ[k2] * RR[b + 1]) >> 12));
            glVertex3v16((v16)((HX[k] * RR[b + 1]) >> 12), YY[b + 1], (v16)((HZ[k] * RR[b + 1]) >> 12));
        }
    glEnd();
    glBegin(GL_TRIANGLES);
    if (open) {                                                     /* abierta: se ve el hueco oscuro */
        setColor(4, 4, 6);
        for (k = 0; k < 6; k++) {
            int k2 = (k + 1) % 6;
            glVertex3v16(0, YY[3] - 200, 0);
            glVertex3v16((v16)((HX[k] * RR[3]) >> 12), YY[3], (v16)((HZ[k] * RR[3]) >> 12));
            glVertex3v16((v16)((HX[k2] * RR[3]) >> 12), YY[3], (v16)((HZ[k2] * RR[3]) >> 12));
        }
    } else {                                                        /* cerrada: tapa en punta que brilla */
        int w = sinLerp((tick * 400 + c * 3000) & 0x7FFF) >> 9;
        lightK = 32;
        for (k = 0; k < 6; k++) {
            int k2 = (k + 1) % 6;
            setColor(clampi(26 + w, 0, 31), clampi(20 + w, 0, 31), clampi(4 + w, 0, 31));
            glVertex3v16(0, floattov16(1.05), 0);
            glVertex3v16((v16)((HX[k] * RR[3]) >> 12), YY[3], (v16)((HZ[k] * RR[3]) >> 12));
            glVertex3v16((v16)((HX[k2] * RR[3]) >> 12), YY[3], (v16)((HZ[k2] * RR[3]) >> 12));
        }
    }
    glEnd();
    lightK = savedLight;
    if (open && capPop == c && capPopT > 0) {                       /* la tapa sale volando y gira */
        int t = 40 - capPopT;
        glTranslatef32(0, floattof32(0.8) + t * 300 - t * t * 9, 0);
        glRotateZi((t * 900) & 0x7FFF);
        glBegin(GL_TRIANGLES);
        setColor(28, 22, 6);
        for (k = 0; k < 6; k++) {
            int k2 = (k + 1) % 6;
            glVertex3v16(0, floattov16(0.25), 0);
            glVertex3v16((v16)((HX[k] * RR[3]) >> 12), 0, (v16)((HZ[k] * RR[3]) >> 12));
            glVertex3v16((v16)((HX[k2] * RR[3]) >> 12), 0, (v16)((HZ[k2] * RR[3]) >> 12));
        }
        glEnd();
    }
    glPopMatrix(1);
}

/* v64: tocar a un Lava quema un poquito */
static void lavaTouch(f32 px, f32 py, f32 pz)
{
    int i;
    if (lavaCool > 0) { lavaCool--;  return; }
    for (i = 0; i < MAX_SLIMES; i++) {
        const Slime *s = &slimes[i];
        f32 dx, dz, r;
        if (!s->active || s->sucked || i == heldLargo || IS_AMAL(s->type) || !hasPart(s->type, 3)) continue;
        r = slimeRad(s->type) + PLAYER_R + floattof32(0.1);
        dx = s->x - px;  dz = s->z - pz;
        if (abs(dx) > r || abs(dz) > r || mulf32(dx, dx) + mulf32(dz, dz) > mulf32(r, r)) continue;
        if (abs(terrainY(s->x, s->z) + s->y - py) > floattof32(1.3)) continue;
        playerHurt(4, s->x, s->z, "Auch! El Lava quema");
        lavaCool = 90;
        return;
    }
}

/* Aviso al acercarte a un Gordo (una vez por visita) */
static void gordoHint(f32 px, f32 pz)
{
    int g, nr = -1;
    for (g = 0; g < NUM_GORDOS; g++) {
        f32 dx = px - I2F(gordoDef[g].x), dz = pz - I2F(gordoDef[g].z);
        if (!((gordoDone >> g) & 1) && abs(dx) < I2F(9) && abs(dz) < I2F(9)) nr = g;
    }
    if (nr != gordoNear) {
        gordoNear = nr;
        if (nr >= 0) {
            static char msg[44];
            snprintf(msg, sizeof msg, "Gordo %s! Dale %s %d/%d", typeShort(gordoDef[nr].type), gordoDef[nr].what, gordoFed[nr], gordoDef[nr].need);
            noteText = msg;  noteTimer = 240;  hudDirty = 1;
        }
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
    glVertex3v16(0, ym, w);   glVertex3v16(w, ym, 0);   glVertex3v16(0, yt, 0);    /* v80: hacia afuera */
    glVertex3v16(-w, ym, 0);  glVertex3v16(0, ym, w);   glVertex3v16(0, yt, 0);
    setColor(SH(r, 80), SH(g, 80), SH(b, 80));
    glVertex3v16(0, ym, -w);  glVertex3v16(-w, ym, 0);  glVertex3v16(0, yt, 0);
    glVertex3v16(w, ym, 0);   glVertex3v16(0, ym, -w);  glVertex3v16(0, yt, 0);
    setColor(SH(r, 65), SH(g, 65), SH(b, 65));
    glVertex3v16(0, yb, 0);   glVertex3v16(w, ym, 0);   glVertex3v16(0, ym, w);
    glVertex3v16(0, yb, 0);   glVertex3v16(0, ym, w);   glVertex3v16(-w, ym, 0);
    setColor(SH(r, 50), SH(g, 50), SH(b, 50));
    glVertex3v16(0, yb, 0);   glVertex3v16(-w, ym, 0);  glVertex3v16(0, ym, -w);
    glVertex3v16(0, yb, 0);   glVertex3v16(0, ym, -w);  glVertex3v16(w, ym, 0);
    glEnd();
}

static void drawBayaShape(int food)
{
    /* fruta: cubito del color de su fruta con una hojita (la Luna es mas grande y clara) */
    const unsigned char *c = foodCol[food];
    v16 w = floattov16(0.15), hh = floattov16(0.28);
    if (food == F_NARANJA) { w = floattov16(0.2); hh = floattov16(0.22); }
    if (food == F_LUNA)    { w = floattov16(0.18); hh = floattov16(0.32); }
    drawBox(w, hh, w, c[0], c[1], c[2]);
    glPushMatrix();
    glTranslatef32(0, hh, 0);
    drawBox(floattov16(0.05), floattov16(0.08), floattov16(0.05), 6, 22, 6);
    glPopMatrix(1);
}
static void drawVegShape(int food)
{
    const unsigned char *c = foodCol[food];
    if (food == F_CALABAZA) {                    /* ancha y baja */
        drawBox(floattov16(0.24), floattov16(0.26), floattov16(0.24), c[0], c[1], c[2]);
        glPushMatrix();
        glTranslatef32(0, floattof32(0.26), 0);
        drawBox(floattov16(0.04), floattov16(0.09), floattov16(0.04), 6, 14, 4);
        glPopMatrix(1);
    } else if (food == F_PEPINO) {               /* larga y verde */
        drawBox(floattov16(0.08), floattov16(0.55), floattov16(0.08), c[0], c[1], c[2]);
    } else {                                     /* raiz: barra morada con hojas */
        drawBox(floattov16(0.09), floattov16(0.50), floattov16(0.09), c[0], c[1], c[2]);
        glPushMatrix();
        glTranslatef32(0, floattof32(0.50), 0);
        drawBox(floattov16(0.13), floattov16(0.12), floattov16(0.13), 6, 22, 6);
        glPopMatrix(1);
    }
}
/* ------------------------------------------------------------------ */
/* v42: modelos de Emi (gallina, gallo y mercado de plorts), pasados con herramientas/obj2ds_mundo.py */
/* ------------------------------------------------------------------ */
/* gallina: 38 cuadros + 24 triangulos, 104 vertices (hecho con obj2ds_mundo.py) */
#define GALLINA_NV 104
#define GALLINA_NQ 38
#define GALLINA_NT 24
#define GALLINA_POLYS 62
#define GALLINA_VERTS 224
#define GALLINA_QHI 38
#define GALLINA_THI 24
static const v16 gallina_V[104][3] = {{-231,457,-616},{-557,457,-289},{-557,457,173},{-231,457,499},{231,457,499},{557,457,173},{557,457,-289},{231,457,-616},{-450,1430,-1175},{-1088,1430,-532},{-1088,1430,376},{-450,1430,1019},{450,1430,1019},{1088,1430,376},{1088,1430,-532},{450,1430,-1175},{-290,2189,-778},{-701,2189,-356},{-701,2189,239},{-290,2189,661},{290,2189,661},{701,2189,239},{701,2189,-356},{290,2189,-778},{0,2442,-58},{584,895,866},{-584,895,866},{-535,2063,769},{535,2063,769},{0,2355,1712},{0,1430,1596},{1168,1605,-691},{1207,1547,136},{1051,827,331},{1090,963,-594},{-1168,1605,-691},{-1207,1547,136},{-1051,827,331},{-1090,963,-594},{292,1995,-720},{-292,1995,-720},{-292,1995,-1382},{292,1995,-1382},{248,2384,-770},{-248,2384,-770},{-248,2384,-1332},{248,2384,-1332},{0,2540,-1031},{165,992,-1352},{-165,992,-1352},{-234,1771,-1284},{234,1771,-1284},{195,1090,-1177},{-195,1090,-1177},{-195,1090,-1469},{195,1090,-1469},{0,535,-1401},{114,1440,-1282},{232,1668,-1225},{469,1668,-1110},{587,1440,-1053},{469,1213,-1110},{232,1213,-1225},{249,1440,-1249},{416,1625,-1168},{582,1440,-1088},{416,1255,-1168},{407,1479,-1194},{354,1479,-1220},{380,1537,-1207},{-587,1440,-1053},{-469,1668,-1110},{-232,1668,-1225},{-114,1440,-1282},{-232,1213,-1225},{-469,1213,-1110},{-582,1440,-1088},{-416,1625,-1168},{-249,1440,-1249},{-416,1255,-1168},{-442,1479,-1178},{-494,1479,-1152},{-468,1537,-1165},{263,1022,-1226},{-263,1022,-1226},{-263,1411,-1226},{263,1411,-1226},{0,1187,-1712},{428,0,39},{175,0,39},{214,652,39},{389,652,39},{302,0,185},{302,0,-253},{302,652,-39},{302,652,117},{-175,0,39},{-428,0,39},{-389,652,39},{-214,652,39},{-302,0,185},{-302,0,-253},{-302,652,-39},{-302,652,117}};
static const u8 gallina_Q[38][4] = {{3,2,1,0},{0,7,4,3},{7,6,5,4},{0,1,9,8},{1,2,10,9},{2,3,11,10},{3,4,12,11},{4,5,13,12},{5,6,14,13},{6,7,15,14},{7,0,8,15},{8,9,17,16},{9,10,18,17},{10,11,19,18},{11,12,20,19},{12,13,21,20},{13,14,22,21},{14,15,23,22},{15,8,16,23},{27,26,30,29},{25,28,29,30},{34,33,32,31},{35,36,37,38},{39,40,44,43},{40,41,45,44},{41,42,46,45},{42,39,43,46},{48,49,50,51},{57,58,59,60},{60,61,62,57},{63,64,65,66},{70,71,72,73},{73,74,75,70},{76,77,78,79},{88,89,90,91},{92,93,94,95},{96,97,98,99},{100,101,102,103}};
static const u8 gallina_QC[38][3] = {{13,12,11},{13,12,11},{13,12,11},{17,16,14},{17,16,14},{14,13,12},{13,12,11},{13,12,11},{13,12,11},{17,16,14},{17,16,14},{21,20,18},{25,23,21},{26,25,22},{24,23,21},{20,19,17},{17,16,14},{17,16,14},{17,16,15},{18,17,15},{13,12,11},{18,17,15},{13,12,11},{15,4,4},{15,4,4},{18,4,5},{18,4,5},{15,4,4},{19,19,19},{19,19,19},{2,3,4},{19,19,19},{19,19,19},{2,3,4},{18,11,6},{18,11,6},{18,11,6},{18,11,6}};
static const u8 gallina_T[24][3] = {{16,17,24},{17,18,24},{18,19,24},{19,20,24},{20,21,24},{21,22,24},{22,23,24},{23,16,24},{28,27,29},{26,25,30},{43,44,47},{44,45,47},{45,46,47},{46,43,47},{53,52,56},{54,53,56},{55,54,56},{52,55,56},{67,68,69},{80,81,82},{83,84,87},{84,85,87},{85,86,87},{86,83,87}};
static const u8 gallina_TC[24][3] = {{25,24,21},{26,25,22},{27,25,23},{26,25,22},{24,23,21},{23,22,20},{23,21,19},{23,22,20},{23,22,20},{13,12,11},{15,4,4},{15,4,4},{15,4,4},{15,4,4},{15,4,4},{15,4,4},{20,5,6},{21,5,6},{19,19,19},{19,19,19},{18,11,6},{20,13,7},{24,15,8},{18,11,6}};
/* gallo: 40 cuadros + 22 triangulos, 105 vertices (hecho con obj2ds_mundo.py) */
#define GALLO_NV 105
#define GALLO_NQ 40
#define GALLO_NT 22
#define GALLO_POLYS 62
#define GALLO_VERTS 226
#define GALLO_QHI 40
#define GALLO_THI 22
static const v16 gallo_V[105][3] = {{-227,451,-607},{-549,451,-285},{-549,451,170},{-227,451,492},{227,451,492},{549,451,170},{549,451,-285},{227,451,-607},{-444,1409,-1157},{-1072,1409,-524},{-1072,1409,371},{-444,1409,1004},{444,1409,1004},{1072,1409,371},{1072,1409,-524},{444,1409,-1157},{-286,2157,-766},{-691,2157,-351},{-691,2157,236},{-286,2157,651},{286,2157,651},{691,2157,236},{691,2157,-351},{286,2157,-766},{0,2406,-58},{575,882,853},{-575,882,853},{-527,2032,757},{527,2032,757},{0,2512,1687},{0,1409,1572},{1150,1582,-681},{1189,1524,134},{1035,815,326},{1074,949,-585},{-1150,1582,-681},{-1189,1524,134},{-1035,815,326},{-1074,949,-585},{125,1821,-614},{-125,1821,-614},{-125,1821,-1380},{125,1821,-1380},{93,2435,-709},{-93,2435,-709},{-93,2435,-1285},{93,2435,-1285},{0,2703,-939},{0,2560,-633},{163,978,-1333},{-163,978,-1333},{-230,1745,-1265},{230,1745,-1265},{192,1074,-1160},{-192,1074,-1160},{-192,1074,-1448},{192,1074,-1448},{0,431,-1380},{112,1419,-1263},{229,1643,-1207},{462,1643,-1094},{578,1419,-1038},{462,1195,-1094},{229,1195,-1207},{245,1419,-1231},{409,1601,-1151},{573,1419,-1072},{409,1237,-1151},{401,1457,-1177},{349,1457,-1202},{375,1515,-1189},{-578,1419,-1038},{-462,1643,-1094},{-229,1643,-1207},{-112,1419,-1263},{-229,1195,-1207},{-462,1195,-1094},{-573,1419,-1072},{-409,1601,-1151},{-245,1419,-1231},{-409,1237,-1151},{-435,1457,-1160},{-487,1457,-1135},{-461,1515,-1148},{259,1007,-1208},{-259,1007,-1208},{-259,1390,-1208},{259,1390,-1208},{0,1170,-1687},{422,0,38},{173,0,38},{211,642,38},{383,642,38},{297,0,182},{297,0,-249},{297,642,-38},{297,642,115},{-173,0,38},{-422,0,38},{-383,642,38},{-211,642,38},{-297,0,182},{-297,0,-249},{-297,642,-38},{-297,642,115}};
static const u8 gallo_Q[40][4] = {{3,2,1,0},{0,7,4,3},{7,6,5,4},{0,1,9,8},{1,2,10,9},{2,3,11,10},{3,4,12,11},{4,5,13,12},{5,6,14,13},{6,7,15,14},{7,0,8,15},{8,9,17,16},{9,10,18,17},{10,11,19,18},{11,12,20,19},{12,13,21,20},{13,14,22,21},{14,15,23,22},{15,8,16,23},{27,26,30,29},{25,28,29,30},{34,33,32,31},{35,36,37,38},{39,40,44,43},{40,41,45,44},{41,42,46,45},{42,39,43,46},{44,45,47,48},{46,43,48,47},{49,50,51,52},{58,59,60,61},{61,62,63,58},{64,65,66,67},{71,72,73,74},{74,75,76,71},{77,78,79,80},{89,90,91,92},{93,94,95,96},{97,98,99,100},{101,102,103,104}};
static const u8 gallo_QC[40][3] = {{4,5,6},{4,5,6},{4,5,6},{9,5,3},{2,3,4},{2,3,4},{2,3,4},{2,3,4},{2,3,4},{2,3,4},{9,5,3},{11,6,3},{13,7,4},{3,4,6},{3,4,6},{3,3,5},{2,3,4},{9,5,3},{9,5,3},{6,7,9},{4,5,6},{6,7,9},{4,5,6},{15,4,4},{15,4,4},{18,4,5},{19,5,5},{15,4,4},{15,4,4},{15,4,4},{19,19,19},{19,19,19},{2,3,4},{19,19,19},{19,19,19},{2,3,4},{18,11,6},{18,11,6},{18,11,6},{18,11,6}};
static const u8 gallo_T[22][3] = {{16,17,24},{17,18,24},{18,19,24},{19,20,24},{20,21,24},{21,22,24},{22,23,24},{23,16,24},{28,27,29},{26,25,30},{43,44,48},{45,46,47},{54,53,57},{55,54,57},{56,55,57},{53,56,57},{68,69,70},{81,82,83},{84,85,88},{85,86,88},{86,87,88},{87,84,88}};
static const u8 gallo_TC[22][3] = {{13,7,4},{3,4,6},{3,4,6},{3,4,6},{3,4,6},{3,4,5},{3,3,5},{12,7,4},{3,3,5},{4,5,6},{16,4,4},{15,4,4},{15,4,4},{15,4,4},{20,5,5},{21,5,6},{19,19,19},{19,19,19},{18,11,6},{20,13,7},{24,15,8},{18,11,6}};
/* v55: casa de cupula arreglada por Emi (modelos/casa/casa_cupula_v2.obj, colores de la casa aprobada).
 * Ventanas = material resaltado (Vidrio); puerta = material con textura de madera (QTX/TTX .. QHI/THI) */
/* casa: 108 cuadros + 48 triangulos, 200 vertices (hecho con obj2ds_mundo.py) */
#define CASA_NV 200
#define CASA_NQ 108
#define CASA_NT 48
#define CASA_POLYS 156
#define CASA_VERTS 576
#define CASA_QHI 107
#define CASA_THI 24
#define CASA_QTX 106
#define CASA_TTX 20
static const t16 casa_QUV[1][4][2] = {{{-451,-1311},{451,-1311},{451,-246},{-451,-246}}};
static const t16 casa_TUV[4][3][2] = {{{319,-1597},{451,-1311},{0,-1311}},{{0,-1716},{319,-1597},{0,-1311}},{{-319,-1597},{0,-1716},{0,-1311}},{{-451,-1311},{-319,-1597},{0,-1311}}};
/* v85: la puerta (z -24696 -> -24860) y su ventanita (-24772 -> -25060) mas separadas del frente (-24576): de lejos parpadeaban */
static const v16 casa_V[200][3] = {{0,0,-21299},{9241,0,-19190},{16653,0,-13280},{20765,0,-4740},{20765,0,4740},{16653,0,13280},{9241,0,19190},{0,0,21299},{-9241,0,19190},{-16653,0,13280},{-20765,0,4740},{-20765,0,-4740},{-16653,0,-13280},{-9241,0,-19190},{0,1966,-21299},{9241,1966,-19190},{16653,1966,-13280},{20765,1966,-4740},{20765,1966,4740},{16653,1966,13280},{9241,1966,19190},{0,1966,21299},{-9241,1966,19190},{-16653,1966,13280},{-20765,1966,4740},{-20765,1966,-4740},{-16653,1966,-13280},{-9241,1966,-19190},{4593,1966,-19168},{12871,1966,-15371},{18600,1966,-8531},{20644,1966,0},{18600,1966,8531},{12871,1966,15371},{4593,1966,19168},{-4593,1966,19168},{-12871,1966,15371},{-18600,1966,8531},{-20644,1966,0},{-18600,1966,-8531},{-12871,1966,-15371},{-4593,1966,-19168},{2434,18639,-10157},{6821,18639,-8145},{9856,18639,-4521},{10939,18639,0},{9856,18639,4521},{6821,18639,8145},{2434,18639,10157},{-2434,18639,10157},{-6821,18639,8145},{-9856,18639,4521},{-10939,18639,0},{-9856,18639,-4521},{-6821,18639,-8145},{-2434,18639,-10157},{955,21197,-3985},{2676,21197,-3196},{3867,21197,-1773},{4292,21197,0},{3867,21197,1773},{2676,21197,3196},{955,21197,3985},{-955,21197,3985},{-2676,21197,3196},{-3867,21197,1773},{-4292,21197,0},{-3867,21197,-1773},{-2676,21197,-3196},{-955,21197,-3985},{0,21627,0},{-11783,9520,-13663},{-12862,10917,-11719},{-14864,10989,-9307},{-16616,9695,-7841},{-17092,7793,-8179},{-16013,6397,-10124},{-14011,6324,-12535},{-12259,7619,-14001},{16616,9695,-7841},{14864,10989,-9307},{12862,10917,-11719},{11783,9520,-13663},{12259,7619,-14001},{14011,6324,-12535},{16013,6397,-10124},{17092,7793,-8179},{11741,9550,13623},{12835,10917,11667},{14826,10942,9245},{16548,9610,7778},{16992,7702,8124},{15899,6335,10080},{13907,6309,12501},{12184,7641,13969},{-16548,9610,7778},{-14826,10942,9245},{-12835,10917,11667},{-11741,9550,13623},{-12184,7641,13969},{-13907,6309,12501},{-15899,6335,10080},{-16992,7702,8124},{-6881,1966,-15401},{6881,1966,-24576},{6881,1966,-15401},{-6881,12124,-9324},{-5959,14432,-24576},{-5959,14432,-9324},{-3441,16825,-24576},{-3441,16825,-9324},{0,17701,-24576},{0,17701,-9324},{3441,16825,-24576},{3441,16825,-9324},{5959,14432,-24576},{5959,14432,-9324},{6881,12124,-9324},{-6881,1966,-24576},{6881,12124,-24576},{-6881,12124,-24576},{0,12124,-24576},{-3604,1966,-24860},{3604,1966,-24860},{3604,10486,-24860},{0,10486,-24860},{2549,12780,-24860},{0,13730,-24860},{-2549,12780,-24860},{-3604,10486,-24860},{-1114,8192,-25060},{1114,8192,-25060},{1114,10158,-25060},{-1114,10158,-25060},{-7864,0,-28723},{-7864,0,-17032},{-7864,1966,-27388},{-7864,1966,-17032},{7864,0,-28723},{7864,0,-17032},{7864,1966,-27388},{7864,1966,-17032},{8520,11675,6554},{8520,11675,10486},{8520,23593,6554},{8520,23593,10486},{12452,11675,6554},{12452,11675,10486},{12452,23593,6554},{12452,23593,10486},{7864,23593,5898},{7864,23593,11141},{7864,24904,5898},{7864,24904,11141},{13107,23593,5898},{13107,23593,11141},{13107,24904,5898},{13107,24904,11141},{0,1966,-18737},{8130,1966,-16882},{14650,1966,-11682},{18268,1966,-4170},{18268,1966,4170},{14650,1966,11682},{8130,1966,16882},{0,1966,18737},{-8130,1966,16882},{-14650,1966,11682},{-18268,1966,4170},{-18268,1966,-4170},{-14650,1966,-11682},{-8130,1966,-16882},{4104,9526,-17124},{3838,12175,-16014},{10754,12174,-12843},{11499,9526,-13732},{15540,12174,-7127},{16616,9526,-7621},{17248,12174,0},{18443,9526,0},{15540,12174,7127},{16616,9526,7621},{10754,12174,12843},{11499,9526,13732},{3838,12175,16014},{4104,9526,17124},{-3838,12175,16014},{-4104,9526,17124},{-10754,12174,12843},{-11499,9526,13732},{-15540,12174,7127},{-16616,9526,7621},{-17248,12174,0},{-18443,9526,0},{-15540,12174,-7127},{-16616,9526,-7621},{-10754,12174,-12843},{-11499,9526,-13732},{-3838,12175,-16014},{-4104,9526,-17124}};
static const u8 casa_Q[108][4] = {{14,15,1,0},{15,16,2,1},{16,17,3,2},{17,18,4,3},{18,19,5,4},{19,20,6,5},{20,21,7,6},{21,22,8,7},{22,23,9,8},{23,24,10,9},{24,25,11,10},{25,26,12,11},{26,27,13,12},{27,14,0,13},{135,137,136,134},{138,140,141,139},{137,141,140,136},{136,140,138,134},{143,145,144,142},{146,148,149,147},{144,148,146,142},{143,147,149,145},{19,18,162,163},{24,23,167,168},{17,16,160,161},{22,21,165,166},{27,26,170,171},{15,14,158,159},{20,19,163,164},{25,24,168,169},{18,17,161,162},{23,22,166,167},{14,27,171,158},{16,15,159,160},{21,20,164,165},{26,25,169,170},{43,44,176,174},{44,45,178,176},{45,46,180,178},{46,47,182,180},{47,48,184,182},{48,49,186,184},{49,50,188,186},{50,51,190,188},{51,52,192,190},{52,53,194,192},{53,54,196,194},{54,55,198,196},{175,177,30,29},{199,172,28,41},{177,179,31,30},{179,181,32,31},{181,183,33,32},{183,185,34,33},{185,187,35,34},{187,189,36,35},{189,191,37,36},{191,193,38,37},{193,195,39,38},{195,197,40,39},{197,199,41,40},{42,43,174,173},{56,57,43,42},{57,58,44,43},{58,59,45,44},{59,60,46,45},{60,61,47,46},{61,62,48,47},{62,63,49,48},{63,64,50,49},{64,65,51,50},{65,66,52,51},{66,67,53,52},{67,68,54,53},{68,69,55,54},{69,56,42,55},{103,106,120,118},{104,119,117,105},{106,108,107,120},{108,110,109,107},{110,112,111,109},{112,114,113,111},{114,116,115,113},{116,117,119,115},{120,119,104,118},{55,42,173,198},{172,175,29,28},{151,153,152,150},{154,156,157,155},{153,157,156,152},{152,156,154,150},{151,155,157,153},{173,174,175,172},{174,176,177,175},{176,178,179,177},{178,180,181,179},{180,182,183,181},{182,184,185,183},{184,186,187,185},{186,188,189,187},{188,190,191,189},{190,192,193,191},{192,194,195,193},{194,196,197,195},{196,198,199,197},{172,199,198,173},{129,124,123,122},{133,132,131,130}};
static const u8 casa_QC[108][3] = {{5,4,3},{5,4,3},{5,4,3},{5,4,3},{5,4,3},{5,4,3},{6,4,3},{6,5,4},{6,5,4},{6,5,4},{6,5,4},{5,4,3},{5,4,3},{5,4,3},{6,5,4},{5,4,3},{7,5,4},{5,4,3},{6,5,4},{5,4,3},{5,4,3},{6,5,4},{7,5,4},{7,5,4},{7,5,4},{7,5,4},{7,5,4},{7,5,4},{7,5,4},{7,5,4},{7,5,4},{7,5,4},{7,5,4},{7,5,4},{7,5,4},{7,5,4},{17,16,14},{17,16,14},{18,17,15},{20,19,17},{22,21,18},{23,22,20},{25,23,21},{25,24,21},{24,23,21},{23,22,19},{21,20,18},{19,18,16},{16,15,13},{16,15,13},{16,15,13},{16,15,13},{17,16,14},{19,18,16},{21,20,18},{23,21,19},{23,22,19},{22,21,19},{21,20,17},{18,17,15},{16,15,13},{17,16,14},{21,20,17},{20,19,17},{21,20,17},{21,20,18},{22,21,19},{23,22,20},{24,23,20},{25,23,21},{25,23,21},{25,23,21},{24,23,20},{23,22,19},{22,21,18},{21,20,18},{20,19,17},{16,15,13},{22,21,19},{24,23,20},{24,23,20},{22,21,18},{18,17,15},{16,15,13},{16,15,13},{18,17,15},{16,15,13},{6,12,20},{5,9,15},{7,14,23},{5,9,15},{6,12,19},{5,9,15},{5,9,15},{5,9,15},{5,9,15},{5,11,18},{6,12,20},{7,13,22},{7,14,23},{7,14,23},{7,14,23},{7,13,21},{6,12,19},{5,10,17},{5,9,15},{12,9,6},{4,6,8}};
static const u8 casa_T[48][3] = {{121,120,107},{121,107,109},{121,109,111},{121,111,113},{121,113,115},{121,115,119},{70,57,56},{70,58,57},{70,59,58},{70,60,59},{70,61,60},{70,62,61},{70,63,62},{70,64,63},{70,65,64},{70,66,65},{70,67,66},{70,68,67},{70,69,68},{70,56,69},{126,124,125},{127,126,125},{128,127,125},{129,128,125},{78,77,76},{78,76,75},{78,75,74},{78,74,73},{78,73,72},{78,72,71},{86,85,84},{86,84,83},{86,83,82},{86,82,81},{86,81,80},{86,80,79},{94,93,92},{94,92,91},{94,91,90},{94,90,89},{94,89,88},{94,88,87},{102,101,100},{102,100,99},{102,99,98},{102,98,97},{102,97,96},{102,96,95}};
static const u8 casa_TC[48][3] = {{16,15,13},{16,15,13},{16,15,13},{16,15,13},{16,15,13},{16,15,13},{7,14,22},{7,13,22},{7,14,22},{7,14,22},{7,14,23},{7,14,23},{7,14,23},{7,14,23},{7,14,23},{7,14,23},{7,14,23},{7,14,23},{7,14,23},{7,14,22},{12,9,6},{12,9,6},{12,9,6},{12,9,6},{4,7,9},{4,7,9},{4,7,9},{4,7,9},{4,7,9},{4,7,9},{4,6,8},{4,6,8},{4,6,8},{4,6,8},{4,6,8},{4,6,8},{4,6,9},{4,6,9},{4,6,9},{4,6,9},{4,6,9},{4,6,9},{5,8,12},{5,8,12},{5,8,12},{5,8,12},{5,8,12},{5,8,12}};

/* v79: mercado nuevo de Emi (mercado de plorts.obj, sin tapa de abajo), --escala 0.37 --girar -90 --resaltar Verde y los mismos --color que boq */
/* v84: la pantalla (x 1269 -> 1120) se separo mas del panel (x 1366): de lejos parpadeaba con el panel */
/* mercado: 148 cuadros + 32 triangulos, 187 vertices (hecho con obj2ds_mundo.py) */
#define MERCADO_NV 187
#define MERCADO_NQ 148
#define MERCADO_NT 32
#define MERCADO_POLYS 180
#define MERCADO_VERTS 688
#define MERCADO_QHI 124
#define MERCADO_THI 32
static const v16 mercado_V[187][3] = {{633,2337,1798},{650,196,1791},{-1750,2256,1848},{-1818,194,1791},{1413,194,0},{-2645,2175,0},{-2749,193,0},{1491,2231,0},{151,4722,1690},{-1422,4650,1845},{778,5373,0},{-1893,5769,0},{-1471,3416,842},{-1775,2993,0},{-1768,4807,0},{-1469,4373,847},{-1213,3590,403},{-1264,3413,0},{-1264,4350,0},{-1213,4170,404},{-591,2204,2344},{-2556,193,1037},{1356,2212,1032},{-477,194,2232},{1336,195,1037},{-2484,2210,1008},{-1805,4,1779},{-2246,3214,1251},{-650,4997,1913},{722,5203,1017},{-1848,5566,975},{-593,5872,0},{1383,4103,0},{547,3652,1754},{-1720,3625,1837},{766,5,1779},{-2738,0,0},{1379,0,0},{-1687,3130,519},{-1687,4713,519},{-1388,3882,985},{-2452,2576,0},{-2211,4637,1252},{-2384,4981,0},{-1248,3451,219},{-1151,3866,0},{-1248,4312,219},{-1192,3878,480},{-1435,4548,0},{-1289,4271,600},{-1290,3497,599},{-1435,3239,0},{-480,2,2216},{1301,4016,1035},{-593,5655,1203},{-570,3812,2239},{-2311,2721,722},{-2541,1,1035},{1304,2,1035},{-1388,4485,338},{-2202,3921,1447},{-2252,5146,722},{-1147,3866,275},{-1388,3296,338},{-1236,3879,705},{-1254,2255,2266},{-1163,194,2164},{-1110,4960,1897},{-1258,5819,0},{-1158,3,2150},{-1236,5610,1086},{-1270,3796,2208},{109,2269,2235},{156,195,2169},{-167,4916,1861},{93,5623,0},{143,3,2155},{64,5429,1110},{102,3789,2151},{-1998,5400,965},{-1853,5653,960},{-1857,5312,1192},{-1701,5559,1204},{633,2337,-1798},{650,196,-1791},{-1750,2256,-1848},{-1818,194,-1791},{151,4722,-1690},{-1422,4650,-1845},{-1471,3416,-842},{-1469,4373,-847},{-1213,3590,-403},{-1213,4170,-404},{-591,2204,-2344},{-2556,193,-1037},{1356,2212,-1032},{-477,194,-2232},{1336,195,-1037},{-2484,2210,-1008},{-1805,4,-1779},{-2246,3214,-1251},{-650,4997,-1913},{722,5203,-1017},{-1848,5566,-975},{547,3652,-1754},{-1720,3625,-1837},{766,5,-1779},{-1687,3130,-519},{-1687,4713,-519},{-1388,3882,-985},{-2211,4637,-1252},{-1248,3451,-219},{-1248,4312,-219},{-1192,3878,-480},{-1289,4271,-600},{-1290,3497,-599},{-480,2,-2216},{1301,4016,-1035},{-593,5655,-1203},{-570,3812,-2239},{-2311,2721,-722},{-2541,1,-1035},{1304,2,-1035},{-1388,4485,-338},{-2202,3921,-1447},{-2252,5146,-722},{-1147,3866,-275},{-1388,3296,-338},{-1236,3879,-705},{-1254,2255,-2266},{-1163,194,-2164},{-1110,4960,-1897},{-1158,3,-2150},{-1236,5610,-1086},{-1270,3796,-2208},{109,2269,-2235},{156,195,-2169},{-167,4916,-1861},{143,3,-2155},{64,5429,-1110},{102,3789,-2151},{-1998,5400,-965},{-1853,5653,-960},{-1857,5312,-1192},{-1701,5559,-1204},{1366,22,0},{1366,13052,0},{2749,22,0},{2749,13052,0},{1366,1548,0},{2749,1548,0},{2749,1548,6759},{1366,1548,6759},{1366,3302,0},{2749,3302,0},{2749,3302,6759},{1366,3302,6759},{1366,12483,6759},{1366,13052,6190},{2749,13052,6190},{2749,12483,6759},{1366,22,6567},{1366,213,6759},{2749,213,6759},{2749,22,6567},{1120,5265,0},{1120,11718,0},{1120,11718,5261},{1120,11375,5604},{1120,5265,5174},{1120,5695,5604},{2749,1548,-6759},{1366,1548,-6759},{2749,3302,-6759},{1366,3302,-6759},{1366,12483,-6759},{1366,13052,-6190},{2749,13052,-6190},{2749,12483,-6759},{1366,22,-6567},{1366,213,-6759},{2749,213,-6759},{2749,22,-6567},{1120,11718,-5261},{1120,11375,-5604},{1120,5265,-5174},{1120,5695,-5604}};
static const u8 mercado_Q[148][4] = {{73,23,52,76},{66,3,26,69},{53,32,10,29},{33,53,29,8},{74,77,54,28},{77,75,31,54},{70,68,11,30},{67,70,30,9},{5,25,56,41},{25,2,27,56},{3,21,57,26},{21,6,36,57},{4,24,58,37},{24,1,35,58},{2,34,60,27},{34,9,42,60},{9,30,61,42},{30,11,43,61},{28,54,70,67},{54,31,68,70},{23,66,69,52},{29,10,75,77},{8,29,77,74},{1,73,76,35},{136,138,116,96},{130,132,99,86},{117,102,10,32},{104,87,102,117},{137,101,118,139},{139,118,31,75},{133,103,11,68},{131,88,103,133},{5,41,120,98},{98,120,100,85},{86,99,121,94},{94,121,36,6},{4,37,122,97},{97,122,106,84},{85,100,124,105},{105,124,110,88},{88,110,125,103},{103,125,43,11},{101,131,133,118},{118,133,68,31},{96,116,132,130},{102,139,75,10},{87,137,139,102},{84,106,138,136},{20,65,66,23},{1,0,72,73},{24,22,0,1},{66,65,2,3},{0,22,53,33},{22,7,32,53},{65,20,55,71},{72,0,33,78},{78,33,8,74},{71,55,28,67},{56,27,12,38},{41,56,38,13},{59,48,18,46},{49,59,46,19},{60,42,15,40},{27,60,40,12},{61,43,14,39},{42,61,39,15},{63,50,16,44},{51,63,44,17},{64,49,19,47},{50,64,47,16},{34,71,67,9},{2,65,71,34},{7,22,24,4},{55,78,74,28},{20,72,78,55},{72,20,23,73},{93,96,130,129},{84,136,135,83},{97,84,83,95},{130,86,85,129},{83,104,117,95},{95,117,32,7},{129,134,119,93},{135,140,104,83},{140,137,87,104},{134,131,101,119},{120,107,89,100},{41,13,107,120},{123,112,18,48},{114,92,112,123},{124,109,90,110},{100,89,109,124},{125,108,14,43},{110,90,108,125},{127,111,91,115},{51,17,111,127},{128,113,92,114},{115,91,113,128},{105,88,131,134},{85,105,134,129},{7,4,97,95},{119,101,137,140},{93,119,140,135},{135,136,96,93},{2,25,21,3},{21,25,5,6},{85,86,94,98},{94,6,5,98},{155,160,157,156},{159,158,157,160},{159,148,146,158},{173,174,175,178},{177,178,175,176},{177,176,146,148},{161,164,163,162},{163,151,152,162},{179,180,181,182},{181,180,172,171},{152,156,153,149},{151,155,156,152},{150,154,155,151},{172,149,153,174},{171,172,174,173},{150,171,173,154},{15,39,59,49},{39,14,48,59},{17,44,62,45},{44,16,47,62},{62,47,19,46},{45,62,46,18},{13,38,63,51},{38,12,50,63},{12,40,64,50},{40,15,49,64},{81,82,80,79},{79,81,82,80},{90,114,123,108},{108,123,48,14},{17,45,126,111},{111,126,113,91},{126,112,92,113},{45,18,112,126},{13,51,127,107},{107,127,115,89},{89,115,128,109},{109,128,114,90},{143,141,142,144},{141,142,144,143}};
static const u8 mercado_QC[148][3] = {{18,17,15},{20,19,17},{16,15,13},{18,17,15},{22,21,19},{22,21,18},{24,23,20},{25,23,21},{23,22,19},{22,20,18},{21,20,18},{20,19,17},{16,15,13},{18,17,15},{21,20,18},{22,21,19},{23,22,20},{24,22,20},{24,23,21},{24,23,20},{19,18,16},{22,21,18},{22,21,18},{16,15,13},{16,15,13},{16,15,13},{16,15,13},{16,15,13},{18,17,15},{21,19,17},{23,21,19},{18,17,16},{22,21,19},{22,21,19},{16,15,13},{19,17,16},{16,15,13},{16,15,13},{16,15,14},{16,16,14},{20,19,17},{24,23,20},{19,18,16},{23,22,19},{16,15,13},{21,19,17},{16,15,13},{16,15,13},{6,4,4},{5,3,3},{5,3,3},{6,4,4},{5,3,3},{5,3,3},{6,4,4},{5,3,3},{5,4,4},{7,5,5},{6,4,4},{7,5,5},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{7,5,5},{7,5,5},{5,4,4},{6,4,4},{7,5,5},{7,5,5},{5,3,3},{6,4,4},{6,4,4},{6,4,4},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{8,5,5},{8,5,5},{5,3,3},{5,4,4},{6,4,4},{7,5,5},{5,3,3},{5,3,3},{7,5,5},{7,5,5},{6,4,4},{7,5,5},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{7,13,21},{6,12,20},{5,10,16},{6,12,19},{19,18,16},{24,22,20},{23,22,20},{16,15,13},{18,17,15},{23,22,20},{5,3,3},{6,4,4},{5,3,3},{5,3,3},{6,12,20},{6,12,19},{5,9,15},{6,12,20},{5,9,15},{5,9,15},{6,15,7},{6,15,7},{8,20,10},{8,20,10},{7,17,9},{7,17,9},{9,22,11},{9,22,11},{7,19,9},{6,15,7},{9,23,11},{9,23,11},{6,15,7},{6,15,7},{8,20,10},{8,21,11},{7,17,9},{7,17,9},{9,23,12},{9,24,12},{9,22,11},{7,18,9},{7,18,9},{7,18,9}};
static const u8 mercado_T[32][3] = {{154,148,159},{154,159,160},{154,160,155},{157,158,146},{157,146,153},{157,153,156},{154,173,178},{154,178,177},{154,177,148},{175,174,153},{175,153,146},{175,146,176},{147,150,151},{147,151,163},{147,163,164},{161,162,152},{161,152,149},{161,149,145},{169,170,168},{169,168,167},{169,167,166},{169,166,165},{147,182,181},{147,181,171},{147,171,150},{179,145,149},{179,149,172},{179,172,180},{185,165,166},{185,166,183},{185,183,184},{185,184,186}};
static const u8 mercado_TC[32][3] = {{16,15,13},{16,15,13},{16,15,13},{20,19,17},{20,19,17},{20,19,17},{16,15,13},{16,15,13},{16,15,13},{20,19,17},{20,19,17},{20,19,17},{5,3,3},{5,3,3},{5,3,3},{6,4,4},{6,4,4},{6,4,4},{6,4,4},{6,4,4},{6,4,4},{6,4,4},{5,3,3},{5,3,3},{5,3,3},{6,4,4},{6,4,4},{6,4,4},{6,4,4},{6,4,4},{6,4,4},{6,4,4}};
/* === MODELO boq (v53): la boquilla de Emi (Boquilla.obj), para el alimentador y el recolector.
 * v79: modelo nuevo de Emi (Boquilla nueva.obj, ya sin tapa de abajo): 132 cuadros (antes 156).
 * Hecho con: obj2ds_mundo.py "Boquilla nueva.obj" --nombre boq --escala 0.37603 --girar 180 --resaltar Verde
 *            --color Claro=0.625,0.55,0.425 --color Azul=0.05,0.2,0.6 --color Obscuro=0.05,0.025,0.025 --color Verde=0.075,0.55,0.125
 *            (colores iguales a los que ya tenia en el juego) */
#define BOQ_NV 145
#define BOQ_NQ 132
#define BOQ_NT 0
#define BOQ_POLYS 132
#define BOQ_VERTS 528
#define BOQ_QHI 108
#define BOQ_THI 0
static const v16 boq_V[145][3] = {{-1827,2376,1282},{-1820,200,1300},{-1878,2293,-1139},{-1820,197,-1209},{0,197,2075},{0,2211,-2049},{0,196,-2155},{0,2267,2155},{-1718,4799,792},{-1875,4725,-806},{0,5461,1430},{0,5863,-1285},{-856,3472,-856},{0,3042,-1165},{0,4885,-1157},{-861,4445,-854},{-409,3648,-593},{0,3469,-645},{0,4421,-645},{-410,4238,-593},{-2382,2240,38},{-1054,196,-1958},{-1049,2248,2017},{-2268,197,155},{-1054,198,1997},{-1025,2246,-1885},{-1808,4,-1195},{-1271,3266,-1644},{-1944,5079,-21},{-1034,5287,1373},{-991,5657,-1239},{0,5968,36},{0,4170,2045},{-1783,3712,1195},{-1867,3684,-1108},{-1808,5,1418},{0,0,-2143},{0,0,2040},{-527,3181,-1075},{-527,4789,-1075},{-1001,3946,-772},{0,2618,-1853},{-1273,4713,-1608},{0,5063,-1784},{-223,3507,-629},{0,3929,-530},{-223,4382,-629},{-488,3942,-572},{0,4622,-819},{-610,4340,-671},{-609,3554,-672},{0,3292,-820},{-2252,2,151},{-1052,4082,1962},{-1222,5747,36},{-2276,3874,59},{-734,2765,-1709},{-1052,1,-1943},{-1052,2,1964},{-344,4559,-771},{-1471,3985,-1599},{-734,5230,-1649},{-279,3929,-527},{-344,3350,-771},{-717,3943,-617},{-2303,2292,-635},{-2199,197,-543},{-1927,5041,-489},{0,5914,-640},{-2185,3,-538},{-1104,5701,-617},{-2244,3858,-652},{-2271,2306,750},{-2204,198,798},{-1892,4996,469},{0,5714,733},{-2190,4,784},{-1128,5517,705},{-2186,3851,743},{-981,5488,-1392},{-976,5746,-1244},{-1211,5399,-1248},{-1223,5649,-1090},{1827,2376,1282},{1820,200,1300},{1878,2293,-1139},{1820,197,-1209},{1718,4799,792},{1875,4725,-806},{856,3472,-856},{861,4445,-854},{409,3648,-593},{410,4238,-593},{2382,2240,38},{1054,196,-1958},{1049,2248,2017},{2268,197,155},{1054,198,1997},{1025,2246,-1885},{1808,4,-1195},{1271,3266,-1644},{1944,5079,-21},{1034,5287,1373},{991,5657,-1239},{1783,3712,1195},{1867,3684,-1108},{1808,5,1418},{527,3181,-1075},{527,4789,-1075},{1001,3946,-772},{1273,4713,-1608},{223,3507,-629},{223,4382,-629},{488,3942,-572},{610,4340,-671},{609,3554,-672},{2252,2,151},{1052,4082,1962},{1222,5747,36},{2276,3874,59},{734,2765,-1709},{1052,1,-1943},{1052,2,1964},{344,4559,-771},{1471,3985,-1599},{734,5230,-1649},{279,3929,-527},{344,3350,-771},{717,3943,-617},{2303,2292,-635},{2199,197,-543},{1927,5041,-489},{2185,3,-538},{1104,5701,-617},{2244,3858,-652},{2271,2306,750},{2204,198,798},{1892,4996,469},{2190,4,784},{1128,5517,705},{2186,3851,743},{981,5488,-1392},{976,5746,-1244},{1211,5399,-1248},{1223,5649,-1090}};
static const u8 boq_Q[132][4] = {{73,23,52,76},{66,3,26,69},{53,32,10,29},{33,53,29,8},{74,77,54,28},{77,75,31,54},{70,68,11,30},{67,70,30,9},{5,25,56,41},{25,2,27,56},{3,21,57,26},{21,6,36,57},{4,24,58,37},{24,1,35,58},{2,34,60,27},{34,9,42,60},{9,30,61,42},{30,11,43,61},{28,54,70,67},{54,31,68,70},{23,66,69,52},{29,10,75,77},{8,29,77,74},{1,73,76,35},{136,138,116,96},{130,132,99,86},{117,102,10,32},{104,87,102,117},{137,101,118,139},{139,118,31,75},{133,103,11,68},{131,88,103,133},{5,41,120,98},{98,120,100,85},{86,99,121,94},{94,121,36,6},{4,37,122,97},{97,122,106,84},{85,100,124,105},{105,124,110,88},{88,110,125,103},{103,125,43,11},{101,131,133,118},{118,133,68,31},{96,116,132,130},{102,139,75,10},{87,137,139,102},{84,106,138,136},{20,65,66,23},{1,0,72,73},{24,22,0,1},{66,65,2,3},{0,22,53,33},{22,7,32,53},{65,20,55,71},{72,0,33,78},{78,33,8,74},{71,55,28,67},{56,27,12,38},{41,56,38,13},{59,48,18,46},{49,59,46,19},{60,42,15,40},{27,60,40,12},{61,43,14,39},{42,61,39,15},{63,50,16,44},{51,63,44,17},{64,49,19,47},{50,64,47,16},{34,71,67,9},{2,65,71,34},{7,22,24,4},{55,78,74,28},{20,72,78,55},{72,20,23,73},{93,96,130,129},{84,136,135,83},{97,84,83,95},{130,86,85,129},{83,104,117,95},{95,117,32,7},{129,134,119,93},{135,140,104,83},{140,137,87,104},{134,131,101,119},{120,107,89,100},{41,13,107,120},{123,112,18,48},{114,92,112,123},{124,109,90,110},{100,89,109,124},{125,108,14,43},{110,90,108,125},{127,111,91,115},{51,17,111,127},{128,113,92,114},{115,91,113,128},{105,88,131,134},{85,105,134,129},{7,4,97,95},{119,101,137,140},{93,119,140,135},{135,136,96,93},{2,25,21,3},{21,25,5,6},{85,86,94,98},{94,6,5,98},{15,39,59,49},{39,14,48,59},{17,44,62,45},{44,16,47,62},{62,47,19,46},{45,62,46,18},{13,38,63,51},{38,12,50,63},{12,40,64,50},{40,15,49,64},{81,82,80,79},{79,81,82,80},{90,114,123,108},{108,123,48,14},{17,45,126,111},{111,126,113,91},{126,112,92,113},{45,18,112,126},{13,51,127,107},{107,127,115,89},{89,115,128,109},{109,128,114,90},{143,141,142,144},{141,142,144,143}};
static const u8 boq_QC[132][3] = {{20,19,17},{17,16,14},{23,22,19},{23,22,20},{25,24,21},{25,23,21},{24,22,20},{23,22,20},{16,15,13},{16,15,13},{16,15,13},{16,15,13},{18,17,16},{24,22,20},{17,16,14},{18,17,15},{18,17,15},{17,16,14},{23,22,20},{24,22,20},{19,18,16},{25,23,21},{25,23,21},{21,19,17},{16,15,13},{16,15,13},{22,21,18},{17,16,14},{19,18,16},{23,22,20},{22,21,18},{16,15,13},{16,15,13},{16,15,13},{16,15,13},{16,15,13},{18,17,15},{16,15,13},{16,15,13},{16,15,13},{16,15,13},{18,17,15},{18,17,16},{22,21,18},{16,15,13},{23,22,20},{20,19,17},{16,15,13},{6,4,4},{7,5,5},{6,5,5},{5,3,3},{7,5,5},{6,4,4},{6,4,4},{7,5,5},{7,5,5},{7,5,5},{5,3,3},{6,4,4},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{5,4,4},{5,3,3},{5,3,3},{6,4,4},{5,4,4},{6,4,4},{7,5,5},{6,4,4},{6,4,4},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{6,4,4},{5,3,3},{5,3,3},{5,4,4},{5,3,3},{6,4,4},{6,4,4},{5,3,3},{5,3,3},{5,3,3},{6,4,4},{5,3,3},{5,3,3},{5,4,4},{6,4,4},{5,3,3},{5,3,3},{5,3,3},{5,3,3},{6,4,4},{5,3,3},{5,3,3},{5,3,3},{5,9,16},{5,9,15},{5,9,15},{5,9,15},{6,15,7},{6,15,7},{6,15,7},{6,15,7},{6,15,7},{6,15,7},{7,18,9},{7,17,9},{6,15,7},{6,15,7},{7,18,9},{7,18,9},{6,15,7},{6,15,7},{6,15,7},{6,15,7},{6,15,7},{6,15,7},{7,19,9},{8,19,10},{6,16,8},{6,15,7},{6,15,7},{6,15,7}};
static const u8 boq_T[1][3] = {{0,0,0}};
static const u8 boq_TC[1][3] = {{0,0,0}};

/* Dibuja un modelo convertido. Las caras desde qhi/thi (el material "resaltado") salen del color hi si hi != NULL */
static void drawMesh(const v16 (*V)[3], const u8 (*Q)[4], const u8 (*QC)[3], int nq,
                     const u8 (*T)[3], const u8 (*TC)[3], int nt, int qhi, int thi, const u8 *hi)
{
    int f, k;
    if (nq > 0) {
        glBegin(GL_QUADS);
        for (f = 0; f < nq; f++) {
            if (hi && f >= qhi) setColor(hi[0], hi[1], hi[2]); else setColor(QC[f][0], QC[f][1], QC[f][2]);
            for (k = 0; k < 4; k++) glVertex3v16(V[Q[f][k]][0], V[Q[f][k]][1], V[Q[f][k]][2]);
        }
        glEnd();
    }
    if (nt > 0) {
        glBegin(GL_TRIANGLES);
        for (f = 0; f < nt; f++) {
            if (hi && f >= thi) setColor(hi[0], hi[1], hi[2]); else setColor(TC[f][0], TC[f][1], TC[f][2]);
            for (k = 0; k < 3; k++) glVertex3v16(V[T[f][k]][0], V[T[f][k]][1], V[T[f][k]][2]);
        }
        glEnd();
    }
}
#define DRAW_MESH(n, N, hi) drawMesh(n##_V, n##_Q, n##_QC, N##_NQ, n##_T, n##_TC, N##_NT, N##_QHI, N##_THI, hi)

/* Gallina (y gallo en el lugar del pavo): el modelo de Emi, mirando a -z */
static void drawHenShape(int heading, int food)
{
    glRotateYi(heading & 0x7FFF);
    twoSidedDepth++;  glPolyFmt(POLY_2CARAS);           /* v80: alas, cola y cresta son planas: de los 2 lados */
    if (food == F_PAVO) DRAW_MESH(gallo, GALLO, NULL);
    else                DRAW_MESH(gallina, GALLINA, NULL);
    twoSidedDepth--;  glPolyFmt(POLY_OPACO);
}

/* v56: un recurso suelto (o en la veta). var cambia el color de las piedras de colores */
static void drawResShape(int r, int var)
{
    const unsigned char *c = resCol[r];
    switch (r) {
    case R_PIEDRA:                                        /* piedrita tallada de color */
        c = stoneCols[var & 3];
        drawBlob(floattov16(0.15), 0, floattov16(0.12), floattov16(0.3), c[0], c[1], c[2]);
        break;
    case R_RESINA:                                        /* gota de resina */
        drawBlob(floattov16(0.14), 0, floattov16(0.1), floattov16(0.3), c[0], c[1], c[2]);
        break;
    case R_CRISTAL:                                       /* cristal alargado */
        drawBlob(floattov16(0.1), 0, floattov16(0.12), floattov16(0.42), c[0], c[1], c[2]);
        break;
    case R_CONCHA:                                        /* concha: abanico chato con rayas */
        drawPyramid(floattov16(0.2), 0, floattov16(0.12), c[0], c[1], c[2]);
        drawBox(floattov16(0.06), floattov16(0.05), floattov16(0.2), SH(c[0], 80), SH(c[1], 70), SH(c[2], 70));
        break;
    case R_CORAL:                                         /* coral: dos ramitas */
        drawBox(floattov16(0.04), floattov16(0.34), floattov16(0.04), c[0], c[1], c[2]);
        glPushMatrix();
        glRotateZi(ANG(35));
        drawBox(floattov16(0.035), floattov16(0.26), floattov16(0.035), c[0], c[1] + 4, c[2]);
        glPopMatrix(1);
        break;
    default:                                              /* pieza antigua: bloque con una placa dorada */
        drawBox(floattov16(0.15), floattov16(0.2), floattov16(0.12), 17, 18, 16);
        drawBox(floattov16(0.1), floattov16(0.24), floattov16(0.13), c[0], c[1], c[2]);
        break;
    }
}

static void drawItem(const Item *it, int lod)
{
    f32 ox, oy, oz;
    if (lod >= LOD_SKIP || culled(it->x, it->z, 1)) return;
    fogFor(it->x, it->z);

    if (lod == LOD_FULL) drawShadow(it->x, it->z, floattov16(0.25));
    shotOffset(0, (int)(it - items), &ox, &oy, &oz);     /* recien disparado: se ve saliendo de la boquilla */

    glPushMatrix();
    glTranslatef32(it->x + ox, terrainY(it->x, it->z) + it->y + SHADOW_LIFT + oy, it->z + oz);
    boxBottom = 1;                                       /* v80: vuelan, asi que llevan tapa abajo */

    if (IS_PLORT(it->kind)) {
        int t = it->kind - ITEM_PLORT0;
        glTranslatef32(0, floattof32(0.23), 0);           /* v86: gira sobre su centro: acostado o dando maromas */
        glRotateYi(it->heading & 0x7FFF);
        glRotateXi(it->spin & 0x7FFF);
        glTranslatef32(0, -floattof32(0.26), 0);
        drawPlort(slimeCol[t][0], slimeCol[t][1], slimeCol[t][2]);
    } else if (IS_WATER(it->kind)) {                     /* v57: chorrito de agua */
        int savedLight = lightK;
        lightK = 32;
        drawBlob(floattov16(0.16), 0, floattov16(0.12), floattov16(0.3), 10, 22, 31);
        lightK = savedLight;
    } else if (IS_RES(it->kind)) {                       /* v56 */
        glRotateYi(it->heading & 0x7FFF);
        drawResShape(it->kind - ITEM_RES0, (int)(it - items));
    } else if (FOOD_IS_FRUIT(it->kind - ITEM_FOOD0)) {
        drawBayaShape(it->kind - ITEM_FOOD0);
    } else if (ITEM_IS_MEAT(it->kind)) {
        drawHenShape(it->heading, it->kind - ITEM_FOOD0);
    } else {
        drawVegShape(it->kind - ITEM_FOOD0);
    }
    boxBottom = 0;

    glPopMatrix(1);
}

/*
 * Terreno: solo se dibuja una ventana de 16 x 16 celdas alrededor del jugador
 * (lo demas "no existe" para el hardware) y se funde con el cielo a lo lejos.
 */
static unsigned short winC[17 * 17];

/* Si la celda (esquina wx, wz) cae dentro de una parcela devuelve su color; -1 si no.
 * Las parcelas cubren celdas completas, asi que se pintan en el propio terreno. */
static int padCellColor(int wx, int wz, int *r, int *g, int *b)
{
    int i;
    for (i = 0; i < NUM_PLOTS; i++) {
        int cx = plotCX[i], cz = plotCZ[i], ring, t = plotType[i];
        if (PLOT_LOCKED(i)) continue;
        if (wx < cx - PAD_HALF || wx + CELL > cx + PAD_HALF || wz < cz - PAD_HALF || wz + CELL > cz + PAD_HALF) continue;
        ring = (wx == cx - PAD_HALF || wx + CELL == cx + PAD_HALF || wz == cz - PAD_HALF || wz + CELL == cz + PAD_HALF);
        if (t == PLOT_CORRAL)      { *r = ring ? 9 : 14;  *g = ring ? 17 : 22; *b = ring ? 8 : 10; }
        else if (t == PLOT_GARDEN) { *r = 12; *g = 8;  *b = 5; }          /* v68: toda la parcela es tierra de cultivo */
        else if (t == PLOT_SILO)   { *r = ring ? 14 : 19; *g = ring ? 14 : 19; *b = ring ? 15 : 20; }
        else if (t == PLOT_COOP)   { *r = ring ? 18 : 27; *g = ring ? 13 : 22; *b = ring ? 6 : 9; }
        else if (t == PLOT_POND)   { *r = ring ? 12 : 15; *g = ring ? 19 : 23; *b = ring ? 9 : 11; }   /* v76: pasto alrededor del agua */
        else                       { *r = ring ? 17 : 24; *g = ring ? 12 : 20; *b = ring ? 7 : 13; }
        return i;
    }
    return -1;
}

/* ------------------------------------------------------------------ */
/* v41: texturas del suelo (32x32, 16 tonos de gris). Se multiplican por el color de cada
 * vertice, asi que el pasto sigue verde, las manchas, la niebla y la noche siguen igual:
 * la textura solo agrega detalle (hojitas, piedritas). Se generan al empezar (sin archivos).
 * Para cambiarlas por dibujos propios: llenar groundTexPx[t] con indices 0..15 (0 = oscuro, 15 = blanco). */
/* ------------------------------------------------------------------ */
#define GT_SIZE  32
#define GT_NEAR  16                         /* hasta donde se ve la textura (unidades) */
static int groundTex[GT_COUNT];
static u8  groundTexPx[GT_COUNT][GT_SIZE * GT_SIZE / 2];  /* 4 bits por pixel (dos por byte, el de la izquierda abajo) */
static u16 groundTexPal[16];

static void gtPut(int t, int x, int y, int v)
{
    int k = (y & (GT_SIZE - 1)) * GT_SIZE + (x & (GT_SIZE - 1));
    u8 *b = &groundTexPx[t][k >> 1];
    if (k & 1) *b = (u8)((*b & 0x0F) | (v << 4)); else *b = (u8)((*b & 0xF0) | v);
}
static int gtGet(int t, int x, int y)
{
    int k = (y & (GT_SIZE - 1)) * GT_SIZE + (x & (GT_SIZE - 1));
    return (k & 1) ? (groundTexPx[t][k >> 1] >> 4) : (groundTexPx[t][k >> 1] & 15);
}

static void initGroundTex(void)
{
    int i, x, y, k;
    for (i = 0; i < 16; i++) {                          /* gris de 17 a 31: nunca oscurece demasiado */
        int v = 17 + i * 14 / 15;
        groundTexPal[i] = (u16)RGB15(v, v, v);
    }
    /* pasto: casi blanco con hojitas cortas mas oscuras (verticales, un poco inclinadas) */
    for (y = 0; y < GT_SIZE; y++) for (x = 0; x < GT_SIZE; x++) gtPut(GT_GRASS, x, y, (hash2(x, y, 51) & 7) ? 15 : 14);
    for (k = 0; k < 40; k++) {
        unsigned h = hash2(k, 0, 52);
        int bx = h & 31, by = (h >> 5) & 31, len = 2 + ((h >> 10) & 1), lean = ((h >> 12) & 3) - 1, sh = 10 + ((h >> 14) & 1);
        for (i = 0; i < len; i++) gtPut(GT_GRASS, bx + (i * lean) / 2, by - i, sh + i);   /* abajo mas oscura */
    }
    /* tierra: puntitos y piedritas */
    for (y = 0; y < GT_SIZE; y++) for (x = 0; x < GT_SIZE; x++) gtPut(GT_DIRT, x, y, (hash2(x, y, 61) & 3) ? 15 : 13);
    for (k = 0; k < 26; k++) {
        unsigned h = hash2(k, 1, 62);
        int px = h & 31, py = (h >> 5) & 31, big = (h >> 10) & 1;
        gtPut(GT_DIRT, px, py, 10);
        if (big) { gtPut(GT_DIRT, px + 1, py, 10); gtPut(GT_DIRT, px, py + 1, 9); gtPut(GT_DIRT, px + 1, py + 1, 8); }
    }
    /* madera: vetas verticales onduladas, una junta entre tablas y algun nudo */
    for (y = 0; y < GT_SIZE; y++) for (x = 0; x < GT_SIZE; x++) {
        int w = x * 2 + ((sinLerp((y * 1024 + x * 300) & 0x7FFF) * 3) >> 12);   /* veta que ondula */
        int v = 13 + ((w & 7) == 0 ? -4 : (w & 7) == 1 ? -2 : (hash2(x, y, 71) & 3) == 0 ? -1 : 0);
        if (x == 0 || x == 16) v = 5;                                         /* junta entre tablas */
        if (x == 1 || x == 17) v = 9;
        gtPut(GT_WOOD, x, y, clampi(v + 2, 0, 15));
    }
    for (k = 0; k < 2; k++) {                                                 /* nudos */
        int nx = 6 + k * 16, ny = 8 + k * 13;
        for (y = -2; y <= 2; y++) for (x = -2; x <= 2; x++)
            if (x * x + y * y <= 4) gtPut(GT_WOOD, nx + x, ny + y, (x * x + y * y <= 1) ? 4 : 8);
    }
    /* piedra: manchas suaves, puntitos y un par de grietas */
    for (y = 0; y < GT_SIZE; y++) for (x = 0; x < GT_SIZE; x++) {
        int n = (int)(hash2(x >> 2, y >> 2, 81) & 3) + (int)(hash2(x >> 1, y >> 1, 82) & 1);
        int v = 11 + n + ((hash2(x, y, 83) & 7) == 0 ? -3 : 0);
        gtPut(GT_STONE, x, y, clampi(v, 0, 15));
    }
    for (k = 0; k < 3; k++) {
        unsigned h = hash2(k, 2, 84);
        int cx = h & 31, cy = (h >> 5) & 31, len = 7 + ((h >> 10) & 7), dx = ((h >> 13) & 1) ? 1 : -1;
        for (i = 0; i < len; i++) { gtPut(GT_STONE, cx, cy + i, 3); if ((hash2(k, i, 85) & 3) == 0) cx += dx; }
    }
    /* v55: corteza: surcos verticales que ondulan, con placas mas claras entre ellos */
    for (y = 0; y < GT_SIZE; y++) for (x = 0; x < GT_SIZE; x++) {
        int w = x + ((sinLerp((y * 900 + (int)(hash2(x >> 3, 0, 91) & 255) * 64) & 0x7FFF) * 2) >> 12);
        int ph = w & 7;                                                       /* un surco cada 8 pixeles */
        int v = ph == 0 ? 3 : ph == 1 ? 6 : ph == 7 ? 8 : 12 + (int)(hash2(x, y >> 1, 92) & 3);
        if ((hash2(x >> 2, y >> 2, 93) & 15) == 0 && ph > 2) v -= 3;          /* algun hueco oscuro */
        gtPut(GT_BARK, x, y, clampi(v, 0, 15));
    }
    /* hojas: fondo medio y montoncitos de hojas (claro arriba a la izquierda, sombra abajo) */
    for (y = 0; y < GT_SIZE; y++) for (x = 0; x < GT_SIZE; x++) gtPut(GT_LEAF, x, y, 7 + (int)(hash2(x, y, 101) & 1));
    for (k = 0; k < 46; k++) {
        unsigned h = hash2(k, 3, 102);
        int cx = h & 31, cy = (h >> 5) & 31, r2 = 3 + (int)((h >> 10) & 3);
        for (y = -3; y <= 3; y++) for (x = -3; x <= 3; x++) {
            int d = x * x + y * y;
            if (d > r2) continue;
            gtPut(GT_LEAF, cx + x, cy + y, (x + y < -1) ? 15 : (x + y > 1) ? 9 : 13);
        }
    }
    for (k = 0; k < 30; k++) {                                                /* huequitos oscuros entre hojas */
        unsigned h = hash2(k, 4, 103);
        gtPut(GT_LEAF, h & 31, (h >> 5) & 31, 3);  gtPut(GT_LEAF, (h & 31) + 1, (h >> 5) & 31, 5);
    }
    (void)gtGet;
    glGenTextures(GT_COUNT, groundTex);
    for (i = 0; i < GT_COUNT; i++) {
        glBindTexture(0, groundTex[i]);
        glTexImage2D(0, 0, GL_RGB16, TEXTURE_SIZE_32, TEXTURE_SIZE_32, 0,
                     TEXGEN_TEXCOORD | GL_TEXTURE_WRAP_S | GL_TEXTURE_WRAP_T, groundTexPx[i]);
        glColorTableEXT(0, 0, 16, 0, 0, groundTexPal);
    }
    glBindTexture(0, 0);
}

/* v52: textura para los objetos que se dibujan despues (madera o piedra), solo si estan cerca */
static void texBegin(int t, f32 x, f32 z)
{
    f32 dx = x - gpx, dz = z - gpz;
    if (abs(dx) > I2F(GT_OBJ_NEAR) || abs(dz) > I2F(GT_OBJ_NEAR)) { boxTexOn = 0; return; }
    glBindTexture(0, groundTex[t]);
    boxTexOn = 1;
}
/* v58: los arboles llevan su textura a cualquier distancia (antes cambiaban al acercarte) */
static void texBeginAny(int t)
{
    glBindTexture(0, groundTex[t]);
    boxTexOn = 1;
}
static void texEnd(void)
{
    if (boxTexOn) glBindTexture(0, 0);
    boxTexOn = 0;  boxTexSwap = 0;
}

/* Que textura lleva una celda segun el color del suelo: pasto si es verde, tierra si no; -1 sin textura */
static int groundTexFor(unsigned c)
{
    int r = c & 31, g = (c >> 5) & 31, b = (c >> 10) & 31;
    if (g >= r + 6 && g >= b + 6) return GT_GRASS;
    return GT_DIRT;
}

/* v39: matas de pasto y florecitas cerca de ti, solo sobre suelo verde.
 * Cada casilla de 2x2 unidades puede tener una (decidido por hash: siempre en el mismo lugar).
 * Crecen al acercarte (no aparecen de golpe). Cada mata son 3 hojas (3 triangulos); una flor, 1 cuadro mas. */
#define GRASS_R      11                     /* radio donde se dibujan */
#define GRASS_STEP   2
static int grassDrawn = 0;                  /* (pruebas) cuantas se dibujaron */
static void drawGrass(void)
{
    int gx0 = (F2I(gpx) - GRASS_R) & ~1, gz0 = (F2I(gpz) - GRASS_R) & ~1;
    int gx, gz;
    grassDrawn = 0;
    if (lightK < 10) return;                                 /* de noche casi no se ven: se ahorran */
    for (gz = gz0; gz <= gz0 + 2 * GRASS_R + 2; gz += GRASS_STEP) {
        for (gx = gx0; gx <= gx0 + 2 * GRASS_R + 2; gx += GRASS_STEP) {
            unsigned hv = hash2(gx, gz, 41);
            f32 x, z, dx, dz, gy;
            int d2, sc, li, lj, c, cr, cg, cb, k, flower;
            if ((hv & 7) > 3) continue;                       /* la mitad de las casillas */
            x = I2F(gx) + (int)((hv >> 3) & 0x1FFF);         /* un punto al azar dentro de la casilla */
            z = I2F(gz) + (int)((hv >> 16) & 0x1FFF);
            dx = x - gpx;  dz = z - gpz;
            d2 = (mulf32(dx, dx) + mulf32(dz, dz)) >> 12;
            if (d2 > GRASS_R * GRASS_R) continue;
            if (mulf32(dx, camFX) + mulf32(dz, camFZ) < -I2F(1)) continue;   /* detras de ti */
            li = ((F2I(x) + 2) >> 2) + GRID_OFF;  lj = ((F2I(z) + 2) >> 2) + GRID_OFF;
            if (li < 0 || lj < 0 || li >= GRID_N || lj >= GRID_N) continue;
            c = latC[lj * GRID_N + li];
            cr = c & 31;  cg = (c >> 5) & 31;  cb = (c >> 10) & 31;
            if (cg < cr + 8 || cg < cb + 8) continue;          /* solo sobre pasto (no tierra, arena ni piedra) */
            if (padCellColor(F2I(x) & ~3, F2I(z) & ~3, &k, &k, &k) >= 0) continue;   /* ni en parcelas */
            if (abs(x - HOUSE_X) < HOUSE_HX + I2F(1) && abs(z - HOUSE_Z) < HOUSE_HZ + I2F(1)) continue;   /* ni en la casa */
            if (abs(x - MKT_X) < I2F(4) && abs(z - MKT_Z) < I2F(4)) continue;                            /* ni en el mercado */
            if (TERRACE_DECO && abs(x - WELL_X) < I2F(2) && abs(z - WELL_Z) < I2F(2)) continue;          /* v73: ni en el pozo */
            if (z > I2F(83) && z < I2F(97) && x > I2F(STAIR_X0 - 1) && x < I2F(STAIR_X1 + 1)) continue;   /* v83: ni en la escalera */
            if (abs(x - TALLER_X) < I2F(3) && abs(z - TALLER_Z) < I2F(2)) continue;                      /* v56: ni en el taller */
            gy = terrainY(x, z);
            sc = 4096 - clampi((d2 - (GRASS_R - 3) * (GRASS_R - 3)) * 4096 / (GRASS_R * GRASS_R - (GRASS_R - 3) * (GRASS_R - 3)), 0, 4096);
            if (sc < 400) continue;
            fogFor(x, z);
            flower = ((hv >> 30) == 0);                        /* 1 de cada 4 matas lleva flor */
            if (z > I2F(83) && z < I2F(95) && x > I2F(STAIR_X0 - 6) && x < I2F(STAIR_X1 + 6) && abs(x - I2F(PATH_X)) > I2F(3)) flower = ((hv >> 30) != 3);   /* v73: jardin junto al camino */
            glPushMatrix();
            glTranslatef32(x, gy, z);
            glRotateYi((hv >> 7) & 0x7FFF);
            glScalef32(sc, sc, sc);
            glBegin(GL_TRIANGLES);
            setColor(cr - 3, cg - 4, cb - 2);                   /* hojas un poco mas oscuras que el suelo */
            glVertex3v16(floattov16(-0.18), 0, 0); glVertex3v16(floattov16(0.02), 0, floattov16(0.05)); glVertex3v16(floattov16(-0.22), floattov16(0.42), floattov16(0.06));
            setColor(cr - 1, cg - 1, cb - 1);
            glVertex3v16(floattov16(-0.07), 0, 0); glVertex3v16(floattov16(0.09), 0, 0); glVertex3v16(floattov16(0.03), floattov16(0.55), floattov16(-0.04));
            setColor(cr - 4, cg - 5, cb - 3);
            glVertex3v16(floattov16(0.03), 0, floattov16(-0.04)); glVertex3v16(floattov16(0.2), 0, 0); glVertex3v16(floattov16(0.26), floattov16(0.38), floattov16(-0.02));
            glEnd();
            if (flower) {
                static const unsigned char fc[4][3] = { { 31, 31, 28 }, { 31, 24, 6 }, { 29, 14, 22 }, { 22, 20, 31 } };
                const unsigned char *f = fc[(hv >> 5) & 3];
                const v16 w = floattov16(0.1), y = floattov16(0.55), cx = floattov16(0.03);
                glBegin(GL_QUADS);                             /* dos rombos cruzados: se ven desde cualquier lado */
                setColor(f[0], f[1], f[2]);
                glVertex3v16(cx - w, y, 0); glVertex3v16(cx, y - w, 0); glVertex3v16(cx + w, y, 0); glVertex3v16(cx, y + w, 0);
                setColor(f[0] - 3, f[1] - 3, f[2] - 3);
                glVertex3v16(cx, y, -w); glVertex3v16(cx, y - w, 0); glVertex3v16(cx, y, w); glVertex3v16(cx, y + w, 0);
                glEnd();
            }
            glPopMatrix(1);
            grassDrawn++;
        }
    }
}

static void drawTerrain(void)
{
    int ci = (gpx >> 14) + GRID_OFF;
    int cj = (gpz >> 14) + GRID_OFF;
    int i0 = ci - 8, j0 = cj - 8;
    int a, b, curTex = -1;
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
                unsigned c = (!caveIn && caveCode(i, j) == CV_ROOM) ? caveTopC[j - CB_J0][i - CB_I0] : latC[j * GRID_N + i];   /* v57 */
                int r = c & 31, g = (c >> 5) & 31, bl = (c >> 10) & 31;
                satBoost(&r, &g, &bl);                   /* v82 */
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
            int tall;

            if (i < 0 || j < 0 || i >= GRID_N - 1 || j >= GRID_N - 1) continue;

            wx = I2F((i - GRID_OFF) * CELL);
            wz = I2F((j - GRID_OFF) * CELL);
            if (culled(wx + I2F(2), wz + I2F(2), 3)) continue;

            /* alturas relativas al promedio de la celda, para no pasar del limite de +-8 */
            d00 = latHv(i, j);                           /* v57: afuera, la sala de la cueva lleva su montana encima */
            d10 = latHv(i + 1, j);
            d01 = latHv(i, j + 1);
            d11 = latHv(i + 1, j + 1);
            {                                            /* v54: bajo el agua del todo: no se dibuja (el agua lo tapa) */
                const f32 wl = WATER_Y - floattof32(0.1);
                if (d00 < wl && d10 < wl && d01 < wl && d11 < wl &&        /* v58: solo si de veras hay agua encima */
                    (waterG[j * GRID_N + i] | waterG[j * GRID_N + i + 1] | waterG[(j + 1) * GRID_N + i] | waterG[(j + 1) * GRID_N + i + 1])) continue;
            }
            base = (d00 + d10 + d01 + d11) >> 2;
            d00 -= base;  d10 -= base;  d01 -= base;  d11 -= base;
            tall = abs(d00) > I2F(7) || abs(d10) > I2F(7) || abs(d01) > I2F(7) || abs(d11) > I2F(7);
            if (tall) { d00 >>= 2;  d10 >>= 2;  d01 >>= 2;  d11 >>= 2; }   /* v57: celda muy empinada (paredes de la cueva): se dibuja con escala 4 en y */
            d00 = clampi(d00, -I2F(7), I2F(7));
            d10 = clampi(d10, -I2F(7), I2F(7));
            d01 = clampi(d01, -I2F(7), I2F(7));
            d11 = clampi(d11, -I2F(7), I2F(7));
            c00 = winC[b * 17 + a];
            c10 = winC[b * 17 + a + 1];
            c01 = winC[(b + 1) * 17 + a];
            c11 = winC[(b + 1) * 17 + a + 1];
            int isPad = 0;
            {
                int pr, pg, pb;
                if (padCellColor((i - GRID_OFF) * CELL, (j - GRID_OFF) * CELL, &pr, &pg, &pb) >= 0) {
                    isPad = 1;
                    satBoost(&pr, &pg, &pb);             /* v82 */
                    f32 dx = wx + I2F(2) - gpx, dz = wz + I2F(2) - gpz;
                    int d2 = (mulf32(dx, dx) + mulf32(dz, dz)) >> 12;
                    int k = clampi(((d2 - FOG_D0SQ) * 32) / (FOG_D1SQ - FOG_D0SQ), 0, 32);
                    if (lightK < 32) { pr = (pr * lightK) >> 5; pg = (pg * lightK) >> 5; pb = (pb * lightK) >> 5; }
                    pr += ((skyR - pr) * k) >> 5;  pg += ((skyG - pg) * k) >> 5;  pb += ((skyB - pb) * k) >> 5;
                    c00 = c10 = c01 = c11 = (unsigned short)RGB15(pr, pg, pb);
                }
            }

            glTranslatef32(wx - ox, base - oy, wz - oz);
            ox = wx;  oy = base;  oz = wz;

            {                                            /* v41: textura de la celda (solo se cambia si es otra) */
                /* solo cerca: la DS no tiene mipmaps y a lo lejos la textura "chispea" */
                f32 tdx = wx + I2F(2) - gpx, tdz = wz + I2F(2) - gpz;
                int td2 = (mulf32(tdx, tdx) + mulf32(tdz, tdz)) >> 12;
                int cc = caveCode(i, j);
                int tt = (td2 > GT_NEAR * GT_NEAR) ? -1 : isPad ? GT_DIRT :
                         (cc == CV_MOUTH || (cc == CV_ROOM && caveIn)) ? GT_STONE : groundTexFor(latC[j * GRID_N + i]);   /* parcelas: tierra; v57: cueva: piedra */
                if (tt != curTex) { glBindTexture(0, tt < 0 ? 0 : groundTex[tt]); curTex = tt; }
            }
            if (tall) { glPushMatrix();  glScalef32(I2F(1), I2F(4), I2F(1)); }
            glBegin(GL_TRIANGLES);
            /* la textura se repite cada 2 unidades: 64 pixeles por celda de 4 */
            glColor(c00); glTexCoord2t16(0, 0);                                 glVertex3v16(0, (v16)d00, 0);   /* v78: antihorario visto desde arriba */
            glColor(c01); glTexCoord2t16(0, inttot16(64));                      glVertex3v16(0, (v16)d01, floattov16(4.0) - 1);
            glColor(c10); glTexCoord2t16(inttot16(64), 0);                      glVertex3v16(floattov16(4.0) - 1, (v16)d10, 0);

            glColor(c11); glTexCoord2t16(inttot16(64), inttot16(64));           glVertex3v16(floattov16(4.0) - 1, (v16)d11, floattov16(4.0) - 1);
            glColor(c10); glTexCoord2t16(inttot16(64), 0);                      glVertex3v16(floattov16(4.0) - 1, (v16)d10, 0);
            glColor(c01); glTexCoord2t16(0, inttot16(64));                      glVertex3v16(0, (v16)d01, floattov16(4.0) - 1);
            glEnd();
            if (tall) glPopMatrix(1);
        }
    }
    glBindTexture(0, 0);                                 /* lo demas va sin textura */
    glPopMatrix(1);
}

/* v54: el agua (lago, rio y mar). Un cuadro por celda a la altura WATER_Y, con color por esquina:
 * el mar mas oscuro donde es hondo, y un brillo que se mueve como olas. Fuera del mundo (oeste) es mar. */
static int waterDrawn = 0;                  /* (pruebas) cuantos cuadros de agua */
static void drawWater(void)
{
    int ci = (gpx >> 14) + GRID_OFF, cj = (gpz >> 14) + GRID_OFF;
    int i0 = ci - 8, j0 = cj - 8, a, b;
    f32 ox = 0, oz = 0;
    static unsigned short wc[17 * 17];
    static u8 wt[17 * 17];

    waterDrawn = 0;
    for (b = 0; b <= 16; b++)
        for (a = 0; a <= 16; a++) {
            int i = i0 + a, j = j0 + b, typ, r, g, bl, k, dep, wav;
            f32 dx = I2F((i - GRID_OFF) * CELL) - gpx, dz = I2F((j - GRID_OFF) * CELL) - gpz;
            int d2 = (mulf32(dx, dx) + mulf32(dz, dz)) >> 12;
            if (i < 0 || j < 0 || i >= GRID_N || j >= GRID_N) { typ = (i < 0 && j >= 0 && j < GRID_N) ? W_SEA : W_NONE;  dep = 32; }
            else {
                typ = waterG[j * GRID_N + i];
                dep = clampi((WATER_Y - latH[j * GRID_N + i]) * 32 / I2F(3), 0, 32);
            }
            wt[b * 17 + a] = (u8)typ;
            wav = sinLerp((tick * 90 + i * 1500 + j * 2300) & 0x7FFF) >> 11;      /* -2..2: las olas */
            if (typ == W_SEA) { r = 9 - (dep * 6 >> 5);  g = 19 - (dep * 10 >> 5);  bl = 27 - (dep * 7 >> 5); }
            else              { r = 9;  g = 20;  bl = 27; }
            r += wav >> 1;  g += wav;  bl += wav;
            if (lightK < 32) { r = (r * lightK) >> 5;  g = (g * lightK) >> 5;  bl = (bl * lightK) >> 5; }
            k = clampi(((d2 - FOG_D0SQ) * 32) / (FOG_D1SQ - FOG_D0SQ), 0, 32);
            r += ((skyR - r) * k) >> 5;  g += ((skyG - g) * k) >> 5;  bl += ((skyB - bl) * k) >> 5;
            wc[b * 17 + a] = (unsigned short)RGB15(clampi(r, 0, 31), clampi(g, 0, 31), clampi(bl, 0, 31));
        }

    glPushMatrix();
    glTranslatef32(0, WATER_Y, 0);
    for (b = 0; b < 16; b++)
        for (a = 0; a < 16; a++) {
            int k = b * 17 + a;
            f32 wx = I2F((i0 + a - GRID_OFF) * CELL), wz = I2F((j0 + b - GRID_OFF) * CELL);
            if (!(wt[k] | wt[k + 1] | wt[k + 17] | wt[k + 18])) continue;
            if (culled(wx + I2F(2), wz + I2F(2), 3)) continue;
            glTranslatef32(wx - ox, 0, wz - oz);
            ox = wx;  oz = wz;
            glBegin(GL_QUADS);
            glColor(wc[k]);      glVertex3v16(0, 0, 0);                                  /* v78: hacia arriba */
            glColor(wc[k + 17]); glVertex3v16(0, 0, floattov16(4.0) - 1);
            glColor(wc[k + 18]); glVertex3v16(floattov16(4.0) - 1, 0, floattov16(4.0) - 1);
            glColor(wc[k + 1]);  glVertex3v16(floattov16(4.0) - 1, 0, 0);
            glEnd();
            waterDrawn++;
        }
    glPopMatrix(1);
}

/* Planta: arbusto con bayas, verdura o brote */
static void drawGarden(const Plant *p);
/* v75: las frutas en la copa del arbol (el arbol lo dibuja drawTree) */
static void drawTreeFruit(const Plant *p)
{
    int zn = zoneAt(F2I(p->x), F2I(p->z)), sc = treeFruitScale(zn), k, n = mini(p->count, TREE_FRUITS);
    f32 dx = p->x - gpx, dz = p->z - gpz;
    if (n <= 0 || culled(p->x, p->z, 3)) return;
    if (mulf32(dx, dx) + mulf32(dz, dz) > I2F(20 * 20)) return;       /* de lejos el arbol es mas simple: sin frutas */
    fogFor(p->x, p->z);
    glPushMatrix();
    glTranslatef32(p->x, p->gy, p->z);
    glScalef32(sc, sc, sc);
    for (k = 0; k < n; k++) {
        int ang = k * (32768 / TREE_FRUITS) + ((k & 1) ? 1500 : 0);
        f32 rad = (zn == Z_BEACH) ? floattof32(0.32) : (k & 1) ? floattof32(0.95) : floattof32(1.34);   /* por fuera de la copa y colgando abajo */
        f32 fy  = (zn == Z_BEACH) ? floattof32(2.15) - (k & 1) * floattof32(0.12) : (k & 1) ? floattof32(1.55) : floattof32(2.2);
        glPushMatrix();
        glTranslatef32(mulf32(sinLerp(ang), rad), fy, mulf32(cosLerp(ang), rad));
        glScalef32(3300 * 4096 / sc, 3300 * 4096 / sc, 3300 * 4096 / sc);
        drawBayaShape(p->food);
        glPopMatrix(1);
    }
    glPopMatrix(1);
}

static void drawPlant(const Plant *p)
{
    if (p->plot >= 0) { drawGarden(p);  return; }         /* v68: el huerto se dibuja aparte */
    if (p->plot == PLANT_TREE) { if (p->stage == 2) drawTreeFruit(p);  return; }   /* v75 */
    if (culled(p->x, p->z, 1)) return;
    fogFor(p->x, p->z);

    glPushMatrix();
    glTranslatef32(p->x, p->gy, p->z);

    if (p->stage == 1) {
        /* brote: crece con el tiempo */
        int tot = (p->plot >= 0) ? GARDEN_GROW : GROW_PLOT;
        int pr = clampi(((tot - p->timer) * 4096) / tot, 0, 4096);   /* 0..4096 */
        v16 h = (v16)(floattof32(0.12) + mulf32(pr, floattof32(0.45)));
        drawPyramid(floattov16(0.16), 0, h, 8, 24, 8);
    } else if (p->stage == 2) {
        if (FOOD_IS_FRUIT(p->food)) {
            int k;
            drawPyramid(floattov16(0.65), 0, floattov16(0.9), 6, 20, 7);
            for (k = 0; k < mini(p->count, 7); k++) {
                glPushMatrix();
                glTranslatef32(floattof32(0.22) * ((k % 4) - 1) - floattof32(0.1) * (k / 4), floattof32(0.55) + (k & 1) * floattof32(0.14),
                               floattof32(0.42) - floattof32(0.3) * (k / 4));
                glScalef32(2400, 2400, 2400);
                drawBayaShape(p->food);
                glPopMatrix(1);
            }
        } else {
            int k, n = (p->plot >= 0) ? mini(p->count, 6) : 1;
            drawPyramid(floattov16(0.34), 0, floattov16(0.7), 8, 24, 8);
            if (p->plot < 0) drawBox(floattov16(0.1), floattov16(0.22), floattov16(0.1), foodCol[p->food][0], foodCol[p->food][1], foodCol[p->food][2]);
            for (k = 0; k < n && p->plot >= 0; k++) {                 /* verduras: moradas asomando entre las hojas */
                glPushMatrix();
                glTranslatef32(floattof32(0.26) * ((k % 3) - 1), 0, floattof32(0.3) * ((k / 3) ? -1 : 1));
                drawBox(floattov16(0.1), floattov16(0.24), floattov16(0.1), foodCol[p->food][0], foodCol[p->food][1], foodCol[p->food][2]);
                glPopMatrix(1);
            }
        }
    }
    glPopMatrix(1);
}

/* v68: el huerto en toda la parcela: un marco de tablas y 4 surcos de tierra (las verduras) */
static int gardenLod(const Plant *p)
{
    f32 dx = p->x - gpx, dz = p->z - gpz, d2 = mulf32(dx, dx) + mulf32(dz, dz);
    return d2 < I2F(16 * 16) ? 0 : d2 < I2F(30 * 30) ? 1 : 2;     /* 0 cerca, 1 medio, 2 lejos */
}
static void drawPlot(const Plant *p)
{
    const v16 e = (v16)(I2F(PAD_HALF) - floattof32(0.12)), t = floattov16(0.12), h = floattov16(0.2);
    int k, lod;
    if (culled(p->x, p->z, PAD_HALF + 1)) return;
    lod = gardenLod(p);
    if (lod == 2) return;                                 /* de lejos basta con el color de la tierra */
    fogFor(p->x, p->z);
    glPushMatrix();
    glTranslatef32(p->x, p->gy, p->z);
    texBeginAny(GT_BARK);                                 /* marco de tablas alrededor */
    glPushMatrix(); glTranslatef32(0, 0, -e); drawBox(e, h, t, 17, 12, 7); glPopMatrix(1);
    glPushMatrix(); glTranslatef32(0, 0,  e); drawBox(e, h, t, 17, 12, 7); glPopMatrix(1);
    glPushMatrix(); glTranslatef32(-e, 0, 0); drawBox(t, h, e, 15, 10, 6); glPopMatrix(1);
    glPushMatrix(); glTranslatef32( e, 0, 0); drawBox(t, h, e, 15, 10, 6); glPopMatrix(1);
    texEnd();
    if (!FOOD_IS_FRUIT(p->food) || p->stage == 0) {      /* surcos (en el de frutas solo mientras esta vacio) */
        for (k = 0; k < 4; k++) {
            glPushMatrix();
            glTranslatef32(0, 0, I2F(-9 + 6 * k) / 2);
            drawBox(floattov16(5.3), floattov16(0.09), floattov16(0.6), 8, 5, 3);
            glPopMatrix(1);
        }
    }
    glPopMatrix(1);
}

/* El arbol del huerto (como los redondos de afuera) con sus frutas en la copa */
static void drawGardenTree(const Plant *p, f32 sc, int nFruit, int lod)
{
    int k;
    const unsigned char *c = foodCol[p->food];
    glPushMatrix();
    glTranslatef32(p->x, p->gy, p->z);
    glScalef32(sc, sc, sc);
    texBeginAny(GT_BARK);  drawBox(floattov16(0.26), floattov16(1.5), floattov16(0.26), 19, 12, 5);  texEnd();
    texBeginAny(GT_LEAF);  drawBlob(floattov16(1.25), floattov16(1.3), floattov16(2.4), floattov16(3.3), 10, 25, 5);  texEnd();
    if (lod == 0) {                                       /* cerca: una copita arriba para que se vea frondoso */
        texBeginAny(GT_LEAF);  drawBlob(floattov16(0.7), floattov16(2.9), floattov16(3.4), floattov16(3.9), 12, 26, 6);  texEnd();
    }
    for (k = 0; k < GARDEN_SPOTS && nFruit > 0; k++) {
        if (!GARDEN_HAS(p, k)) continue;
        glPushMatrix();
        glTranslatef32(gFruitPos[k][0] * 410, gFruitPos[k][1] * 410 - floattof32(0.12), gFruitPos[k][2] * 410);
        drawBox(floattov16(0.12), floattov16(0.24), floattov16(0.12), c[0], c[1], c[2]);
        glPopMatrix(1);
    }
    glPopMatrix(1);
}

static void drawGarden(const Plant *p)
{
    int k, lod, pr;
    if (p->stage == 0 || culled(p->x, p->z, PAD_HALF + 1)) return;
    lod = gardenLod(p);
    fogFor(p->x, p->z);
    pr = 4096;
    if (p->stage == 1) pr = clampi(((GARDEN_GROW - p->timer) * 4096) / GARDEN_GROW, 0, 4096);

    if (FOOD_IS_FRUIT(p->food)) {                         /* frutas: un arbol que crece hasta ser grande */
        if (p->stage == 1) drawGardenTree(p, mulf32(GTREE_SC, floattof32(0.25) + mulf32(pr, floattof32(0.75))), 0, lod);
        else drawGardenTree(p, GTREE_SC, lod == 2 ? 0 : p->count, lod);
        return;
    }
    /* verduras: 16 matas por toda la tierra */
    if (lod == 2) return;
    for (k = 0; k < GARDEN_SPOTS; k++) {
        f32 x, y, z;
        if (p->stage == 2 && !GARDEN_HAS(p, k)) continue;  /* ya cosechada */
        gardenPiece(p, k, &x, &y, &z);
        glPushMatrix();
        glTranslatef32(x, p->gy + floattof32(0.08), z);
        if (p->stage == 1) {
            drawPyramid(floattov16(0.14), 0, (v16)(floattof32(0.1) + mulf32(pr, floattof32(0.4))), 8, 24, 8);
        } else {
            const unsigned char *c = foodCol[p->food];
            if (lod == 0) drawBox(floattov16(0.14), floattov16(0.3), floattov16(0.14), c[0], c[1], c[2]);   /* la verdura asomando */
            drawPyramid(floattov16(0.3), floattov16(lod == 0 ? 0.25 : 0.0), floattov16(0.8), 7, 23, 7);    /* sus hojas */
        }
        glPopMatrix(1);
    }
}

/* v73: el pozo de la subida: aro de piedra, agua, dos postes, techito y una cubeta */
static void drawWell(void)
{
    f32 y;
    int k;
    if (culled(WELL_X, WELL_Z, 3)) return;
    fogFor(WELL_X, WELL_Z);
    y = terrainY(WELL_X, WELL_Z);
    glPushMatrix();
    glTranslatef32(WELL_X, y, WELL_Z);
    texBegin(GT_STONE, WELL_X, WELL_Z);
    for (k = 0; k < 4; k++) {                                             /* el aro: 4 muros (bajan para no flotar en la subida) */
        glPushMatrix();
        glRotateYi(ANG(90) * k);
        glTranslatef32(0, floattof32(0.1), floattof32(0.95));
        drawBox(floattov16(1.2), floattov16(0.9), floattov16(0.25), 20, 20, 19);
        glPopMatrix(1);
    }
    texEnd();
    glPushMatrix();                                                       /* el agua */
    glTranslatef32(0, floattof32(0.55), 0);
    drawBox(floattov16(0.72), floattov16(0.02), floattov16(0.72), 6, 16, 26);
    glPopMatrix(1);
    texBegin(GT_WOOD, WELL_X, WELL_Z);
    for (k = -1; k <= 1; k += 2) {                                        /* postes */
        glPushMatrix();
        glTranslatef32(k * floattof32(1.05), floattof32(1.0), 0);
        drawBox(floattov16(0.1), floattov16(1.25), floattov16(0.1), 18, 12, 6);
        glPopMatrix(1);
    }
    glPushMatrix();                                                       /* el palo de la cuerda */
    glTranslatef32(0, floattof32(1.75), 0);
    drawBox(floattov16(1.05), floattov16(0.06), floattov16(0.06), 16, 10, 5);
    glPopMatrix(1);
    boxTexSwap = 1;
    for (k = -1; k <= 1; k += 2) {                                        /* techito de dos aguas */
        glPushMatrix();
        glTranslatef32(0, floattof32(2.35), k * floattof32(0.5));
        glRotateXi(k * ANG(32));
        drawBox(floattov16(1.35), floattov16(0.05), floattov16(0.65), 25, 9, 7);
        glPopMatrix(1);
    }
    texEnd();
    glPushMatrix();                                                       /* la cubeta en la orilla */
    glTranslatef32(floattof32(0.55), floattof32(1.1), floattof32(0.6));
    drawBox(floattov16(0.16), floattov16(0.16), floattov16(0.16), 14, 18, 22);
    glPopMatrix(1);
    glPopMatrix(1);
}

/* v74: una flor de dos rombos cruzados (como las del pasto) */
static void decoFlower(f32 x, f32 y, f32 z, int c)
{
    static const unsigned char fc[4][3] = { { 31, 31, 28 }, { 31, 24, 6 }, { 29, 14, 22 }, { 22, 20, 31 } };
    const unsigned char *f = fc[c & 3];
    const v16 w = floattov16(0.13), cy = floattov16(0.42);
    glPushMatrix();
    glTranslatef32(x, y, z);
    glBegin(GL_QUADS);
    setColor(6, 18, 6);                                                   /* el tallo (una tira delgada) */
    glVertex3v16(-floattov16(0.02), 0, 0); glVertex3v16(floattov16(0.02), 0, 0); glVertex3v16(floattov16(0.02), cy, 0); glVertex3v16(-floattov16(0.02), cy, 0);
    setColor(f[0], f[1], f[2]);
    glVertex3v16(-w, cy, 0); glVertex3v16(0, cy - w, 0); glVertex3v16(w, cy, 0); glVertex3v16(0, cy + w, 0);
    setColor(f[0] - 3, f[1] - 3, f[2] - 3);
    glVertex3v16(0, cy, -w); glVertex3v16(0, cy - w, 0); glVertex3v16(0, cy, w); glVertex3v16(0, cy + w, 0);
    glEnd();
    glPopMatrix(1);
}
/* v74: jardinera de madera con tierra y flores. along = 1: larga en x; 0: larga en z */
static void drawPlanter(f32 px, f32 pz, int along, int seed)
{
    f32 y = terrainY(px, pz);
    int k;
    if (culled(px, pz, 3)) return;
    fogFor(px, pz);
    glPushMatrix();
    glTranslatef32(px, y, pz);
    texBegin(GT_WOOD, px, pz);  boxTexSwap = along;
    drawBox(along ? floattov16(2.4) : floattov16(0.6), floattov16(0.45), along ? floattov16(0.6) : floattov16(2.4), 22, 14, 7);
    texEnd();
    drawBox(along ? floattov16(2.2) : floattov16(0.45), floattov16(0.5), along ? floattov16(0.45) : floattov16(2.2), 11, 7, 4);   /* tierra */
    glPopMatrix(1);
    if (abs(px - gpx) > I2F(24) || abs(pz - gpz) > I2F(24)) return;      /* las flores solo de cerca */
    for (k = 0; k < 8; k++) {
        f32 o = floattof32(-1.9) + k * floattof32(0.54), s = (k & 1) ? floattof32(0.15) : -floattof32(0.15);
        decoFlower(px + (along ? o : s), y + floattof32(0.48), pz + (along ? s : o), seed + k * 3 + (k >> 1));
    }
}
static void drawTerraceDeco(void)
{
    f32 y;
    int k;
    TWO_SIDED(drawPlanter(I2F(-10), floattof32(98.5), 1, 0));                       /* v82: arriba de la escalera, a un lado */
    TWO_SIDED(drawPlanter(I2F(-49), I2F(104), 0, 1));                               /* v82: junto al muro del oeste */
    if (!culled(BENCH_X, BENCH_Z, 2)) {                                   /* la banca */
        y = terrainY(BENCH_X, BENCH_Z);
        fogFor(BENCH_X, BENCH_Z);
        glPushMatrix();
        glTranslatef32(BENCH_X, y, BENCH_Z);
        texBegin(GT_WOOD, BENCH_X, BENCH_Z);
        for (k = -1; k <= 1; k += 2) {
            glPushMatrix();
            glTranslatef32(k * floattof32(1.05), 0, 0);
            drawBox(floattov16(0.08), floattov16(0.42), floattov16(0.28), 14, 9, 4);
            glPopMatrix(1);
        }
        boxTexSwap = 1;
        glPushMatrix();
        glTranslatef32(0, floattof32(0.42), 0);
        drawBox(floattov16(1.25), floattov16(0.08), floattov16(0.32), 24, 16, 8);   /* asiento */
        glTranslatef32(0, floattof32(0.1), floattof32(0.3));
        drawBox(floattov16(1.25), floattov16(0.45), floattov16(0.05), 22, 14, 7);   /* respaldo (del lado del arbol) */
        glPopMatrix(1);
        texEnd();
        glPopMatrix(1);
    }
    if (!culled(CRATE_X, CRATE_Z, 2)) {                                   /* cajas y barril del mercado */
        y = terrainY(CRATE_X, CRATE_Z);
        fogFor(CRATE_X, CRATE_Z);
        glPushMatrix();
        glTranslatef32(CRATE_X, y, CRATE_Z);
        texBegin(GT_WOOD, CRATE_X, CRATE_Z);
        drawBox(floattov16(0.5), floattov16(0.9), floattov16(0.5), 23, 16, 8);
        glPushMatrix();
        glTranslatef32(floattof32(0.1), floattof32(0.9), floattof32(0.05));
        glRotateYi(ANG(18));
        drawBox(floattov16(0.38), floattov16(0.7), floattov16(0.38), 25, 18, 9);
        glPopMatrix(1);
        glPushMatrix();
        glTranslatef32(floattof32(0.3), 0, floattof32(1.25));
        drawBox(floattov16(0.45), floattov16(0.6), floattov16(0.45), 21, 14, 7);
        glPopMatrix(1);
        texEnd();
        if (abs(CRATE_X - gpx) < I2F(24) && abs(CRATE_Z - gpz) < I2F(24)) {   /* plorts de adorno en la caja de arriba */
            glPushMatrix();
            glTranslatef32(floattof32(0.1), floattof32(1.6), floattof32(0.05));
            drawBox(floattov16(0.16), floattov16(0.26), floattov16(0.16), 30, 14, 20);
            glTranslatef32(floattof32(0.22), 0, floattof32(0.12));
            drawBox(floattov16(0.14), floattov16(0.22), floattov16(0.14), 12, 18, 31);
            glPopMatrix(1);
        }
        glPopMatrix(1);
    }
}

static void drawMarket(void)
{
    static const u8 flash[3] = { 20, 31, 22 };           /* el anillo verde brilla al vender */
    if (culled(MKT_X, MKT_Z, 4)) return;
    fogFor(MKT_X, MKT_Z);
    glPushMatrix();
    glTranslatef32(MKT_X, terrainY(MKT_X, MKT_Z), MKT_Z);
    glRotateYi(MKT_ROT);
    DRAW_MESH(mercado, MERCADO, saleFlash > 0 ? flash : NULL);
    glPopMatrix(1);
}

static void drawMeshUV(const v16 (*V)[3], const u8 (*Q)[4], const u8 (*QC)[3], const t16 (*QUV)[4][2], int q0, int q1,
                       const u8 (*T)[3], const u8 (*TC)[3], const t16 (*TUV)[3][2], int t0, int t1)
{
    int f, k;
    glBegin(GL_QUADS);
    for (f = q0; f < q1; f++) {
        setColor(QC[f][0], QC[f][1], QC[f][2]);
        for (k = 0; k < 4; k++) { glTexCoord2t16(QUV[f - q0][k][0], QUV[f - q0][k][1]); glVertex3v16(V[Q[f][k]][0], V[Q[f][k]][1], V[Q[f][k]][2]); }
    }
    glEnd();
    glBegin(GL_TRIANGLES);
    for (f = t0; f < t1; f++) {
        setColor(TC[f][0], TC[f][1], TC[f][2]);
        for (k = 0; k < 3; k++) { glTexCoord2t16(TUV[f - t0][k][0], TUV[f - t0][k][1]); glVertex3v16(V[T[f][k]][0], V[T[f][k]][1], V[T[f][k]][2]); }
    }
    glEnd();
}

static void drawHouse(void)
{
    static const u8 glow[3] = { 31, 28, 10 };            /* las ventanas de noche */
    if (culled(HOUSE_X, HOUSE_Z, 9)) return;
    fogFor(HOUSE_X, HOUSE_Z);
    glPushMatrix();
    glTranslatef32(HOUSE_X, terrainY(HOUSE_X, HOUSE_Z), HOUSE_Z);
    drawMesh(casa_V, casa_Q, casa_QC, CASA_QTX, casa_T, casa_TC, CASA_TTX, CASA_NQ, CASA_NT, NULL);
    texBegin(GT_WOOD, HOUSE_X, HOUSE_Z);                 /* v55: puerta de madera (de lejos, color liso) */
    drawMeshUV(casa_V, casa_Q, casa_QC, casa_QUV, CASA_QTX, CASA_QHI, casa_T, casa_TC, casa_TUV, CASA_TTX, CASA_THI);
    texEnd();
    {
        int savedLight = lightK;
        if (skyT < 22) lightK = 32;                       /* de noche las ventanas brillan (sin la sombra de la noche) */
        drawMesh(casa_V, casa_Q + CASA_QHI, casa_QC + CASA_QHI, CASA_NQ - CASA_QHI,
                 casa_T + CASA_THI, casa_TC + CASA_THI, CASA_NT - CASA_THI, 0, 0, skyT < 22 ? glow : NULL);
        lightK = savedLight;
    }
    glPopMatrix(1);
}

/* Marco de salida al Llanuras Slime: dos postes y un travesano que cruzan todo el paso */
/* v49: el paso a La Canada. Cerrado: porton de madera y letrero con el precio. Abierto: solo dos postes.
 * v72: lo mismo sirve para los 4 portones (los dos de La Canada y los dos de El Mirador): todos cruzan un paso de 8 en x = gx. */
static void drawExpGate(f32 gx, int gz0, int gz1, int open)
{
    f32 gz = I2F((gz0 + gz1) / 2);
    int k;
    if (culled(gx, gz, 8)) return;
    fogFor(gx, gz);
    glPushMatrix();
    glTranslatef32(gx, terrainY(gx, gz), gz);
    for (k = -1; k <= 1; k += 2) {                                        /* postes a los lados */
        glPushMatrix();
        glTranslatef32(0, 0, k * I2F((gz1 - gz0) / 2));
        texBegin(GT_WOOD, gx, gz);
        drawBox(floattov16(0.3), floattov16(3.0), floattov16(0.3), 18, 12, 6);
        texEnd();
        glPopMatrix(1);
    }
    glPushMatrix();                                                       /* travesano de arriba */
    glTranslatef32(0, floattof32(2.8), 0);
    texBegin(GT_WOOD, gx, gz);  boxTexSwap = 1;
    drawBox(floattov16(0.25), floattov16(0.3), floattov16(4.3), 26, 12, 8);
    texEnd();
    glPopMatrix(1);
    if (!open) {                                                          /* tablas del porton */
        texBegin(GT_WOOD, gx, gz);  boxTexSwap = 1;
        for (k = 0; k < 3; k++) {
            glPushMatrix();
            glTranslatef32(0, floattof32(0.35 + 0.75 * k), 0);
            drawBox(floattov16(0.12), floattov16(0.45), floattov16(3.8), 19, 13, 7);
            glPopMatrix(1);
        }
        glPushMatrix();                                                   /* tabla cruzada (X) */
        glTranslatef32(-floattof32(0.15), floattof32(1.2), 0);
        glRotateXi(ANG(22));
        drawBox(floattov16(0.1), floattov16(0.25), floattov16(3.6), 14, 9, 4);
        glPopMatrix(1);
        texEnd();
    }
    glPopMatrix(1);
}
/* el letrero de "se vende" (side: de que lado se lee, -1 = desde el oeste, 1 = desde el este) */
static void drawExpSign(f32 sx, f32 sz, int side)
{
    if (culled(sx, sz, 2)) return;
    fogFor(sx, sz);
    glPushMatrix();
    glTranslatef32(sx, terrainY(sx, sz), sz);
    texBegin(GT_WOOD, sx, sz);
    drawBox(floattov16(0.1), floattov16(1.3), floattov16(0.1), 16, 11, 6);
    glTranslatef32(0, floattof32(1.2), 0);
    boxTexSwap = 1;
    drawBox(floattov16(0.08), floattov16(0.7), floattov16(0.75), 28, 22, 13);
    texEnd();
    glTranslatef32(side * floattof32(0.1), floattof32(0.2), 0);
    drawBox(floattov16(0.02), floattov16(0.3), floattov16(0.5), 8, 26, 10); /* una franja verde: "se vende" */
    glPopMatrix(1);
}
/* v72: el mirador de madera en lo alto de la loma: piso, barandal, un catalejo y una bandera */
static void drawLookout(void)
{
    f32 lx = I2F(MIR_LOOK_X), lz = I2F(MIR_LOOK_Z), ly;
    int k;
    if (culled(lx, lz, 6)) return;
    ly = terrainY(lx, lz);
    fogFor(lx, lz);
    glPushMatrix();
    glTranslatef32(lx, ly, lz);
    texBegin(GT_WOOD, lx, lz);
    glPushMatrix();                                                       /* el piso de tablas */
    glTranslatef32(0, floattof32(0.1), 0);
    boxTexSwap = 1;
    drawBox(floattov16(2.4), floattov16(0.2), floattov16(2.4), 24, 17, 10);
    glPopMatrix(1);
    for (k = 0; k < 4; k++) {                                             /* postes de las esquinas */
        glPushMatrix();
        glTranslatef32((k & 1) ? floattof32(2.2) : -floattof32(2.2), 0, (k & 2) ? floattof32(2.2) : -floattof32(2.2));
        drawBox(floattov16(0.15), floattov16(1.3), floattov16(0.15), 18, 12, 6);
        glPopMatrix(1);
    }
    for (k = 0; k < 3; k++) {                                             /* barandal (el lado este queda abierto: por ahi se sube) */
        glPushMatrix();
        if (k == 0)      { glTranslatef32(-floattof32(2.2), floattof32(1.1), 0);  drawBox(floattov16(0.08), floattov16(0.12), floattov16(2.2), 26, 18, 9); }
        else             { glTranslatef32(0, floattof32(1.1), (k == 1) ? -floattof32(2.2) : floattof32(2.2));  boxTexSwap = 1;
                           drawBox(floattov16(2.2), floattov16(0.12), floattov16(0.08), 26, 18, 9); }
        glPopMatrix(1);
    }
    texEnd();
    glPushMatrix();                                                       /* el catalejo: tripie y tubo mirando al mar */
    glTranslatef32(-floattof32(1.3), 0, 0);
    drawBox(floattov16(0.07), floattov16(1.1), floattov16(0.07), 10, 8, 6);
    glTranslatef32(0, floattof32(1.15), 0);
    glRotateZi(ANG(12));
    drawBox(floattov16(0.6), floattov16(0.13), floattov16(0.13), 24, 20, 6);
    glTranslatef32(-floattof32(0.6), 0, 0);
    drawBox(floattov16(0.05), floattov16(0.17), floattov16(0.17), 8, 18, 26);
    glPopMatrix(1);
    glPushMatrix();                                                       /* la bandera */
    glTranslatef32(floattof32(2.2), 0, floattof32(2.2));
    drawBox(floattov16(0.06), floattov16(3.4), floattov16(0.06), 26, 26, 24);
    glTranslatef32(0, floattof32(3.0), floattof32(0.6));
    drawBox(floattov16(0.03), floattov16(0.35), floattov16(0.6), 6, 24, 20);
    glPopMatrix(1);
    glPopMatrix(1);
}
static void drawCanadaGate(void)
{
    drawExpGate(I2F(RANCH_X1 + WALL_M), CAN_GZ0, CAN_GZ1, expOpen & EXP_CANADA);
    drawExpGate(I2F(CAN_X1 + WALL_M), CEX_Z0, CEX_Z1, expOpen & EXP_CANADA);          /* v72: salida al Denso Verde */
    drawExpGate(I2F(RANCH_X0 - WALL_M), MIR_GZ0, MIR_GZ1, expOpen & EXP_MIRADOR);     /* v72: El Mirador */
    drawExpGate(I2F(MIR_X0 - WALL_M), MEX_Z0, MEX_Z1, expOpen & EXP_MIRADOR);         /* v72: salida a La Playa */
    if (!(expOpen & EXP_CANADA))  drawExpSign(CAN_SIGN_X, CAN_SIGN_Z, -1);
    if (!(expOpen & EXP_MIRADOR)) drawExpSign(MIR_SIGN_X, MIR_SIGN_Z, 1);
    drawLookout();
}

/* v52: entrada del rancho mas vistosa: bases de piedra, postes de madera con remate,
 * dos travesanos con diagonales, letrero colgando, un slime de adorno arriba y matas con flores. */
/* v83: LA ESCALERA DE MADERA a la casa (como el original). El suelo de abajo es una rampa lisa
 * (para caminar); encima se dibujan STAIR_N escalones: cada uno con su tabla de arriba y su frente,
 * mas dos vigas a los lados. El escalon k va de z = 84 + 1.5k a 84 + 1.5(k+1), a 0.5(k+1) de alto. */
static void drawStairs(void)
{
    const f32 cx = I2F(STAIR_X0 + STAIR_X1) / 2, cz = I2F(90);
    const v16 hw = (v16)((I2F(STAIR_X1 - STAIR_X0) / 2 - floattof32(0.4)) / 2);   /* medio ancho (sin las vigas), a la mitad */
    int k;
    if (culled(cx, cz, 9)) return;
    fogFor(cx, cz);
    glPushMatrix();
    glTranslatef32(cx, terrainY(cx, I2F(83)), I2F(84));                         /* desde el pie de la subida */
    texBegin(GT_WOOD, cx, cz);
    glPushMatrix();
    glScalef32(I2F(2), I2F(2), I2F(2));                 /* v16 solo llega a 8: se dibuja a la mitad y se escala x2 */
    glBegin(GL_QUADS);
    for (k = 0; k < STAIR_N; k++) {
        v16 z0 = (v16)(k * floattov16(0.75)), z1 = (v16)(z0 + floattov16(0.75));
        v16 y0 = (v16)(k * floattov16(0.25)), y1 = (v16)(y0 + floattov16(0.25) + 20);
        setColor((k & 1) ? 22 : 20, (k & 1) ? 14 : 13, 7);                        /* tabla de arriba */
        glTexCoord2t16(0, 0);                         glVertex3v16(-hw, y1, z1);
        glTexCoord2t16(inttot16(64), 0);              glVertex3v16(hw, y1, z1);
        glTexCoord2t16(inttot16(64), inttot16(32));   glVertex3v16(hw, y1, z0);
        glTexCoord2t16(0, inttot16(32));              glVertex3v16(-hw, y1, z0);
        setColor(11, 6, 3);                                                         /* el frente (mas oscuro) */
        glTexCoord2t16(0, 0);                         glVertex3v16(-hw, y1, z0);
        glTexCoord2t16(inttot16(64), 0);              glVertex3v16(hw, y1, z0);
        glTexCoord2t16(inttot16(64), inttot16(16));   glVertex3v16(hw, y0, z0);
        glTexCoord2t16(0, inttot16(16));              glVertex3v16(-hw, y0, z0);
    }
    glEnd();
    glPopMatrix(1);
    for (k = -1; k <= 1; k += 2) {                                                  /* vigas de los lados (inclinadas) */
        glPushMatrix();
        glTranslatef32(k * (2 * (f32)hw + floattof32(0.2)), floattof32(1.75), floattof32(6.0));
        glRotateXi((-(int)ANG(18.4)) & 0x7FFF);
        drawBox(floattov16(0.2), floattov16(0.6), floattov16(6.3), 14, 9, 5);
        glPopMatrix(1);
    }
    texEnd();
    glPopMatrix(1);
}

static void drawGate(void)
{
    f32 gz = I2F(RANCH_Z0 - 1);
    int k, near;
    const f32 gx = I2F(EXIT_X);                                         /* v83: la salida se movio a la izquierda */
    if (culled(gx, gz, 10)) return;
    near = abs(gpz - gz) < I2F(20) && abs(gpx - gx) < I2F(24);         /* los adornos chicos solo de cerca */
    fogFor(gx, gz);

    glPushMatrix();
    glTranslatef32(gx, terrainY(gx, gz), gz);

    for (k = -1; k <= 1; k += 2) {
        f32 px = k * (I2F(GATE_HALF) + floattof32(0.3));
        glPushMatrix();
        glTranslatef32(px, 0, 0);
        texBegin(GT_STONE, px, gz);                                     /* base de piedra */
        drawBox(floattov16(0.85), floattov16(1.1), floattov16(0.85), 20, 20, 19);
        glTranslatef32(0, floattof32(1.1), 0);
        if (near) drawBox(floattov16(0.95), floattov16(0.18), floattov16(0.95), 24, 24, 22);
        texEnd();
        glTranslatef32(0, floattof32(0.18), 0);
        texBegin(GT_WOOD, px, gz);                                      /* poste */
        drawBox(floattov16(0.42), floattov16(4.2), floattov16(0.42), 20, 13, 7);
        texEnd();
        glTranslatef32(0, floattof32(4.2), 0);
        drawPyramid(floattov16(0.55), 0, floattov16(0.6), 8, 22, 12);   /* remate verde */
        glPopMatrix(1);
        if (!near) continue;

        glPushMatrix();                                                 /* matas con flores junto a la base */
        glTranslatef32(px + k * floattof32(1.5), 0, -floattof32(0.6));
        drawBox(floattov16(0.6), floattov16(0.55), floattov16(0.45), 7, 18, 6);
        glTranslatef32(0, floattof32(0.55), 0);
        drawBox(floattov16(0.12), floattov16(0.12), floattov16(0.12), k > 0 ? 31 : 30, k > 0 ? 16 : 26, k > 0 ? 24 : 8);
        glTranslatef32(floattof32(0.35), 0, floattof32(0.2));
        drawBox(floattov16(0.1), floattov16(0.1), floattov16(0.1), 28, 28, 30);
        glPopMatrix(1);
    }

    texBegin(GT_WOOD, gx, gz);
    boxTexSwap = 1;                                                     /* tablas acostadas: veta a lo largo */
    glPushMatrix();                                                     /* travesano de arriba */
    glTranslatef32(0, floattof32(4.85), 0);
    drawBox(floattov16(8.2), floattov16(0.55), floattov16(0.32), 22, 14, 7);
    glPopMatrix(1);
    glPushMatrix();                                                     /* travesano de abajo */
    glTranslatef32(0, floattof32(4.05), 0);
    drawBox(floattov16(7.4), floattov16(0.28), floattov16(0.22), 18, 11, 6);
    glPopMatrix(1);
    for (k = -1; k <= 1; k += 2) {                                      /* diagonales en las esquinas */
        glPushMatrix();
        glTranslatef32(k * floattof32(6.4), floattof32(3.55), 0);
        glRotateZi((k > 0 ? -ANG(40) : ANG(40)) & 0x7FFF);
        drawBox(floattov16(0.95), floattov16(0.2), floattov16(0.16), 18, 11, 6);
        glPopMatrix(1);
    }
    texEnd();

    glPushMatrix();                                                     /* letrero colgando */
    glTranslatef32(0, floattof32(2.65), 0);
    for (k = -1; k <= 1 && near; k += 2) {                              /* cadenitas */
        glPushMatrix();
        glTranslatef32(k * floattof32(1.3), floattof32(1.1), 0);
        drawBox(floattov16(0.04), floattov16(0.32), floattov16(0.04), 10, 10, 11);
        glPopMatrix(1);
    }
    texBegin(GT_WOOD, gx, gz);
    boxTexSwap = 1;
    drawBox(floattov16(1.8), floattov16(1.1), floattov16(0.12), 28, 21, 11);
    texEnd();
    glTranslatef32(0, floattof32(0.3), -floattof32(0.13));
    drawBox(floattov16(1.45), floattov16(0.5), floattov16(0.02), 8, 24, 12);    /* franja verde */
    glPopMatrix(1);

    if (near) {
    glPushMatrix();                                                     /* un slime de adorno arriba del todo */
    glTranslatef32(0, floattof32(5.4), 0);
    glScalef32(floattof32(1.2), floattof32(1.2), floattof32(1.2));
    glRotateYi(ANG(180));
    drawSlimeModel(0, tick * 300);
    glPopMatrix(1);
    }

    glPopMatrix(1);
}

static void drawPod(v16 x, int lod, int fl);
static void drawMachWindow(v16 x, int kind, int amt, int max);
/* v79: la boquilla del depositador del huerto i con su ventanita (lod 0 = modelo de Emi, 1 = simple) */
static void drawGardenPod(int i, int lod)
{
    const Plant *gp = &plants[i * SPOTS_PER];
    int amt = 0;
    glPushMatrix();
    glTranslatef32(I2F(plotCX[i]), 0, I2F(plotCZ[i]) - plotFl(i) * BTN_DZ);
    if (plotFl(i) < 0) glRotateYi(ANG(180));              /* v85: mirando al sur */
    drawPod(0, lod, 0);
    if (lod == 2) { glPopMatrix(1);  return; }
    if (gp->stage == 2) amt = gp->count;                  /* la barrita: lo que queda por cosechar */
    else if (gp->stage == 1) amt = clampi(((GARDEN_GROW - gp->timer) * GARDEN_SPOTS) / GARDEN_GROW, 1, GARDEN_SPOTS);   /* o lo que lleva crecido */
    drawMachWindow(0, ITEM_FOOD0 + gp->food, amt, GARDEN_SPOTS);
    glPopMatrix(1);
}

/* Base cuadrada de una parcela + poste con boton verde (amarillo al activarlo) */
static void drawPad(int i)
{
    f32 cx = I2F(plotCX[i]), cz = I2F(plotCZ[i]);
    int lit = (menuPlot == i || nearPlot == i);

    glPushMatrix();
    glTranslatef32(cx, 0, cz);
    glTranslatef32(0, 0, -plotFl(i) * BTN_DZ);           /* poste del boton (v85: al sur si la parcela mira al sur) */
    if (plotFl(i) < 0) glRotateYi(ANG(180));
    if (plotType[i] == PLOT_GARDEN) {                    /* v68: depositador como las otras boquillas azules (version de pocos poligonos) */
        if (!machState[MF_GARDEN0 + i]) drawPod(0, 2, 0);  /* v79: de cerca va despues de los slimes (drawGardenPod) */
        glTranslatef32(0, floattof32(1.4), 0);           /* el boton del menu arriba */
        drawBox(floattov16(0.16), floattov16(0.1), floattov16(0.16), lit ? 31 : 6, lit ? 29 : 27, lit ? 6 : 8);
    } else {
        drawBox(floattov16(0.12), floattov16(0.8), floattov16(0.12), 12, 12, 14);
        glTranslatef32(0, floattof32(0.8), 0);
        if (lit) drawBox(floattov16(0.22), floattov16(0.14), floattov16(0.22), 31, 29, 6);
        else     drawBox(floattov16(0.22), floattov16(0.14), floattov16(0.22), 6, 27, 8);
    }
    glPopMatrix(1);
}

/* Un lado de la barrera de energia: panel translucido (along = 1: a lo largo de x) */
static void drawBarrierSide(int cx, int cz, int along, v16 top, int coop)
{
    /* v43: en vez de una pared entera, franjas horizontales con huecos. En la DS la pared
     * translucida casi no dejaba ver adentro estando cerca; por los huecos se ve todo. */
    const v16 h = (v16)I2F(PAD_HALF);
    f32 fx = I2F(cx), fz = I2F(cz);
    int n = (top > floattov16(3.0)) ? 6 : 4, k;
    v16 step = (v16)(top / n), bh = (v16)(step * 2 / 5);

    if (culled(fx, fz, PAD_HALF + 1)) return;
    glPushMatrix();
    glTranslatef32(fx, 0, fz);
    glBegin(GL_QUADS);
    for (k = 0; k < n; k++) {
        v16 y0 = (v16)(step * k + step - bh), y1 = (v16)(step * (k + 1));
        if (coop) setColor(20 + k, 16 + k, 5); else setColor(6 + k * 2, 22 + k, 24 + k);
        if (along) { glVertex3v16(-h, y0, 0); glVertex3v16(h, y0, 0); glVertex3v16(h, y1, 0); glVertex3v16(-h, y1, 0); }
        else       { glVertex3v16(0, y0, -h); glVertex3v16(0, y0, h); glVertex3v16(0, y1, h); glVertex3v16(0, y1, -h); }
    }
    glEnd();
    glPopMatrix(1);
}

/* Pilar brillante en una esquina del corral */
static void drawBarrierPost(int x, int z, int tall)
{
    glPushMatrix();
    glTranslatef32(I2F(x), 0, I2F(z));
    drawBox(floattov16(0.2), tall ? floattov16(6.2) : floattov16(2.5), floattov16(0.2), 9, 11, 12);
    glTranslatef32(0, floattof32(0.3), 0);
    { int sl = lightK;  lightK = 32;                    /* v82: el neon brilla tambien de noche */
      drawBox(floattov16(0.23), floattov16(1.9), floattov16(0.07), 22, 31, 8);   /* franja de neon */
      lightK = sl; }
    glPopMatrix(1);
}

/* v53: anillo de 8 lados en la cara de enfrente (z fija), de radio r0 (adentro) a r1 (afuera); r0 = 0 es un disco */
static void drawOctRing(v16 x, v16 y, v16 z, v16 r0, v16 r1, int r, int g, int b)
{
    static const short oc[9] = { 4096, 2896, 0, -2896, -4096, -2896, 0, 2896, 4096 };   /* coseno cada 45 grados */
    int k;
    glBegin(GL_QUADS);
    setColor(r, g, b);
    for (k = 0; k < 8; k++) {
        int c0 = oc[k], s0 = oc[(k + 6) & 7], c1 = oc[k + 1], s1 = oc[(k + 7) & 7];
        glVertex3v16(x + ((r0 * c0) >> 12), y + ((r0 * s0) >> 12), z);
        glVertex3v16(x + ((r1 * c0) >> 12), y + ((r1 * s0) >> 12), z);
        glVertex3v16(x + ((r1 * c1) >> 12), y + ((r1 * s1) >> 12), z);
        glVertex3v16(x + ((r0 * c1) >> 12), y + ((r0 * s1) >> 12), z);
    }
    glEnd();
}

/* Una boquilla como la del mercado: borde oscuro, anillo verde y el hueco */
static void drawNozzle(v16 x, v16 y, v16 z)
{
    const v16 w = floattov16(0.38);                           /* el borde oscuro: un solo cuadro (ahorra poligonos) */
    glBegin(GL_QUADS);
    setColor(5, 4, 3);
    glVertex3v16(x - w, y - w, z);  glVertex3v16(x + w, y - w, z);
    glVertex3v16(x + w, y + w, z);  glVertex3v16(x - w, y + w, z);
    glEnd();
    drawOctRing(x, y, z - floattov16(0.02), floattov16(0.20), floattov16(0.32), 8, 22, 11);
}

/* Pantallita encima de la boquilla con lo que guarda: el icono de su color y una barrita de cuanto lleva */
#define WIN_Y0  floattof32(1.50)
#define WIN_Z   (-floattov16(0.12))
static void drawMachWindow(v16 x, int kind, int amt, int max)
{
    const v16 z = WIN_Z, w = floattov16(0.24), y0 = (v16)WIN_Y0, y1 = (v16)(WIN_Y0 + floattof32(0.36));
    glPolyFmt(POLY_2CARAS);                                  /* v78: ventanita plana */
    glBegin(GL_QUADS);
    setColor(5, 4, 3);                                        /* el marco (un poco mas grande, detras) */
    glVertex3v16(x - w - floattov16(0.04), y0 - floattov16(0.04), z + floattov16(0.01));  glVertex3v16(x + w + floattov16(0.04), y0 - floattov16(0.04), z + floattov16(0.01));
    glVertex3v16(x + w + floattov16(0.04), y1 + floattov16(0.04), z + floattov16(0.01));  glVertex3v16(x - w - floattov16(0.04), y1 + floattov16(0.04), z + floattov16(0.01));
    setColor(3, 6, 8);                                        /* el vidrio */
    glVertex3v16(x - w, y0, z);  glVertex3v16(x + w, y0, z);
    glVertex3v16(x + w, y1, z);  glVertex3v16(x - w, y1, z);
    if (amt > 0) {                                            /* la barrita */
        v16 bx = x - w + floattov16(0.03) + (v16)(((w * 2 - floattov16(0.06)) * amt) / max);
        setColor(10, 28, 12);
        glVertex3v16(x - w + floattov16(0.03), y0 + floattov16(0.03), z - floattov16(0.01));  glVertex3v16(bx, y0 + floattov16(0.03), z - floattov16(0.01));
        glVertex3v16(bx, y0 + floattov16(0.08), z - floattov16(0.01));                       glVertex3v16(x - w + floattov16(0.03), y0 + floattov16(0.08), z - floattov16(0.01));
    }
    glEnd();
    if (amt > 0) {                                            /* el icono: un cubito del color de lo guardado */
        const unsigned char *c;
        int r, g, b;
        if (IS_PLORT(kind)) { r = slimeCol[kind - ITEM_PLORT0][0];  g = slimeCol[kind - ITEM_PLORT0][1];  b = slimeCol[kind - ITEM_PLORT0][2]; }
        else { c = foodCol[kind - ITEM_FOOD0];  r = c[0];  g = c[1];  b = c[2]; }
        glBegin(GL_QUADS);                                    /* un cuadrito, para no gastar */
        setColor(r, g, b);
        glVertex3v16(x - floattov16(0.09), (v16)(WIN_Y0 + floattof32(0.12)), z - floattov16(0.02));  glVertex3v16(x + floattov16(0.09), (v16)(WIN_Y0 + floattof32(0.12)), z - floattov16(0.02));
        glVertex3v16(x + floattov16(0.09), (v16)(WIN_Y0 + floattof32(0.31)), z - floattov16(0.02));  glVertex3v16(x - floattov16(0.09), (v16)(WIN_Y0 + floattof32(0.31)), z - floattov16(0.02));
        glEnd();
    }
    glPolyFmt(POLY_OPACO);
}

/* v79: todas las boquillas a menos de MACH_FULL (maquinas de los corrales, depositadores de los huertos y
 * la del taller) se dibujan con el modelo de Emi, despues de los slimes. planDetail les aparta el modelo
 * completo de la mas cercana a la mas lejana mientras quepa; las que no quepan van simples.
 * Mas lejos de MACH_FULL (= MACH_LOD) van de lejos: la caja azul y gris con el aro verde. */
#define MF_MAX      24                                     /* cuantas pueden ir de cerca a la vez */
static short machList[MF_MAX];                            /* las cercanas, de la mas cercana a la mas lejana */
static int machN = 0, machDeferNow = 0, machFirstNear = 0;
#define MACH_FIRST  9                                      /* v79: la mas cercana, si esta a menos de esto, va completa antes que mejorar slimes */
static void drawMachine(int p, int m);
static void drawGardenPod(int i, int lod);
#define POD_LOW_P   17                                     /* v78: la boquilla simple con la forma del modelo de Emi */
#define POD_FAR_P   5                                      /* v79: la de lejos (caja y aro) */
#define MACH_SIMPLE 11                                     /* v79: si no cabe la completa: simple hasta aqui, de lejos mas alla */
/* v79: con culling la DS guarda ~la mitad del modelo (medido: 48%); se aparta 5/8 por si acaso */
#define POD_FULL_P  (BOQ_POLYS * 5 / 8 + 4)
static int machPods(int id) { return (id < TALLER_MID && (id & 1)) ? 2 : 1; }
static void machPos(int id, f32 *x, f32 *z)
{
    if (id == TALLER_MID) { *x = TPOD_X;  *z = TPOD_Z; }
    else if (id >= MF_GARDEN0) { *x = I2F(plotCX[id - MF_GARDEN0]);  *z = I2F(plotCZ[id - MF_GARDEN0]) - plotFl(id - MF_GARDEN0) * BTN_DZ; }
    else { *x = machX(id >> 1, id & 1);  *z = machZ(id >> 1); }
}
static void machPickFull(void)
{
    int id, k;
    int dist[MF_MAX];
    machN = 0;  machFirstNear = 0;
    for (id = 0; id < MF_IDS; id++) {
        f32 x, z, dx, dz;
        int d;
        machState[id] = 0;
        if (id < TALLER_MID) { if (!hasMach(id >> 1, id & 1)) continue; }
        else if (id >= MF_GARDEN0) { if (plotType[id - MF_GARDEN0] != PLOT_GARDEN || PLOT_LOCKED(id - MF_GARDEN0)) continue; }
        machPos(id, &x, &z);
        dx = (x - gpx) >> 8;  dz = (z - gpz) >> 8;            /* en 1/16 */
        if (abs(dx) > MACH_FULL * 16 || abs(dz) > MACH_FULL * 16) continue;
        d = dx * dx + dz * dz;
        if (d > MACH_FULL * MACH_FULL * 256) continue;
        if (culled(x, z, 2)) continue;
        if (machN == MF_MAX && d >= dist[MF_MAX - 1]) continue;
        if (machN == MF_MAX) { machState[machList[MF_MAX - 1]] = 0;  machN--; }
        for (k = machN; k > 0 && dist[k - 1] > d; k--) { dist[k] = dist[k - 1];  machList[k] = machList[k - 1]; }
        dist[k] = d;  machList[k] = (short)id;  machN++;
        machState[id] = (d > MACH_SIMPLE * MACH_SIMPLE * 256) ? 3 : 1;
    }
    machFirstNear = machN > 0 && dist[0] <= MACH_FIRST * MACH_FIRST * 256;
}
/* Cuantas boquillas cercanas hay (cada recolector cuenta 2) */
static int machBaseP(int id) { return machPods(id) * (machState[id] == 3 ? POD_FAR_P : POD_LOW_P); }
static int machUpP(int id)   { return machPods(id) * POD_FULL_P - machBaseP(id); }
static int machNearPods(void) { int k, n = 0; for (k = 0; k < machN; k++) n += machBaseP(machList[k]); return n; }   /* lo que cuestan las cercanas sin mejorar */

/* Las boquillas cercanas, despues de los slimes */
static void drawMachineFull(void)
{
    int k;
    machDeferNow = 1;
    for (k = 0; k < machN; k++) {
        int id = machList[k], lod = machState[id] == 2 ? 0 : machState[id] == 1 ? 1 : 2;
        if (id == TALLER_MID) {                           /* v56: la boquilla del taller */
            fogFor(TPOD_X, TPOD_Z);
            glPushMatrix();
            glTranslatef32(TPOD_X, terrainY(TALLER_X, TALLER_Z) + floattof32(0.18), TPOD_Z);
            drawPod(0, lod, tallerFlash > 0);
            glPopMatrix(1);
        } else if (id >= MF_GARDEN0) {                    /* v79: el depositador del huerto */
            int i = id - MF_GARDEN0;
            f32 cx = I2F(plotCX[i]), cz = I2F(plotCZ[i]);
            fogFor(cx, cz);
            glPushMatrix();
            glTranslatef32(0, terrainY(cx, cz), 0);
            drawGardenPod(i, lod);
            glPopMatrix(1);
        } else {
            int p = id >> 1;
            f32 cx = I2F(plotCX[p]), cz = I2F(plotCZ[p]);
            fogFor(machX(p, id & 1), machZ(p));
            glPushMatrix();
            glTranslatef32(0, terrainY(cx, cz), 0);
            drawMachine(p, id & 1);
            glPopMatrix(1);
        }
    }
    machDeferNow = 0;
}

/* Una boquilla en (x, 0, 0): lod 0 = el modelo de Emi, 1 = simple, 2 = de lejos.
 * v78: la simple ya no son cajas: copia la forma y los colores del modelo de Emi (cuerpo de 6 lados
 * gris claro con la base azul, frente oscuro y el aro verde) para que el cambio de modelo casi no se note. */
static const v16 POD_R[3] = { floattov16(0.50), floattov16(0.58), floattov16(0.47) };
static const v16 POD_Y[3] = { floattov16(0.00), floattov16(0.28), floattov16(1.45) };
#define POD_SZ  floattov16(0.92)                           /* el modelo es un poco mas angosto de adelante */
#define PODV(k, i)  (v16)((HZ[i] * POD_R[k]) >> 12), POD_Y[k], (v16)(((HX[i] * POD_R[k]) >> 12) * POD_SZ >> 12)
static void podBand(int k, int k2, int r, int g, int b)    /* tira de 6 lados (14 vertices) */
{
    int i;
    glBegin(GL_QUAD_STRIP);
    for (i = 0; i <= 6; i++) {
        int m = i % 6, sh = (m == 1 || m == 2) ? 100 : (m == 0 || m == 3) ? 84 : 70;   /* luz de un lado */
        setColor(SH(r, sh), SH(g, sh), SH(b, sh));
        glVertex3v16(PODV(k2, m));  glVertex3v16(PODV(k, m));      /* v78: hacia afuera */
    }
    glEnd();
}
/* Caja sin tapa (solo los 4 lados) */
/* De lejos: los 4 lados de una caja, azul abajo y gris arriba (degradado: 4 poligonos) */
static void drawPodFar(v16 hx)
{
    const v16 h = floattov16(1.45), hz = floattov16(0.5);
    int k;
    glBegin(GL_QUADS);
    for (k = 0; k < 4; k++) {
        int sh = (k < 2) ? 86 : 72;
        v16 ax = k < 2 ? -hx : (k == 2 ? hx : -hx), bx = k < 2 ? hx : ax;
        v16 az = k < 2 ? (k ? -hz : hz) : -hz, bz = k < 2 ? az : hz;
        if (k == 1 || k == 2) { v16 t = ax; ax = bx; bx = t; t = az; az = bz; bz = t; }   /* v78: todas hacia afuera */
        setColor(SH(6, sh), SH(10, sh), SH(17, sh));
        glVertex3v16(ax, 0, az);  glVertex3v16(bx, 0, bz);
        setColor(SH(20, sh), SH(19, sh), SH(17, sh));
        glVertex3v16(bx, h, bz);  glVertex3v16(ax, h, az);
    }
    glEnd();
}
/* Un cuadro del frente (placa, aro o hoyo) */
static void podFaceAt(v16 x, v16 h, v16 dz)
{
    const v16 z = (v16)(-floattov16(0.54) - dz), cy = floattov16(0.88);
    glVertex3v16(x - h, cy - h, z);  glVertex3v16(x - h, cy + h, z);  glVertex3v16(x + h, cy + h, z);  glVertex3v16(x + h, cy - h, z);   /* v78: mira hacia -z */
}
#define podFace(h, dz)  podFaceAt(0, h, dz)
static void drawPod(v16 x, int lod, int fl)
{
    static const u8 hiOn[3] = { 18, 31, 16 };             /* el verde brilla al apretar el boton */
    glPushMatrix();
    glTranslatef32(x, 0, 0);
    if (lod == 0) DRAW_MESH(boq, BOQ, fl ? hiOn : NULL);
    else if (lod == 1) {                                  /* 17 poligonos */
        podBand(0, 1, 6, 10, 17);                         /* la base azul */
        podBand(1, 2, 20, 19, 17);                        /* el cuerpo gris claro */
        glBegin(GL_QUADS);
        setColor(23, 22, 20);                             /* la tapa (el hexagono en dos cuadros) */
        glVertex3v16(PODV(2, 0));  glVertex3v16(PODV(2, 1));  glVertex3v16(PODV(2, 2));  glVertex3v16(PODV(2, 3));
        glVertex3v16(PODV(2, 3));  glVertex3v16(PODV(2, 4));  glVertex3v16(PODV(2, 5));  glVertex3v16(PODV(2, 0));
        setColor(6, 5, 4);            podFace(floattov16(0.40), 0);         /* el frente: placa oscura, aro verde y el hoyo */
        if (fl) setColor(hiOn[0], hiOn[1], hiOn[2]); else setColor(7, 18, 9);
        podFace(floattov16(0.27), 20);
        setColor(5, 4, 3);            podFace(floattov16(0.15), 40);
        glEnd();
    } else {                                              /* de lejos: 5 poligonos, caja azul y gris con el aro verde */
        drawPodFar(floattov16(0.5));
        glBegin(GL_QUADS);
        if (fl) setColor(hiOn[0], hiOn[1], hiOn[2]); else setColor(7, 18, 9);
        podFace(floattov16(0.27), -floattov16(0.02));
        glEnd();
    }
    glPopMatrix(1);
}

/* Alimentador (m = 0) o recolector (m = 1) del corral p, con la boquilla de Emi (el recolector lleva dos) */
static void drawMachine(int p, int m)
{
    f32 mx = machX(p, m), mz = machZ(p), dx = mx - gpx, dz = mz - gpz;
    int lod, fl = machFlash[p][m] > 0, k;
    if (machState[p * 2 + m] && !machDeferNow) return;   /* v79: las cercanas se dibujan despues de los slimes (drawMachineFull) */
    lod = machDeferNow ? (machState[p * 2 + m] == 2 ? 0 : machState[p * 2 + m] == 1 ? 1 : 2) : ((mulf32(dx, dx) + mulf32(dz, dz)) > I2F(MACH_LOD * MACH_LOD) ? 2 : 1);
    glPushMatrix();
    glTranslatef32(mx, 0, mz);
    if (plotFl(p) < 0) glRotateYi(ANG(180));              /* v85: la parcela mira al sur */
    if (lod == 2) {                                       /* v78: de lejos, una caja gris con los aros verdes */
        drawPodFar(m ? COL_HX - floattov16(0.08) : FEED_HX - floattov16(0.08));
        glBegin(GL_QUADS);
        setColor(7, 18, 9);
        for (k = 0; k <= m; k++) podFaceAt((v16)(m ? (k ? -NOZ_DX : NOZ_DX) : 0), floattov16(0.27), -floattov16(0.02));
        glEnd();
        glPopMatrix(1);
        return;
    }
    if (m == 0) {
        drawPod(0, lod, fl);
        if (lod < 2) drawMachWindow(0, ITEM_FOOD0 + feedKind[p], feedAmt[p], FEED_MAX);
    } else {
        for (k = 0; k < 2; k++) {
            v16 nx = (v16)(k ? -NOZ_DX : NOZ_DX);
            drawPod(nx, lod, fl);
            if (lod < 2) drawMachWindow(nx, ITEM_PLORT0 + colKind[p][k], colAmt[p][k], COL_MAX);
        }
    }
    glPopMatrix(1);
}

/* v57: el taller: una consola de alta tecnologia (base azul, cuerpo claro, pantalla con brillo verde
 * como el mercado) y la boquilla de Emi como deposito de recursos */
static void tallerQuad(v16 x0, v16 y0, v16 x1, v16 y1, v16 z, int r, int g, int b)
{
    glBegin(GL_QUADS);
    setColor(r, g, b);
    glVertex3v16(x0, y0, z);  glVertex3v16(x1, y0, z);  glVertex3v16(x1, y1, z);  glVertex3v16(x0, y1, z);
    glEnd();
}
static void drawTaller(void)
{
    f32 dx = TALLER_X - gpx, dz = TALLER_Z - gpz;
    int far_ = (mulf32(dx, dx) + mulf32(dz, dz)) > I2F(22 * 22), savedLight = lightK;
    int pulse = 20 + ((sinLerp(tick * 300) + 4096) * 11 >> 13);   /* el verde late despacio */
    if (culled(TALLER_X, TALLER_Z, 4)) return;
    fogFor(TALLER_X, TALLER_Z);
    glPushMatrix();
    glTranslatef32(TALLER_X, terrainY(TALLER_X, TALLER_Z), TALLER_Z);
    drawBox(floattov16(2.05), floattov16(0.18), floattov16(0.8), 3, 6, 17);                    /* base azul */
    glPushMatrix();  glTranslatef32(-floattof32(0.7), floattof32(0.18), floattof32(0.05));        /* la consola */
    drawBox(floattov16(1.1), floattov16(0.85), floattov16(0.45), 22, 20, 15);
    glTranslatef32(0, floattof32(0.85), -floattof32(0.05));                                     /* tablero inclinado */
    glRotateXi(ANG(20));
    drawBox(floattov16(1.15), floattov16(0.1), floattov16(0.42), 5, 9, 15);
    if (!far_) {
        lightK = 32;
        glBegin(GL_QUADS);                                                                     /* botones que brillan */
        setColor(8, pulse, 11);
        glVertex3v16(-floattov16(0.9), floattov16(0.11), -floattov16(0.25));  glVertex3v16(-floattov16(0.5), floattov16(0.11), -floattov16(0.25));
        glVertex3v16(-floattov16(0.5), floattov16(0.11), floattov16(0.05));   glVertex3v16(-floattov16(0.9), floattov16(0.11), floattov16(0.05));
        setColor(31, 24, 6);
        glVertex3v16(floattov16(0.3), floattov16(0.11), -floattov16(0.2));   glVertex3v16(floattov16(0.5), floattov16(0.11), -floattov16(0.2));
        glVertex3v16(floattov16(0.5), floattov16(0.11), 0);                  glVertex3v16(floattov16(0.3), floattov16(0.11), 0);
        glEnd();
        lightK = savedLight;
    }
    glPopMatrix(1);
    glPushMatrix();  glTranslatef32(-floattof32(0.7), floattof32(0.18), floattof32(0.6));        /* la torre de atras con la pantalla */
    drawBox(floattov16(1.25), floattov16(2.5), floattov16(0.14), 21, 19, 14);
    drawBox(floattov16(0.06), floattov16(3.1), floattov16(0.06), 12, 12, 13);                  /* antena */
    if (!far_) {
        /* v84: capas mas separadas (antes 0.002: de lejos la DS no sabia cual iba enfrente y parpadeaban) */
        v16 zf = -floattov16(0.165), zs = zf - floattov16(0.02), zi = zf - floattov16(0.04);
        tallerQuad(-floattov16(1.05), floattov16(1.25), floattov16(1.05), floattov16(2.35), zf, 6, 12, 20);   /* marco azul */
        lightK = 32;
        tallerQuad(-floattov16(0.95), floattov16(1.35), floattov16(0.95), floattov16(2.25), zs, 2, 5, 7);   /* pantalla */
        drawOctRing(-floattov16(0.45), floattov16(1.8), zi, floattov16(0.14), floattov16(0.3), 8, pulse, 11);   /* engrane verde */
        tallerQuad(floattov16(0.0), floattov16(1.95), floattov16(0.75), floattov16(2.05), zi, 8, 26, 29);   /* barras */
        tallerQuad(floattov16(0.0), floattov16(1.75), floattov16(0.55), floattov16(1.85), zi, 8, 26, 29);
        tallerQuad(floattov16(0.0), floattov16(1.55), floattov16(0.65), floattov16(1.65), zi, 8, 26, 29);
        glPushMatrix();  glTranslatef32(0, floattof32(3.1), 0);                                  /* luz de la antena */
        drawBlob(floattov16(0.1), 0, floattov16(0.08), floattov16(0.2), 10, pulse, 12);
        glPopMatrix(1);
        lightK = savedLight;
    }
    glPopMatrix(1);
    if (!machState[TALLER_MID]) {                                                                 /* la boquilla (de cerca va despues) */
        glTranslatef32(TPOD_X - TALLER_X, floattof32(0.18), 0);
        drawPod(0, far_ ? 2 : 1, tallerFlash > 0);
    }
    glPopMatrix(1);
}

static void drawMachines(int p)
{
    int m;
    for (m = 0; m < 2; m++)
        if (hasMach(p, m)) drawMachine(p, m);
}

/* Corral: pilares en las esquinas y paredes de energia (translucidas) */
static void drawCorral(int i)
{
    int cx = plotCX[i], cz = plotCZ[i];
    int h = PAD_HALF;
    int tall = (plotUp[i] & UP_WALLS) != 0;               /* v50: el techo ya no sube los muros */
    const v16 top = tall ? floattov16(6.0) : floattov16(2.3);

    fogFor(I2F(cx), I2F(cz));
    drawBarrierPost(cx - h, cz - h, tall);
    drawBarrierPost(cx + h, cz - h, tall);
    drawBarrierPost(cx - h, cz + h, tall);
    drawBarrierPost(cx + h, cz + h, tall);

    drawMachines(i);                                     /* v53: alimentador y recolector */
    if (plotUp[i] & UP_NIGHT) {                          /* farol de luz lunar */
        glPushMatrix();
        glTranslatef32(I2F(cx + h - 1), 0, I2F(cz + h - 1));
        drawBox(floattov16(0.08), floattov16(1.6), floattov16(0.08), 12, 12, 16);
        glTranslatef32(0, floattof32(1.6), 0);
        drawBox(floattov16(0.26), floattov16(0.26), floattov16(0.26), 27, 28, 31);
        glPopMatrix(1);
    }

    {                                                    /* v40: bordes de neon arriba y abajo (se ven de lejos) */
        const v16 e = (v16)I2F(h), t = floattov16(0.12), lo = floattov16(0.05);
        int k, sl = lightK;
        lightK = 32;                                     /* v82: brillan de noche */
        glPushMatrix();
        glTranslatef32(I2F(cx), 0, I2F(cz));
        glBegin(GL_QUADS);
        for (k = 0; k < 2; k++) {
            v16 y0 = k ? (v16)(top - t) : lo, y1 = k ? top : (v16)(lo + t);
            setColor(12, 30, 31);
            glVertex3v16(-e, y0, -e); glVertex3v16(e, y0, -e); glVertex3v16(e, y1, -e); glVertex3v16(-e, y1, -e);
            glVertex3v16(-e, y0, e);  glVertex3v16(e, y0, e);  glVertex3v16(e, y1, e);  glVertex3v16(-e, y1, e);
            setColor(10, 26, 28);
            glVertex3v16(-e, y0, -e); glVertex3v16(-e, y0, e); glVertex3v16(-e, y1, e); glVertex3v16(-e, y1, -e);
            glVertex3v16(e, y0, -e);  glVertex3v16(e, y0, e);  glVertex3v16(e, y1, e);  glVertex3v16(e, y1, -e);
        }
        glEnd();
        glPopMatrix(1);
        lightK = sl;
    }
    glPolyFmt(POLY_ALPHA(14) | POLY_CULL_NONE | POLY_ID(2));
    drawBarrierSide(cx, cz - h, 1, top, 0);
    drawBarrierSide(cx, cz + h, 1, top, 0);
    drawBarrierSide(cx - h, cz, 0, top, 0);
    drawBarrierSide(cx + h, cz, 0, top, 0);
    if (plotUp[i] & UP_ROOF) {                           /* techo de energia */
        const v16 r = (v16)I2F(PAD_HALF);
        glPushMatrix();
        glTranslatef32(I2F(cx), 0, I2F(cz));
        glBegin(GL_QUADS);
        setColor(9, 24, 25);
        glVertex3v16(-r, top, -r); glVertex3v16(r, top, -r);
        glVertex3v16(r, top, r);   glVertex3v16(-r, top, r);
        glEnd();
        glPopMatrix(1);
    }
    glPolyFmt(POLY_OPACO);
}

/* Gallinero: cerca de madera baja con una casita al fondo */
static void drawCoop(int i)
{
    int cx = plotCX[i], cz = plotCZ[i];
    int h = PAD_HALF;
    const v16 top = floattov16(1.5);

    fogFor(I2F(cx), I2F(cz));
    drawBarrierPost(cx - h, cz - h, 0);
    drawBarrierPost(cx + h, cz - h, 0);
    drawBarrierPost(cx - h, cz + h, 0);
    drawBarrierPost(cx + h, cz + h, 0);

    glPushMatrix();                                      /* casita del fondo */
    glTranslatef32(I2F(cx), 0, I2F(cz + h - 2));
    texBegin(GT_WOOD, I2F(cx), I2F(cz));
    drawBox(floattov16(2.0), floattov16(1.5), floattov16(1.2), 24, 17, 9);
    texEnd();
    drawPyramid(floattov16(2.4), floattov16(1.5), floattov16(2.7), 26, 8, 6);
    glBegin(GL_QUADS);                                   /* puertita */
    setColor(8, 5, 3);
    glVertex3v16(floattov16(-0.4), 0, floattov16(-1.24));
    glVertex3v16(floattov16(0.4), 0, floattov16(-1.24));
    glVertex3v16(floattov16(0.4), floattov16(0.9), floattov16(-1.24));
    glVertex3v16(floattov16(-0.4), floattov16(0.9), floattov16(-1.24));
    glEnd();
    glPopMatrix(1);

    {                                                    /* v60: el nido con las gallinas que esperan */
        int k, n = (coopStock[i] + 9) / 10;                  /* 1 gallinita por cada 10 (hasta 4) */
        glPushMatrix();
        glTranslatef32(NEST_X(i), 0, NEST_Z(i));
        drawBox(floattov16(2.0), floattov16(0.3), floattov16(0.8), 25, 21, 9);            /* paja */
        for (k = 0; k < n; k++) {
            glPushMatrix();
            glTranslatef32(floattof32(-0.72 + 0.48 * k), floattof32(0.3), 0);
            drawBox(floattov16(0.4), floattov16(0.3), floattov16(0.46), 30, 29, 26);      /* gallinita echada */
            glTranslatef32(0, floattof32(0.3), -floattof32(0.14));
            drawBox(floattov16(0.2), floattov16(0.18), floattov16(0.2), 30, 29, 26);      /* cabeza */
            glTranslatef32(0, floattof32(0.18), 0);
            drawBox(floattov16(0.07), floattov16(0.1), floattov16(0.12), 29, 6, 4);       /* cresta */
            glPopMatrix(1);
        }
        glPopMatrix(1);
    }

    glPolyFmt(POLY_ALPHA(14) | POLY_CULL_NONE | POLY_ID(2));
    drawBarrierSide(cx, cz - h, 1, top, 1);
    drawBarrierSide(cx, cz + h, 1, top, 1);
    drawBarrierSide(cx - h, cz, 0, top, 1);
    drawBarrierSide(cx + h, cz, 0, top, 1);
    glPolyFmt(POLY_OPACO);
}

/* v76: Estanque: aro de piedras, agua y dos hojas de lirio */
static void drawPond(int i)
{
    f32 cx = I2F(plotCX[i]), cz = I2F(plotCZ[i]);
    int k, w = sinLerp((tick * 160 + i * 3000) & 0x7FFF) >> 9;
    glPushMatrix();
    glTranslatef32(cx, 0, cz);
    texBegin(GT_STONE, cx, cz);
    for (k = 0; k < 4; k++) {
        glPushMatrix();
        glRotateYi(ANG(90) * k);
        glTranslatef32(0, 0, I2F(POND_IN) + floattof32(0.3));
        drawBox(floattov16(POND_IN + 0.6), floattov16(0.4), floattov16(0.3), (k & 1) ? 19 : 21, (k & 1) ? 19 : 21, (k & 1) ? 18 : 20);
        glPopMatrix(1);
    }
    texEnd();
    glPolyFmt(POLY_ALPHA(24) | POLY_CULL_NONE | POLY_ID(7));   /* el agua (un poco transparente) */
    glPushMatrix();
    glTranslatef32(0, floattof32(0.2) + w, 0);
    drawBox(floattov16(POND_IN), floattov16(0.02), floattov16(POND_IN), 8, 20, 29);
    glPopMatrix(1);
    glPolyFmt(POLY_OPACO);
    for (k = 0; k < 2; k++) {                            /* hojas de lirio que se mecen */
        glPushMatrix();
        glTranslatef32(k ? floattof32(2.3) : -floattof32(2.6), floattof32(0.24) + w, k ? -floattof32(2.2) : floattof32(1.9));
        drawBox(floattov16(0.45), floattov16(0.03), floattov16(0.4), 6, 22, 7);
        glPopMatrix(1);
    }
    glPopMatrix(1);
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
        glVertex3v16(HX[k], 0, HZ[k]); glVertex3v16(HX[k], y1, HZ[k]);     /* v78: hacia afuera */
        glVertex3v16(HX[j], y1, HZ[j]); glVertex3v16(HX[j], 0, HZ[j]);
    }
    glEnd();
    glBegin(GL_TRIANGLES);
    for (k = 0; k < 6; k++) {
        j = (k + 1) % 6;
        setColor(27 - (k & 1) * 3, 8, 6);
        glVertex3v16(HX[j], y1, HZ[j]); glVertex3v16(HX[k], y1, HZ[k]);
        glVertex3v16(0, y2, 0);
    }
    glEnd();
    glPopMatrix(1);
}

/* Todo lo de una parcela */
static void drawPlotStructure(int i)
{
    f32 cx = I2F(plotCX[i]), cz = I2F(plotCZ[i]);
    if (PLOT_LOCKED(i) || culled(cx, cz, 8)) return;
    fogFor(cx, cz);
    glPushMatrix();
    glTranslatef32(0, terrainY(cx, cz), 0);              /* la terraza esta mas alta que el pasto */
    drawPad(i);
    if (plotType[i] == PLOT_CORRAL)      TWO_SIDED(drawCorral(i));
    else if (plotType[i] == PLOT_SILO)   drawSilo(i);
    else if (plotType[i] == PLOT_COOP)   TWO_SIDED(drawCoop(i));
    else if (plotType[i] == PLOT_POND)   drawPond(i);
    glPopMatrix(1);
}

/* === MODELO vac (generado por herramientas/obj2ds.py desde vacaspirante.obj) === */
/* 181 vertices, 183 caras: 147 cuerpo, 20 pieza (boquilla), 16 translucidas */
#define VAC_NV      181
#define VAC_BODY    147
#define VAC_PIECE   20
#define VAC_TRANS   16
#define VAC_ALPHA   16
#define VAC_PIVOTZ  1010   /* pivote de la pieza (z, en f32) */
static const v16 vacV[VAC_NV][3] = {
    {-698,712,0},
    {-698,-712,0},
    {-559,485,1001},
    {-559,-485,1001},
    {0,-647,1001},
    {0,1009,0},
    {0,647,1001},
    {0,-1009,0},
    {-983,0,0},
    {-651,0,1001},
    {0,0,214},
    {-714,0,1063},
    {-636,-543,371},
    {-636,544,371},
    {0,-761,371},
    {0,761,371},
    {-832,0,371},
    {-709,0,2652},
    {-602,-588,1063},
    {0,784,1063},
    {-602,588,1063},
    {0,-784,1063},
    {0,-784,1372},
    {-714,0,1372},
    {-602,588,1372},
    {-602,-588,1372},
    {0,784,1372},
    {-694,0,1436},
    {-592,-539,1436},
    {0,718,1436},
    {-592,539,1436},
    {0,-718,1436},
    {-805,-545,2614},
    {0,753,2652},
    {-602,564,2652},
    {0,-753,2652},
    {-784,0,3102},
    {-784,0,2762},
    {-789,-979,2762},
    {0,906,2762},
    {-655,679,2762},
    {0,-1135,2740},
    {-655,-876,3102},
    {0,906,3102},
    {-655,679,3102},
    {0,-1103,3102},
    {0,822,2044},
    {-740,0,2044},
    {-622,617,2044},
    {0,-822,2044},
    {-622,-617,2044},
    {-747,0,3177},
    {-629,-622,3177},
    {0,829,3177},
    {-629,622,3177},
    {0,-829,3177},
    {-623,0,3713},
    {-714,0,3495},
    {-607,-557,3495},
    {0,743,3495},
    {-607,557,3495},
    {0,-743,3495},
    {-477,-364,3719},
    {0,559,3713},
    {-477,364,3719},
    {0,-559,3713},
    {0,0,3840},
    {-817,-608,990},
    {0,-665,1014},
    {0,-1052,1116},
    {-802,-896,1137},
    {-838,-757,889},
    {0,-814,914},
    {0,-1067,1024},
    {-822,-991,1037},
    {0,508,3407},
    {0,800,3419},
    {-173,508,3407},
    {-173,753,3407},
    {-173,509,3995},
    {0,508,3997},
    {0,800,4059},
    {-173,753,3996},
    {-173,508,4199},
    {0,535,4279},
    {0,800,4279},
    {-173,753,4199},
    {-173,-296,4499},
    {0,-295,4500},
    {-173,-239,4721},
    {0,-257,4831},
    {-154,-747,4078},
    {0,-747,4080},
    {-163,-854,4693},
    {0,-945,4779},
    {-220,-885,2697},
    {0,-887,2698},
    {-233,-1007,2818},
    {0,-1115,2816},
    {0,-1082,5531},
    {0,-172,5531},
    {-382,-1022,5471},
    {-382,-232,5471},
    {0,-1082,4621},
    {0,-172,4621},
    {-382,-1022,4681},
    {-382,-232,4681},
    {-461,-1142,5076},
    {-461,-112,5076},
    {0,-1216,5076},
    {0,5,5076},
    {0,-627,5703},
    {-461,-627,5591},
    {-461,-627,4561},
    {0,-627,4516},
    {0,-627,5076},
    {-657,-627,5076},
    {698,712,0},
    {698,-712,0},
    {559,485,1001},
    {559,-485,1001},
    {983,0,0},
    {651,0,1001},
    {714,0,1063},
    {636,-543,371},
    {636,544,371},
    {832,0,371},
    {709,0,2652},
    {602,-588,1063},
    {602,588,1063},
    {714,0,1372},
    {602,588,1372},
    {602,-588,1372},
    {694,0,1436},
    {592,-539,1436},
    {592,539,1436},
    {805,-545,2614},
    {602,564,2652},
    {784,0,3102},
    {784,0,2762},
    {789,-979,2762},
    {655,679,2762},
    {655,-876,3102},
    {655,679,3102},
    {740,0,2044},
    {622,617,2044},
    {622,-617,2044},
    {747,0,3177},
    {629,-622,3177},
    {629,622,3177},
    {623,0,3713},
    {714,0,3495},
    {607,-557,3495},
    {607,557,3495},
    {477,-364,3719},
    {477,364,3719},
    {817,-608,990},
    {802,-896,1137},
    {838,-757,889},
    {822,-991,1037},
    {173,508,3407},
    {173,753,3407},
    {173,509,3995},
    {173,753,3996},
    {173,508,4199},
    {173,753,4199},
    {173,-296,4499},
    {173,-239,4721},
    {154,-747,4078},
    {163,-854,4693},
    {220,-885,2697},
    {233,-1007,2818},
    {382,-1022,5471},
    {382,-232,5471},
    {382,-1022,4681},
    {382,-232,4681},
    {461,-1142,5076},
    {461,-112,5076},
    {461,-627,5591},
    {461,-627,4561},
    {657,-627,5076}
};
static const u8 vacQ[183][4] = {   /* v78: 21 caras volteadas para el culling (ver herramientas/vista_pc/views_vac.c) */
    {52,55,61,58},
    {54,51,57,60},
    {58,61,65,62},
    {60,57,56,64},
    {51,52,58,57},
    {53,54,60,59},
    {66,63,64,56},
    {65,66,56,62},
    {57,58,62,56},
    {59,60,64,63},
    {77,79,82,78},
    {77,78,76,75},
    {78,82,81,76},
    {76,81,80,75},
    {82,79,83,86},
    {84,85,86,83},
    {80,81,85,84},
    {81,82,86,85},
    {87,88,92,91},
    {88,90,94,92},
    {90,89,93,94},
    {89,87,91,93},
    {95,96,98,97},
    {111,100,102,112},
    {115,110,100,111},
    {108,102,100,110},
    {101,107,109,99},
    {112,102,108,116},
    {101,112,116,107},
    {109,115,111,99},
    {99,111,112,101},
    {75,80,79,77},
    {148,152,61,55},
    {149,153,151,147},
    {152,154,65,61},
    {153,155,150,151},
    {147,151,152,148},
    {53,59,153,149},
    {66,150,155,63},
    {65,154,150,66},
    {151,150,154,152},
    {59,63,155,153},
    {160,161,163,162},
    {160,75,76,161},
    {161,76,81,163},
    {163,165,164,162},
    {84,164,165,85},
    {81,85,165,163},
    {166,168,92,88},
    {90,94,169,167},
    {167,169,168,166},
    {170,171,98,96},
    {111,178,173,100},
    {177,110,100,173},
    {172,99,109,176},
    {178,180,177,173},
    {172,176,180,178},
    {99,172,178,111},
    {75,160,162,80},
    {17,32,38,37},
    {32,35,68,67},
    {40,37,36,44},
    {39,40,44,43},
    {33,34,40,39},
    {34,17,37,40},
    {43,44,54,53},
    {36,42,52,51},
    {38,41,45,42},
    {37,38,42,36},
    {44,36,51,54},
    {42,45,55,52},
    {69,70,74,73},
    {38,32,67,70},
    {41,38,70,69},
    {71,72,73,74},
    {67,68,72,71},
    {70,67,71,74},
    {116,108,106,113},
    {113,106,104,114},
    {107,105,103,109},
    {106,108,110,104},
    {114,104,110,115},
    {103,114,115,109},
    {105,113,114,103},
    {107,116,113,105},
    {127,139,140,136},
    {136,156,68,35},
    {141,143,138,139},
    {39,43,143,141},
    {33,39,141,137},
    {137,141,139,127},
    {43,53,149,143},
    {138,147,148,142},
    {140,142,45,41},
    {139,138,142,140},
    {143,149,147,138},
    {142,148,55,45},
    {69,73,159,157},
    {140,157,156,136},
    {41,69,157,140},
    {158,159,73,72},
    {156,158,72,68},
    {157,159,158,156},
    {180,179,175,177},
    {179,114,104,175},
    {176,109,103,174},
    {175,104,110,177},
    {174,103,114,179},
    {176,174,179,180},
    {6,2,20,19},
    {23,27,30,24},
    {22,31,28,25},
    {29,26,24,30},
    {2,9,11,20},
    {3,18,21,4},  /* v78: volteada (se ve por dentro) */
    {18,21,22,25},
    {19,20,24,26},
    {20,11,23,24},
    {11,18,25,23},
    {9,3,18,11},
    {23,25,28,27},
    {83,79,87,89},
    {84,83,89,90},
    {80,84,90,88},
    {79,80,88,87},
    {93,91,95,97},
    {91,92,96,95},
    {92,94,98,96},
    {94,93,97,98},
    {6,119,129,19},  /* v78: volteada (se ve por dentro) */
    {130,133,135,131},  /* v78: volteada (se ve por dentro) */
    {22,31,134,132},  /* v78: volteada (se ve por dentro) */
    {29,135,131,26},
    {119,122,123,129},  /* v78: volteada (se ve por dentro) */
    {120,4,21,128},  /* v78: volteada (se ve por dentro) */
    {128,21,22,132},  /* v78: volteada (se ve por dentro) */
    {19,129,131,26},  /* v78: volteada (se ve por dentro) */
    {129,123,130,131},  /* v78: volteada (se ve por dentro) */
    {123,128,132,130},  /* v78: volteada (se ve por dentro) */
    {122,120,128,123},  /* v78: volteada (se ve por dentro) */
    {130,132,134,133},  /* v78: volteada (se ve por dentro) */
    {164,167,166,162},
    {84,90,167,164},
    {162,166,88,80},
    {169,171,170,168},
    {168,170,96,92},
    {94,98,171,169},
    {16,13,0,8},
    {8,0,5,10},
    {12,1,7,14},
    {13,2,6,15},
    {1,8,10,7},
    {12,16,8,1},
    {3,9,16,12},
    {0,13,15,5},
    {3,12,14,4},
    {9,2,13,16},
    {126,125,117,121},  /* v78: volteada (se ve por dentro) */
    {121,117,5,10},  /* v78: volteada (se ve por dentro) */
    {124,118,7,14},  /* v78: volteada (se ve por dentro) */
    {125,119,6,15},  /* v78: volteada (se ve por dentro) */
    {118,121,10,7},  /* v78: volteada (se ve por dentro) */
    {124,126,121,118},  /* v78: volteada (se ve por dentro) */
    {120,122,126,124},  /* v78: volteada (se ve por dentro) */
    {117,5,15,125},
    {120,124,14,4},  /* v78: volteada (se ve por dentro) */
    {122,119,125,126},  /* v78: volteada (se ve por dentro) */
    {50,49,35,32},
    {48,47,17,34},
    {47,50,32,17},
    {46,48,34,33},
    {29,30,48,46},
    {27,28,50,47},
    {30,27,47,48},
    {28,31,49,50},
    {146,136,35,49},
    {145,137,127,144},
    {144,127,136,146},
    {46,33,137,145},
    {29,46,145,135},
    {133,144,146,134},
    {135,145,144,133},
    {134,146,49,31}
};
static const u8 vacC[183][3] = {   /* color de cada cara, ya sombreado (0..31) */
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {3,3,3},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {3,3,3},
    {2,2,2},
    {2,2,2},
    {3,3,3},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {3,3,3},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {3,3,3},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {3,3,3},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {3,3,3},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {3,3,3},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {20,14,0},
    {25,18,0},
    {22,16,0},
    {27,19,0},
    {19,14,0},
    {18,13,0},
    {27,20,0},
    {20,15,0},
    {15,11,0},
    {20,14,0},
    {23,17,0},
    {18,13,0},
    {15,11,0},
    {19,14,0},
    {15,11,0},
    {15,11,0},
    {17,12,0},
    {21,15,0},
    {21,15,0},
    {15,11,0},
    {15,11,0},
    {24,18,0},
    {15,11,0},
    {15,11,0},
    {15,11,0},
    {15,11,0},
    {15,11,0},
    {27,19,0},
    {15,11,0},
    {24,17,0},
    {17,12,0},
    {15,11,0},
    {25,18,0},
    {15,11,0},
    {15,11,0},
    {15,11,0},
    {16,11,0},
    {17,12,0},
    {15,11,0},
    {15,11,0},
    {15,11,0},
    {15,11,0},
    {17,13,0},
    {15,11,0},
    {15,11,0},
    {15,11,0},
    {15,11,0},
    {23,16,0},
    {15,11,0},
    {15,11,0},
    {4,2,0},
    {6,2,0},
    {4,2,0},
    {7,3,0},
    {4,2,0},
    {4,2,0},
    {4,2,0},
    {7,3,0},
    {5,2,0},
    {4,2,0},
    {4,2,0},
    {5,2,0},
    {5,2,0},
    {7,3,0},
    {4,2,0},
    {4,2,0},
    {5,2,0},
    {6,3,0},
    {4,2,0},
    {4,2,0},
    {4,2,0},
    {4,2,0},
    {4,2,0},
    {6,3,0},
    {4,2,0},
    {4,2,0},
    {4,2,0},
    {6,3,0},
    {4,2,0},
    {4,2,0},
    {4,2,0},
    {4,2,0},
    {4,2,0},
    {6,2,0},
    {4,2,0},
    {4,2,0},
    {6,3,0},
    {4,2,0},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {3,3,3},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {3,3,3},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {2,2,2},
    {3,3,3},
    {2,2,2},
    {2,2,2},
    {13,17,17},
    {18,24,24},
    {16,21,21},
    {23,30,30},
    {22,28,29},
    {14,19,19},
    {18,23,24},
    {13,17,17},
    {13,17,17},
    {13,17,17},
    {13,17,17},
    {21,27,27},
    {20,25,26},
    {13,17,17},
    {13,17,17},
    {13,17,17}
};
/* === FIN MODELO vac === */


/* Dibuja las caras [q0, q1) del modelo de la aspiradora (colores ya sombreados) */
static void drawVacFaces(int q0, int q1)
{
    int q, k;
    glBegin(GL_QUADS);
    for (q = q0; q < q1; q++) {
        setColor(vacC[q][0], vacC[q][1], vacC[q][2]);
        for (k = 0; k < 4; k++) {
            const v16 *v = vacV[vacQ[q][k]];
            glVertex3v16(v[0], v[1], v[2]);
        }
    }
    glEnd();
}

/*
 * v52: efecto de aspirar. Rayitas de aire que vienen desde enfrente y se meten a la boquilla
 * cada vez mas rapido (en espacio de camara, translucidas). SUCK_N cuadros.
 */
#define SUCK_N      10
#define SUCK_LIFE   36                      /* cuadros que tarda una rayita en llegar */
static void drawSuction(void)
{
    int k;
    glPolyFmt(POLY_ALPHA(13) | POLY_CULL_NONE | POLY_ID(5));
    glBegin(GL_QUADS);
    for (k = 0; k < SUCK_N; k++) {
        int age = (tick + k * SUCK_LIFE / SUCK_N) % SUCK_LIFE;
        int cyc = (tick + k * SUCK_LIFE / SUCK_N) / SUCK_LIFE;
        unsigned h = hash2(k, cyc, 77);
        f32 sx = ((int)(h & 0xFFF) - 2048) * 3 + NOZ_X / 2;      /* de donde sale: enfrente, repartido */
        f32 sy = ((int)((h >> 12) & 0xFFF) - 2048) * 2 + NOZ_Y / 2;
        f32 sz = -floattof32(4.5) - (int)((h >> 24) & 0xFF) * 8;
        f32 ex = NOZ_X, ey = NOZ_Y, ez = NOZ_Z - floattof32(0.15);    /* la punta */
        f32 t = (age << 12) / SUCK_LIFE, e = mulf32(t, t);         /* acelera al acercarse */
        f32 dx = ex - sx, dy = ey - sy, dz = ez - sz;
        f32 x = sx + mulf32(dx, e), y = sy + mulf32(dy, e), z = sz + mulf32(dz, e);
        f32 len = sqrtf32(mulf32(dx, dx) + mulf32(dy, dy)) + 1;
        f32 w = floattof32(0.03) + mulf32(floattof32(0.07), 4096 - t);
        f32 px = mulf32(divf32(-dy, len), w), py = mulf32(divf32(dx, len), w);
        f32 tl = floattof32(0.10) + mulf32(floattof32(0.25), t);   /* la cola se alarga con la velocidad */
        f32 tx = x - mulf32(dx, tl), ty = y - mulf32(dy, tl), tz = z - mulf32(dz, tl);
        int br = (t < 2048) ? (t >> 7) : 16;                       /* aparece suave */
        glColor(RGB15(16 + br * 15 / 16, 24 + br * 7 / 16, 23 + br / 2));
        glVertex3v16((v16)(x + px), (v16)(y + py), (v16)z);
        glVertex3v16((v16)(x - px), (v16)(y - py), (v16)z);
        glVertex3v16((v16)(tx - px / 3), (v16)(ty - py / 3), (v16)tz);
        glVertex3v16((v16)(tx + px / 3), (v16)(ty + py / 3), (v16)tz);
    }
    glEnd();
    glPolyFmt(POLY_OPACO);
}

/*
 * Aspiradora (vacaspirante, el modelo de Emi) en la esquina inferior derecha, en espacio de camara.
 * El modelo tiene la punta de la boquilla en su origen y el cuerpo hacia ti (+z).
 * La boquilla se agranda al tragar algo y al disparar, creciendo desde donde se une al cuerpo.
 */
static void drawViewmodel(int vac)
{
    int savedLight = lightK;
    slimeLowDetail = 0;                                  /* el largo pegado se ve de cerca */
    if (lightK < 22) lightK = 22;                        /* la aspiradora no se apaga de noche */
    int bob = vac ? (sinLerp((tick * 2600) & 0x7FFF) >> 6) : 0;
    f32 sc = 4096;
    f32 recoil = 0;

    if (nozAbsorb > 0) {
        int ph = (ABSORB_FRAMES - nozAbsorb) * ANG(180) / ABSORB_FRAMES;
        sc += mulf32(sinLerp(ph), floattof32(0.45));
    }
    if (vac && heldLargo < 0) drawSuction();             /* v52: el aire entrando a la boquilla */
    if (nozFire > 0) {
        int ph = (FIRE_FRAMES - nozFire) * ANG(180) / FIRE_FRAMES;
        sc += mulf32(sinLerp(ph), floattof32(0.30));
        recoil = mulf32(sinLerp(ph), floattof32(0.10));
    }

    glPushMatrix();
    glTranslatef32(NOZ_X, NOZ_Y + bob, NOZ_Z + recoil);  /* la punta, donde la aspiradora succiona */
    glRotateYi(ANG(30));                                 /* apunta hacia el centro: se ve el tanque de lado */

    drawVacFaces(0, VAC_BODY);                           /* cuerpo, asa y perilla */

    glPushMatrix();                                      /* boquilla: crece desde su union con el cuerpo */
    glTranslatef32(0, 0, VAC_PIVOTZ);
    glScalef32(sc, sc, sc);
    glTranslatef32(0, 0, -VAC_PIVOTZ);
    drawVacFaces(VAC_BODY, VAC_BODY + VAC_PIECE);
    glPopMatrix(1);

    if (heldLargo >= 0 && slimes[heldLargo].active) {     /* largo pegado a la punta, de su tamano real: tapa la vista */
        int t = slimes[heldLargo].type;
        int w = sinLerp((tick * 700) & 0x7FFF) >> 4;
        glPushMatrix();
        glTranslatef32(0, -floattof32(0.75), -floattof32(1.25));   /* su espalda toca la boquilla */
        glRotateYi((-ANG(10)) & 0x7FFF);                 /* sus ojos (+z) te miran a ti */
        glScalef32(LARGO_SCALE - (w >> 1), LARGO_SCALE + w, LARGO_SCALE - (w >> 1));
        drawSlimeModel(t, tick * 400);
        if (hasPart(t, T_HADA)) {
            glTranslatef32(0, floattof32(0.6), 0);
            drawHadaWings(sinLerp((tick * 3000) & 0x7FFF) >> 6);
        }
        glPopMatrix(1);
    }

    /* cristal del tanque: translucido, al final (otro POLY_ID para que se vea lo de atras) */
    glPolyFmt(POLY_ALPHA(VAC_ALPHA) | POLY_CULL_NONE | POLY_ID(4));
    drawVacFaces(VAC_BODY + VAC_PIECE, VAC_BODY + VAC_PIECE + VAC_TRANS);
    glPolyFmt(POLY_OPACO);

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
static const u8 SKY_DAY_RLE[8764] = {110,57,2,60,12,57,19,60,16,57,1,62,1,53,23,49,1,43,3,49,1,57,1,62,2,57,51,60,4,62,5,60,4,62,4,60,9,62,1,60,2,62,3,63,3,62,2,60,3,57,1,55,1,50,28,49,1,53,1,55,1,57,26,60,16,57,35,60,119,57,92,60,9,57,4,60,8,56,2,60,2,57,23,60,1,57,1,60,1,61,9,63,2,62,2,63,2,62,1,53,1,40,1,36,6,34,1,33,1,34,19,33,1,34,1,43,1,57,2,60,77,62,1,55,1,52,1,49,1,43,2,40,33,36,1,43,1,49,1,53,1,55,1,57,2,60,26,62,11,60,23,62,139,60,9,61,2,60,3,61,3,60,5,61,2,60,3,61,3,60,4,61,3,60,3,61,3,60,4,61,3,60,2,61,4,60,38,61,4,60,1,59,4,61,2,59,2,58,1,56,2,54,4,56,1,59,1,61,20,60,1,61,2,63,1,52,1,49,1,40,1,36,1,34,2,33,4,32,2,33,3,34,1,33,31,29,1,33,1,49,1,55,1,56,2,60,70,61,2,60,1,50,1,34,3,33,2,29,5,33,25,34,3,36,1,49,1,57,1,60,27,61,1,59,2,61,4,60,5,61,7,60,1,61,1,60,4,61,41,60,5,61,2,60,3,61,3,60,4,61,5,60,4,61,4,60,4,61,5,60,4,61,4,60,4,61,5,60,4,61,4,60,5,61,4,60,4,61,4,60,5,61,4,60,4,61,4,60,5,61,5,60,2,56,1,59,9,56,2,59,11,56,2,59,10,56,3,59,10,56,3,59,38,56,1,59,1,58,7,56,2,59,3,56,3,59,5,56,5,54,1,56,1,58,7,59,10,57,2,55,1,43,1,33,2,29,12,5,13,29,21,5,1,29,1,5,1,29,1,49,1,55,1,60,1,55,1,57,69,60,2,57,1,53,1,49,5,40,4,36,20,29,1,33,1,34,1,36,1,40,2,49,1,53,1,60,1,61,1,62,2,57,10,60,2,61,4,60,2,61,1,59,2,58,3,56,1,58,2,56,1,55,3,56,6,55,2,57,4,53,2,55,30,57,3,59,1,57,12,59,7,56,1,59,2,56,1,59,8,56,5,59,4,56,4,59,4,56,5,59,4,56,4,59,4,56,5,59,4,56,4,59,5,56,4,59,4,56,4,59,5,56,4,59,4,56,4,59,5,56,4,59,1,56,3,59,1,56,64,59,2,56,14,59,1,56,25,59,2,56,1,57,1,59,1,58,2,56,1,54,4,56,2,58,3,56,9,59,1,56,1,54,1,36,31,6,1,5,1,6,18,5,2,6,1,29,1,40,1,55,2,63,1,57,1,60,1,57,1,60,3,57,3,60,2,61,30,60,3,61,15,60,3,61,2,60,1,62,1,61,1,62,3,60,1,61,8,63,1,62,1,57,1,40,3,36,2,40,2,36,1,40,8,36,2,40,1,49,1,50,1,59,5,61,4,59,6,58,8,56,1,54,7,56,1,54,3,56,2,59,18,63,1,61,1,58,1,56,3,55,1,56,2,59,3,60,4,61,5,59,3,61,11,59,12,56,2,59,2,56,3,59,1,56,3,59,1,56,96,59,3,56,6,59,1,56,60,59,1,56,10,59,5,56,3,59,5,56,26,59,1,56,4,58,13,56,1,52,1,34,4,6,3,29,28,6,20,3,1,5,1,29,1,34,1,53,1,60,6,63,1,60,1,56,2,60,3,62,1,61,6,60,1,61,22,62,14,61,1,60,2,61,1,59,2,61,3,59,2,58,4,59,1,61,3,59,3,56,1,58,3,61,4,58,1,61,2,58,9,61,1,58,1,54,22,48,2,54,1,56,1,58,5,56,1,61,4,63,1,53,1,43,1,36,1,33,4,29,7,5,3,29,1,33,1,36,1,40,1,49,1,60,3,63,1,61,1,59,3,56,5,59,3,56,2,55,1,56,1,59,15,56,12,59,1,56,5,59,4,56,95,59,2,56,1,55,4,56,1,55,5,56,53,55,2,56,2,55,1,56,1,55,3,56,1,55,10,56,3,55,1,57,4,56,8,55,1,57,2,56,1,55,15,56,4,59,2,56,2,59,9,56,2,50,1,36,1,29,41,6,2,4,5,3,6,2,1,1,1,2,1,5,1,6,3,5,2,29,1,36,1,53,2,63,1,60,1,62,1,60,1,62,7,63,1,62,1,57,1,60,10,62,3,61,2,60,2,61,2,59,2,61,4,59,4,56,1,58,1,56,2,54,1,56,5,54,1,56,2,54,10,48,8,44,4,48,2,54,2,48,2,54,1,51,2,54,1,48,3,44,4,39,8,44,6,48,1,54,2,56,1,61,1,56,1,61,2,57,2,55,1,62,2,63,1,60,1,40,1,33,1,29,2,5,1,3,3,2,15,1,2,2,1,3,2,5,1,29,1,32,1,40,1,53,2,63,1,61,1,56,2,53,1,56,1,55,5,56,1,55,2,53,1,55,1,56,2,59,2,56,2,59,2,56,4,59,11,56,1,55,1,56,1,55,2,56,2,55,1,56,1,55,2,56,1,55,2,56,92,55,2,56,1,52,2,56,2,52,2,58,2,56,2,52,3,56,1,58,4,56,1,58,3,56,1,58,3,56,1,58,8,56,1,58,3,56,1,58,3,56,1,58,8,56,1,58,3,56,1,58,3,56,1,58,4,56,1,58,3,56,1,58,3,56,1,58,1,52,1,56,2,52,1,58,23,52,1,56,1,58,1,56,4,52,20,56,6,58,2,56,1,57,1,55,1,43,1,36,2,29,4,6,6,4,17,6,2,4,15,6,4,4,3,3,1,2,2,1,4,0,2,1,1,2,1,5,1,34,1,49,2,63,1,59,1,49,1,40,4,36,1,40,1,53,2,63,1,62,3,60,9,62,6,61,1,58,1,59,1,56,1,54,3,56,8,54,3,48,1,54,2,51,7,48,2,44,5,48,5,44,5,39,5,44,2,39,11,44,2,48,3,54,3,58,4,60,2,62,1,60,1,57,1,60,2,57,1,55,1,60,1,63,1,61,1,40,1,29,1,5,1,3,1,2,3,1,24,0,3,1,1,2,1,3,1,5,1,29,1,36,1,53,1,61,1,63,1,62,1,57,5,53,1,60,2,63,2,56,2,58,1,59,15,56,1,58,6,56,3,58,101,56,8,52,2,54,67,52,5,54,20,52,6,54,3,52,1,54,6,58,2,56,3,58,1,56,10,55,2,56,4,58,1,56,1,55,1,56,1,59,1,61,1,57,1,49,1,40,1,36,1,34,3,29,4,6,39,4,1,3,2,2,2,1,7,0,1,1,1,3,2,6,1,3,1,2,2,1,3,0,1,1,1,2,1,5,1,29,1,40,1,62,1,63,1,57,13,62,3,59,1,61,1,59,3,58,2,56,1,59,1,61,1,59,2,56,1,58,4,56,2,58,8,56,2,58,2,56,3,54,2,48,2,44,9,39,6,44,4,48,2,54,3,56,1,61,1,59,2,61,3,60,3,55,2,52,2,55,3,53,1,55,1,61,1,63,1,43,1,29,1,5,1,2,1,1,36,0,2,1,1,3,1,5,2,6,1,3,6,2,1,5,1,29,1,40,1,49,1,50,1,56,7,55,1,56,1,58,5,56,2,58,175,52,12,54,4,51,2,54,3,50,1,51,16,54,4,51,2,50,14,52,1,54,1,58,1,54,3,52,3,56,1,54,1,52,10,55,2,53,2,55,1,59,1,61,2,63,1,61,1,58,1,53,2,49,1,40,3,36,2,29,1,6,1,4,3,3,29,4,1,3,4,2,20,1,1,0,1,1,1,2,1,5,1,33,1,49,1,57,20,62,20,63,1,62,1,61,1,59,2,56,1,54,3,48,11,44,2,48,5,54,1,56,3,59,1,60,6,62,1,55,1,56,1,55,2,57,10,63,1,62,1,53,1,34,1,5,1,2,5,1,31,0,10,1,7,0,2,1,1,3,1,36,1,43,1,50,1,52,4,54,3,56,1,54,119,52,3,50,4,54,1,51,2,50,3,54,1,51,2,50,4,54,1,51,2,50,3,54,1,51,2,50,4,54,2,50,1,51,3,54,1,51,1,50,1,51,4,54,2,50,1,51,2,54,2,51,1,50,1,51,3,54,1,51,2,50,1,51,3,54,14,50,2,51,1,50,1,51,3,54,1,51,4,50,1,54,1,48,2,54,10,50,1,51,8,54,1,50,15,52,2,54,1,58,2,56,1,54,1,53,11,55,4,56,3,58,1,54,1,43,1,29,1,6,2,3,4,2,2,3,32,4,16,3,3,4,5,3,1,2,1,29,1,49,1,60,12,62,28,63,2,61,1,59,2,56,1,54,4,48,2,54,2,56,3,58,1,61,2,59,1,62,1,60,17,62,2,57,1,63,1,53,1,36,1,29,6,5,3,29,1,6,1,2,5,1,11,0,6,1,9,0,9,1,11,2,5,3,1,4,1,6,1,36,1,46,1,52,5,54,9,52,1,51,2,54,2,51,3,54,1,51,1,50,1,51,102,54,37,50,1,51,12,50,1,51,12,50,1,51,20,50,2,51,32,50,2,54,2,52,1,50,1,52,1,51,11,52,6,54,4,58,9,55,1,50,1,49,1,36,1,6,1,4,9,3,46,4,3,3,2,6,3,29,1,34,1,40,1,60,1,55,13,62,30,63,7,61,17,62,5,57,1,60,1,57,1,60,1,62,1,61,3,62,1,53,1,43,1,29,1,3,1,1,7,0,2,1,1,2,2,1,1,2,5,1,2,0,4,1,7,0,8,1,7,2,10,3,9,4,2,6,1,29,1,36,1,52,1,50,1,49,1,50,3,52,1,54,5,52,1,50,3,54,6,50,1,51,226,50,1,51,1,50,2,46,1,50,3,48,2,51,4,54,10,52,4,54,3,50,6,56,2,52,1,51,1,46,1,40,1,36,1,34,3,29,6,6,43,4,1,3,3,2,1,6,1,36,1,60,3,63,15,62,36,63,12,62,2,60,1,62,10,63,1,61,1,62,1,57,1,53,2,49,1,36,1,6,3,1,5,0,2,1,5,2,17,1,3,2,4,3,27,4,1,29,1,36,1,40,1,52,1,58,1,56,1,49,1,50,2,51,1,50,1,51,2,54,2,51,5,50,2,51,115,50,35,47,1,46,16,47,1,46,59,47,1,50,1,47,5,50,6,46,2,43,3,44,4,48,3,51,1,54,3,51,7,52,5,54,1,52,1,56,2,58,1,56,2,58,5,61,1,56,1,50,1,49,3,40,3,36,2,34,1,33,5,29,2,6,31,4,3,6,1,29,1,40,2,53,19,62,32,63,9,62,2,60,1,61,4,63,1,60,1,49,1,36,2,29,3,5,6,3,4,2,6,1,12,2,4,1,5,2,4,3,30,4,3,6,2,29,1,36,1,46,2,54,2,51,2,54,2,51,17,50,112,47,2,46,16,47,1,46,97,47,1,46,4,47,3,46,1,50,1,47,1,46,1,45,5,44,3,39,6,44,1,48,1,45,1,46,1,50,4,54,5,52,4,54,4,52,1,56,4,55,1,56,2,59,2,61,1,62,6,63,1,62,1,60,1,50,1,40,2,36,1,33,5,29,1,6,20,4,1,6,1,34,1,40,1,49,2,63,1,62,1,57,20,62,32,63,6,62,2,60,3,63,1,53,1,40,1,29,2,5,1,2,2,1,12,0,5,1,18,2,3,3,32,4,3,6,2,29,1,34,1,36,1,43,1,51,2,58,1,54,1,51,1,50,4,51,14,50,8,47,1,46,16,47,1,46,156,47,43,45,23,47,2,48,3,44,1,42,8,39,1,42,2,44,1,45,2,48,2,50,1,51,1,50,8,52,1,58,1,56,1,58,2,56,2,55,8,53,5,56,2,58,2,61,3,63,1,62,2,58,1,43,1,36,8,29,7,6,3,29,1,34,1,40,2,57,6,60,21,62,26,63,8,62,1,60,2,63,1,61,1,36,1,29,1,5,1,3,2,1,9,0,11,1,14,2,4,3,29,4,4,6,2,29,1,33,1,36,1,40,1,43,1,46,1,52,1,56,1,58,1,56,1,54,1,51,14,50,127,47,90,45,17,43,17,45,7,47,1,46,1,48,2,50,2,47,2,45,4,44,1,43,1,42,1,44,2,39,5,44,1,45,1,46,1,50,8,51,3,54,1,56,1,52,2,54,4,56,3,55,1,56,1,55,1,56,2,58,8,56,1,53,1,57,5,63,2,61,1,58,2,59,5,56,1,57,1,62,3,63,1,61,4,55,4,57,4,60,50,62,1,61,1,63,1,40,1,29,1,3,1,2,14,1,5,2,8,3,2,4,3,3,31,4,4,6,3,29,1,33,1,34,1,36,1,40,1,43,1,51,3,58,1,56,1,52,2,50,1,46,1,49,7,50,1,51,1,50,1,46,4,47,3,46,13,47,115,45,111,43,14,45,1,46,6,47,7,45,1,47,1,46,1,47,1,52,2,54,1,48,4,46,21,44,3,45,3,48,1,51,3,50,3,54,3,56,4,58,2,56,2,52,1,56,6,53,4,55,1,56,3,58,2,56,1,57,1,55,12,57,48,62,1,57,1,53,1,40,1,5,1,2,5,1,7,2,3,3,42,4,4,6,3,29,1,33,1,34,1,36,1,40,1,46,1,50,6,58,3,54,2,51,1,50,1,46,5,50,1,46,2,49,5,46,5,45,8,47,13,45,158,43,60,42,8,43,9,45,2,43,2,42,3,44,2,43,2,42,1,44,11,39,1,42,2,44,1,45,2,47,3,50,1,51,1,50,6,46,2,48,17,44,3,48,1,51,5,48,8,44,2,48,3,51,1,54,1,56,3,58,7,61,1,59,8,57,9,60,37,62,1,61,1,62,1,49,1,29,1,2,2,1,4,2,2,3,48,4,2,6,1,29,1,36,1,43,1,49,1,54,6,58,1,56,2,50,4,51,1,46,9,50,2,46,1,51,1,58,1,61,1,58,2,61,1,58,1,54,1,52,1,54,1,52,4,58,2,54,1,47,1,45,1,43,12,45,1,43,1,44,113,43,115,42,9,43,2,45,1,43,1,44,2,43,1,42,2,41,8,39,6,35,9,39,1,42,1,44,1,45,1,46,3,50,2,52,7,54,6,52,9,54,1,52,2,50,2,48,4,44,4,39,6,44,1,48,2,51,5,54,3,56,4,58,9,55,10,57,1,60,2,57,28,62,1,61,3,57,1,34,3,6,20,4,7,6,4,29,8,6,5,4,7,6,2,29,1,34,1,36,1,49,1,56,1,52,4,54,4,51,2,50,1,51,3,54,9,50,2,46,1,54,1,58,1,47,1,36,2,29,2,5,2,3,4,2,2,3,2,5,2,29,1,34,1,43,1,48,1,46,1,43,4,42,10,43,235,42,10,43,3,42,1,41,7,39,1,35,2,39,1,35,6,39,1,35,1,39,1,35,7,39,1,42,2,44,1,45,1,48,5,50,12,52,1,54,2,52,1,54,1,52,2,56,1,51,1,50,1,51,13,48,5,54,2,50,1,53,1,56,2,55,8,58,1,56,3,55,42,57,1,61,1,63,1,59,1,49,1,40,1,36,1,34,1,33,12,29,1,33,2,34,2,36,3,40,1,43,2,50,1,56,2,59,1,58,1,52,1,49,6,40,6,36,3,40,1,43,1,46,1,54,3,58,1,56,3,52,11,50,1,51,8,47,2,46,1,47,1,50,1,40,1,29,1,5,1,3,1,1,16,0,1,1,1,2,1,5,1,32,1,40,1,44,1,51,4,58,1,54,2,48,1,44,115,42,111,41,13,42,13,43,3,42,20,39,6,35,5,39,1,42,1,43,1,45,2,46,1,50,2,46,4,50,8,52,1,54,3,56,1,52,4,56,9,55,4,56,4,58,1,56,15,55,43,57,1,55,1,57,1,60,1,62,16,63,6,61,1,59,1,56,1,55,7,56,2,59,4,56,5,58,3,56,1,54,2,52,17,50,3,47,1,45,3,47,1,45,4,47,1,48,1,36,1,29,1,3,2,1,21,0,1,1,1,2,2,3,4,5,2,29,1,32,1,36,1,42,1,44,2,41,1,42,234,41,6,42,2,41,5,42,4,43,4,42,6,43,3,42,1,41,19,39,2,42,4,44,1,45,1,46,1,50,3,46,6,50,1,51,12,52,11,55,1,56,4,58,26,55,26,57,8,55,7,53,2,56,1,53,1,55,2,56,1,55,3,53,5,55,1,53,4,55,1,56,12,52,1,50,1,52,17,50,8,47,1,54,3,58,1,54,1,50,1,46,1,43,1,40,1,34,1,29,1,3,9,1,26,0,2,1,1,3,1,5,1,34,1,40,1,39,237,41,2,42,1,43,2,45,6,47,1,43,12,42,6,41,3,42,16,39,1,42,2,44,2,39,5,44,4,45,4,46,11,50,7,52,1,50,1,56,7,55,1,56,8,58,1,52,23,55,2,52,23,55,3,52,1,56,4,52,1,56,2,58,1,56,2,55,5,56,2,55,20,52,13,50,8,47,2,46,2,47,1,52,1,54,1,41,1,34,1,29,2,5,2,3,4,2,9,1,5,0,7,1,7,2,9,3,4,2,1,3,1,29,1,38,1,40,109,41,11,39,2,41,11,39,1,41,3,39,2,41,2,39,2,41,2,39,2,41,3,39,1,41,3,39,2,41,2,39,2,41,3,39,1,41,3,39,2,41,2,39,2,41,2,39,4,41,25,39,3,41,9,38,16,41,1,39,1,42,2,44,1,40,1,36,1,33,7,29,1,34,1,36,1,42,1,47,1,45,1,42,1,41,7,42,2,41,4,42,3,41,7,39,2,42,4,41,2,42,7,43,5,45,2,47,11,46,9,50,14,52,3,56,8,55,17,52,2,55,3,52,3,55,22,52,3,55,1,52,5,55,1,56,20,52,16,50,9,47,1,46,3,45,1,47,1,51,1,54,1,51,1,43,1,29,1,6,1,2,1,1,7,0,9,1,7,2,3,3,24,4,1,6,1,32,1,37,1,38,1,41,1,39,107,41,121,38,1,40,2,41,1,34,1,29,1,6,1,3,1,2,3,1,5,0,2,1,1,2,1,5,1,29,1,34,1,41,2,42,3,41,1,45,2,51,1,44,1,42,4,41,4,40,2,39,3,41,1,42,1,44,1,42,3,41,4,42,2,45,15,47,1,45,4,46,1,47,1,48,9,50,24,52,1,53,16,56,6,52,16,55,7,56,27,52,12,50,14,47,1,46,1,45,1,48,1,54,1,58,1,54,1,47,1,40,1,36,1,32,1,29,1,3,1,1,4,0,5,1,5,2,4,3,30,4,2,6,2,29,1,33,1,36,1,40,111,38,2,37,108,38,1,37,2,38,7,42,1,39,1,36,1,29,1,5,1,2,5,1,12,0,1,1,1,2,1,3,4,2,1,3,2,5,1,32,1,37,2,42,3,45,3,47,1,54,1,51,1,47,12,43,2,45,13,47,2,45,4,43,1,42,2,44,2,42,2,44,1,42,9,44,1,45,1,46,1,49,2,50,6,52,4,50,23,52,1,53,40,52,11,50,2,47,3,50,21,47,1,46,1,45,1,54,1,49,1,36,2,29,1,5,1,3,1,2,6,1,5,2,4,3,31,4,3,6,3,29,1,33,1,36,1,37,1,38,2,41,113,38,4,37,1,38,105,37,1,38,1,35,1,32,1,29,7,5,1,6,5,1,25,0,1,1,1,2,4,5,1,3,4,5,2,29,1,36,1,43,1,47,1,45,3,42,3,43,3,45,1,43,13,45,6,47,2,45,1,44,1,43,4,42,10,39,4,44,2,45,3,46,6,50,2,52,2,50,12,52,3,50,5,51,1,50,1,46,1,50,1,51,1,50,5,52,4,50,3,51,1,50,11,52,2,50,7,46,2,45,1,43,7,45,17,47,10,45,2,43,1,36,1,29,1,6,1,2,4,1,3,2,2,3,38,4,2,6,1,29,1,33,1,36,1,37,2,38,2,41,1,40,3,38,2,37,2,38,219,37,1,35,1,34,1,29,1,6,1,2,11,1,31,0,2,1,8,0,1,1,1,2,1,5,1,32,1,40,1,42,1,45,1,47,1,45,2,43,1,42,4,43,11,45,4,47,2,45,3,46,1,45,3,43,1,44,1,42,23,39,1,42,1,43,2,44,2,45,3,46,4,45,2,46,5,44,3,42,5,44,1,45,1,46,12,50,8,46,1,47,1,45,1,44,1,45,2,44,5,42,1,44,3,42,2,43,2,45,12,47,8,45,1,46,7,45,1,46,2,43,1,40,1,29,1,3,3,2,4,3,9,4,2,6,1,4,2,3,22,4,4,6,2,29,1,32,1,34,1,37,6,38,1,37,1,38,149,37,1,36,9,37,1,36,66,37,1,35,1,36,1,29,6,3,2,2,22,1,15,0,7,1,6,0,1,1,1,3,3,29,1,34,1,40,1,43,1,45,11,42,8,43,7,45,2,43,1,44,1,43,1,44,2,43,1,42,6,39,1,38,2,39,21,35,12,39,1,44,1,42,1,44,3,43,13,44,1,42,3,43,6,42,1,43,7,42,1,43,1,44,2,43,3,45,6,47,14,45,1,46,3,43,6,45,1,46,2,43,1,48,1,33,5,6,7,29,1,33,1,34,3,36,1,29,1,6,3,3,4,4,7,6,10,29,1,33,1,34,2,36,1,38,2,41,3,38,2,37,1,38,31,37,1,36,92,37,1,35,3,37,1,35,1,37,3,36,1,35,4,37,3,36,5,37,1,35,3,36,1,35,3,36,7,35,3,36,3,35,4,36,4,35,13,36,3,37,4,36,3,37,6,36,2,37,6,36,3,37,6,36,5,37,2,35,5,36,1,33,1,29,4,6,2,4,23,3,7,2,5,1,4,0,12,1,5,0,1,1,1,2,1,3,1,29,1,33,2,40,1,41,2,40,4,41,34,39,26,35,5,39,2,35,2,39,1,38,12,39,2,41,1,42,1,41,9,42,4,43,4,42,7,43,12,45,2,47,5,45,1,43,1,46,1,51,1,58,1,54,1,47,1,42,2,41,2,40,1,41,1,40,1,33,1,29,1,5,1,3,3,2,1,3,12,5,7,29,1,33,2,34,2,36,1,37,2,38,3,40,8,41,6,38,3,37,2,38,20,37,1,35,3,37,1,35,4,37,3,36,3,35,1,36,1,35,6,37,3,35,1,36,3,37,1,35,3,36,5,35,5,36,2,37,2,35,4,36,1,35,3,37,16,36,1,37,3,36,4,37,3,36,1,35,3,36,1,35,3,36,1,35,4,36,1,37,3,36,1,37,3,36,1,35,1,37,3,35,1,36,20,35,1,36,1,35,1,36,2,35,1,36,1,35,3,36,3,34,1,36,11,34,2,35,12,36,1,35,7,36,4,35,2,36,2,35,2,36,3,35,6,36,1,35,1,36,2,35,1,36,15,35,1,37,1,35,2,34,1,33,1,32,3,29,3,6,27,4,3,3,4,2,1,1,3,2,8,1,9,0,1,1,1,5,1,36,1,40,3,41,5,40,1,41,2,39,9,38,59,35,18,39,1,41,7,42,17,43,2,46,7,43,2,42,1,41,1,42,1,43,1,36,1,29,1,5,1,6,5,3,1,2,2,3,2,1,2,0,9,1,3,2,2,3,2,6,1,34,1,42,3,41,2,42,3,41,8,38,20,37,1,36,4,37,2,36,3,37,8,36,3,35,1,36,3,35,2,36,16,35,1,36,1,35,1,36,3,35,6,36,2,35,7,36,1,35,5,36,5,35,6,36,9,35,5,36,4,35,4,36,4,35,1,36,2,35,1,36,9,35,2,36,3,35,3,36,4,35,2,34,11,35,2,36,52,34,1,36,2,34,4,35,1,34,6,35,4,34,6,35,1,34,14,35,1,36,1,35,1,36,2,37,2,36,1,34,1,33,1,32,3,29,3,6,6,4,1,6,19,4,5,3,7,2,7,1,4,0,1,1,1,5,1,33,1,34,1,36,1,40,1,43,1,45,1,42,1,41,1,40,21,41,7,39,4,38,2,39,9,38,2,39,1,38,8,39,2,44,1,39,9,38,4,39,3,40,7,41,10,42,15,43,3,42,1,43,5,42,5,41,1,40,3,38,3,35,1,33,1,6,4,2,2,3,4,2,2,1,3,2,2,3,5,4,2,6,3,29,1,33,1,35,1,36,1,41,1,42,1,38,9,37,2,38,18,37,3,36,2,37,3,36,1,37,13,36,27,35,3,34,2,35,108,34,24,33,2,34,9,33,7,34,1,33,49,34,2,35,2,37,2,36,1,34,1,33,2,29,3,6,10,4,2,6,22,4,5,3,3,2,2,1,1,0,4,1,1,2,1,3,1,5,1,29,1,37,1,41,2,38,2,40,2,38,3,40,7,38,3,41,1,40,21,41,2,40,2,41,1,43,1,40,1,29,1,5,1,6,1,3,3,2,1,3,1,5,1,29,1,40,4,45,2,47,1,45,1,42,1,41,3,40,1,42,1,47,1,54,1,47,1,45,1,44,1,45,1,43,1,42,1,41,12,42,7,41,16,40,2,38,4,37,5,35,1,33,7,29,1,6,1,3,1,4,10,6,3,29,1,33,1,36,1,37,4,38,21,37,14,36,3,35,2,36,1,35,1,36,2,34,3,35,6,34,2,35,38,34,43,33,1,34,30,33,2,34,5,33,5,34,21,33,14,32,49,33,32,34,1,36,1,35,1,34,1,33,1,32,3,29,4,6,35,4,2,3,2,2,3,1,4,0,1,2,1,5,1,33,1,36,2,37,1,38,6,41,2,38,4,37,17,38,7,40,2,47,1,37,1,34,1,29,1,3,10,1,1,3,1,6,3,3,2,5,1,6,1,3,5,2,1,3,1,5,1,29,3,33,1,36,1,37,2,40,2,41,1,40,2,41,10,40,2,41,1,42,3,45,1,43,2,45,5,42,2,41,3,38,1,37,16,35,1,34,1,35,1,34,3,33,3,35,3,34,2,36,7,37,3,36,9,37,9,36,3,35,5,36,6,34,1,36,46,34,109,33,21,32,1,31,36,32,1,33,2,32,3,33,1,32,33,33,3,32,3,31,2,32,7,33,3,34,3,33,1,32,6,29,17,6,18,4,3,3,2,2,1,1,1,2,1,29,2,36,1,34,1,33,1,32,1,31,2,29,1,31,1,32,1,34,2,37,2,38,24,37,1,33,1,5,1,6,1,3,1,2,3,1,10,2,5,1,5,2,5,1,4,2,1,3,1,29,2,36,5,37,4,36,2,37,1,38,2,37,1,34,1,33,1,31,2,29,12,5,4,29,1,33,1,34,3,35,1,34,2,33,11,34,7,36,1,37,3,36,4,34,3,36,40,34,46,33,114,32,45,31,22,32,4,33,9,32,2,33,7,32,2,31,7,29,1,31,3,32,1,33,1,32,20,33,2,32,6,33,1,32,1,31,11,29,2,6,8,29,1,6,4,29,1,5,1,3,2,2,2,1,4,0,1,1,1,2,1,3,1,5,2,29,1,33,11,34,1,36,3,34,7,36,1,29,3,6,1,4,9,3,12,4,7,6,2,29,1,31,1,32,2,33,11,34,1,31,1,29,2,5,1,3,2,2,2,1,16,0,2,1,1,2,1,3,1,5,1,29,1,31,3,34,1,36,12,37,1,36,23,34,3,33,1,34,41,33,116,32,2,31,12,32,3,31,1,32,21,31,2,30,1,31,9,30,3,31,1,30,35,31,30,32,8,33,26,32,32,33,1,31,1,6,12,2,6,1,1,25,2,33,21,34,1,37,2,34,1,33,1,31,8,29,9,6,1,5,1,31,1,33,2,34,10,37,1,36,1,37,1,34,1,37,5,34,1,32,1,29,1,5,2,2,6,1,22,0,2,1,1,3,1,5,9,29,3,25,3,29,25,33,1,32,4,33,43,32,2,31,18,32,2,31,1,32,107,31,59,30,2,31,1,30,32,31,24,32,4,31,45,32,1,30,1,5,15,6,3,29,1,31,1,32,28,33,2,34,3,33,1,32,1,33,2,32,5,29,3,25,12,5,1,25,2,29,7,5,1,3,1,2,13,1,22,0,1,1,1,2,10,1,3,2,1,6,1,31,43,32,1,31,3,32,3,31,1,32,48,31,119,30,3,28,6,30,2,28,1,30,3,28,9,30,1,28,1,30,1,28,51,30,70,31,6,32,10,31,36,32,1,31,1,29,2,5,5,3,5,2,17,1,4,2,7,1,11,2,7,1,17,2,1,3,3,2,4,3,1,4,2,6,1,5,3,29,3,31,2,32,2,31,4,32,40,31,1,30,1,31,3,30,1,31,4,30,2,31,122,30,94,28,25,30,2,31,9,30,3,31,42,30,60,31,1,29,1,6,12,3,30,4,13,3,26,4,1,5,2,29,1,30,20,31,62,30,5,28,1,30,1,28,1,30,1,28,1,30,5,28,5,30,88,28,1,27,12,28,1,27,4,28,1,27,2,28,67,27,1,28,5,27,18,28,26,30,24,28,1,30,1,28,73,30,4,29,1,5,7,6,48,4,1,6,7,4,4,6,4,5,4,29,1,28,36,30,50,28,3,27,2,28,1,27,4,28,3,27,8,28,2,27,2,28,194,27,21,28,11,27,3,28,1,27,88,28,1,30,1,28,3,30,3,28,2,30,1,28,2,29,1,5,7,3,28,4,13,3,2,5,1,29,6,25,69,28,137,27,94,26,2,27,1,26,4,27,1,26,3,27,1,26,86,27,55,28,1,27,7,25,4,5,3,6,14,4,7,6,1,5,7,6,7,5,1,25,14,28,1,27,2,28,2,27,1,28,10,27,1,28,28,27,4,28,22,27,1,26,17,27,110,26,2,24,3,26,7,24,2,26,1,24,2,26,5,24,3,26,8,24,1,26,73,24,18,26,1,27,31,26,1,27,4,26,3,27,1,26,12,27,2,26,12,27,9,26,5,25,2,20,3,22,4,25,1,26,1,27,1,26,42,27,20,25,55,27,2,26,8,27,10,26,7,25,6,5,2,25,35,26,5,24,11,26,1,24,5,26,40,24,2,26,7,24,1,26,7,24,2,26,7,24,1,26,7,24,2,26,7,24,1,26,2,24,84,23,4,24,17,23,16,24,6,26,6,24,1,23,18,24,29,26,4,25,14,5,14,3,13,5,2,25,126,26,1,24,2,22,2,20,3,22,4,25,1,22,34,24,1,23,8,24,3,23,10,24,4,23,1,24,27,23,1,24,55,23,111,22,5,23,2,24,2,23,1,22,1,20,3,5,1,13,1,20,1,22,7,24,8,23,1,24,3,23,2,24,6,23,26,24,1,23,1,22,3,25,1,22,42,25,3,24,3,26,1,24,1,26,4,24,8,25,5,24,6,26,1,24,4,26,1,24,3,26,2,24,24,26,3,24,1,23,6,22,1,23,4,24,1,26,7,24,2,26,6,24,3,26,2,24,3,23,41,24,3,23,1,24,27,23,2,22,2,23,6,22,1,23,3,22,1,23,1,22,1,23,6,22,1,23,1,22,1,23,80,22,2,21,3,22,2,21,1,22,3,21,1,22,8,21,3,22,3,21,3,22,55,21,1,22,3,21,1,22,18,21,2,22,1,21,4,22,1,20,1,13,5,5,6,3,6,5,1,13,1,16,2,20,4,22,3,23,3,22,3,23,2,22,1,23,3,22,29,23,13,24,3,26,4,24,1,26,4,24,1,23,5,22,3,24,2,26,13,24,4,23,6,22,17,25,1,22,10,23,1,24,1,23,2,24,1,23,1,24,2,23,5,24,1,23,3,24,6,23,1,22,1,16,2,13,5,5,2,20,1,22,2,23,7,24,9,23,1,22,2,20,10,5,1,25,2,22,16,23,2,22,15,23,3,22,3,23,2,22,1,23,14,22,3,21,7,22,3,21,2,22,6,21,2,22,2,21,3,22,6,21,2,22,1,21,7,22,5,21,14,22,1,21,8,22,1,21,7,22,1,21,8,22,1,21,7,22,1,21,8,22,1,21,8,22,114,21,1,20,1,13,21,5,1,20,15,21,34,23,1,22,1,23,1,22,1,21,3,22,1,16,2,13,1,5,1,13,10,5,1,3,8,2,1,3,1,5,1,13,7,20,3,21,2,23,1,22,75,23,1,22,1,20,1,16,1,13,15,5,1,6,7,5,1,20,5,22,2,21,2,22,3,21,4,22,2,21,1,22,1,21,2,22,3,21,2,22,1,21,1,22,146,21,2,19,3,20,80,19,3,20,24,19,3,20,33,21,2,20,2,16,3,13,22,5,5,13,2,16,1,13,9,5,12,3,15,2,7,3,4,5,1,20,26,21,5,20,2,13,13,5,1,13,1,20,28,21,1,20,15,5,1,13,5,20,1,22,4,20,48,21,1,19,2,21,4,19,5,21,4,19,1,21,4,19,1,20,4,19,8,20,1,19,4,20,4,19,2,20,1,19,18,20,1,19,4,20,4,19,3,20,1,19,2,20,1,19,9,20,2,19,3,20,4,19,8,20,2,19,3,20,4,19,8,20,2,19,3,20,148,19,1,16,1,13,24,5,9,3,4,5,17,3,3,5,3,13,20,5,1,13,1,16,1,20,25,21,2,20,1,16,4,13,14,5,1,13,1,20,69,21,4,19,1,21,1,19,4,21,3,19,3,21,146,19,15,18,2,17,11,18,2,17,75,18,2,17,16,18,38,19,1,20,1,19,20,20,1,16,4,13,16,5,1,13,1,16,9,19,2,20,4,19,1,20,1,19,1,20,31,19,1,20,8,19,3,21,6,19,7,21,112,19,4,18,5,19,2,18,3,19,6,18,2,17,41,18,1,17,22,18,1,17,6,18,1,17,7,18,2,17,15,18,7,17,9,18,3,17,4,18,5,17,1,18,3,17,3,18,5,17,4,18,5,17,12,18,5,17,6,18,11,17,1,18,12,17,4,18,9,17,17,18,9,17,5,18,2,17,3,18,3,17,2,18,4,19,5,18,4,19,2,17,4,19,3,17,1,18,1,17,4,19,2,17,1,18,1,17,96,19,2,18,53,19,4,18,13,19,1,17,2,19,4,18,8,19,4,18,1,17,9,18,4,17,4,18,6,17,3,18,1,19,5,17,1,18,13,17,6,18,3,17,2,18,5,17,7,18,4,17,8,18,8,17,2,18,5,17,5,18,2,17,3,18,12,17,4,18,5,17,7,18,2,17,5,18,23,17,1,18,46,17,2,18,79,17,1,18,1,17,6,18,6,17,30,18,4,17,152,18,1,17,10,18,5,17,3,18,101,17,1,18,29,17,1,18,13,17,2,15,18,14,1,15,21,14,1,15,7,14,1,15,12,14,1,15,33,14,27,15,39,17,1,18,27,17,1,18,82,17,1,18,116,17,2,15,4,17,4,15,4,17,1,15,37,14,1,15,24,14,1,15,29,14,1,15,12,14,3,15,3,14,1,15,4,14,4,15,4,14,1,15,3,14,5,15,8,14,5,15,8,14,9,15,6,14,7,15,8,14,5,15,8,14,4,15,4,14,1,15,3,14,5,15,8,14,5,15,3,14,1,15,20,14,51,15,2,17,4,15,70,17,1,18,39,17,20,15,1,17,5,15,1,17,49,15,3,14,2,15,9,14,1,15,8,14,6,15,4,14,3,15,8,14,6,15,5,14,2,15,8,14,7,15,4,14,3,15,8,14,6,15,4,14,3,15,8,14,6,15,5,14,2,15,3,14,1,11,1,10,3,15,1,11,4,15,1,10,2,11,4,15,2,10,3,15,4,10,2,15,1,14,1,15,2,10,1,14,2,15,3,10,5,15,1,10,1,15,1,14,2,15,3,10,7,15,1,14,1,15,1,10,1,15,3,14,2,15,1,10,5,15,1,10,1,15,1,14,2,15,3,10,4,15,2,10,4,15,3,10,4,15,2,10,3,15,3,10,1,15,3,14,1,15,2,10,3,15,3,10,1,15,26,14,1,15,49,14,2,15,7,14,107,15,20,14,1,15,56,14,1,15,12,14,1,15,1,14,2,15,1,11,4,15,3,11,13,15,1,10,1,15,1,14,2,15,3,10,13,15,2,10,3,15,4,10,12,15,2,10,4,15,3,10,13,15,1,10,1,15,1,14,2,15,3,10,11,15,2,14,2,11,2,12,3,7,2,11,1,10,1,11,1,7,1,11,1,10,2,7,1,8,103,11,1,14,3,11,1,14,8,11,4,12,1,11,3,10,10,11,3,10,5,11,4,10,5,11,3,10,1,11,4,10,3,11,1,12,1,11,3,10,1,11,11,10,4,11,1,12,1,15,3,14,5,12,9,15,8,14,8,15,3,14,2,15,2,12,4,14,3,15,2,12,4,14,2,12,2,15,4,14,2,12,3,15,4,14,2,15,2,12,1,11,3,14,2,12,3,15,4,14,2,12,3,15,4,14,2,15,4,12,1,15,2,14,1,12,5,15,4,12,9,15,1,12,4,15,6,12,1,11,8,10,5,11,4,10,5,11,3,10,5,11,4,10,10,11,2,12,3,11,2,12,3,7,3,11,1,12,8,7,1,11,4,7,2,11,1,7,2,8,98,11,2,10,1,11,3,12,7,11,1,7,2,12,112,11,4,7,1,12,8,11,9,7,1,12,3,11,1,12,4,7,4,11,3,7,1,12,3,11,1,12,1,7,4,11,3,7,4,11,2,7,12,11,4,7,8,11,1,12,8,11,6,12,1,7,1,12,4,11,2,12,7,11,6,12,3,11,9,12,4,11,4,12,4,11,1,12,4,11,3,12,3,11,2,12,4,11,4,12,8,11,5,12,8,11,5,12,4,11,1,12,4,11,3,12,3,11,6,12,1,7,8,11,1,12,4,7,4,11,4,7,1,12,3,11,1,12,4,7,4,11,9,7,4,11,6,7,1,12,1,11,2,10,1,7,1,12,3,7,1,12,1,7,4,11,3,12,1,11,2,10,2,12,100,11,2,7,1,12,5,11,1,7,3,8,3,7,3,11,5,7,2,11,1,7,1,8,2,7,2,11,4,7,3,11,1,7,1,8,3,7,1,8,3,7,1,8,2,7,1,11,1,7,1,8,3,7,1,8,3,7,1,8,3,7,2,8,1,7,1,11,1,7,1,8,3,7,1,8,3,7,1,8,2,7,1,11,2,8,3,7,1,8,3,7,1,8,3,7,1,8,2,7,1,11,1,7,1,8,3,7,1,8,3,7,1,8,3,7,1,8,2,7,1,11,1,7,1,8,1,12,255,11,32,11,1,10,1,11,4,7,2,11,1,7,1,8,2,7,2,11,90,7,1,11,2,7,3,8,5,7,1,8,2,9,4,8,4,7,3,8,3,7,4,8,2,7,4,8,3,7,3,8,2,7,3,8,1,7,3,8,1,7,3,8,1,7,3,8,2,7,3,8,1,7,3,8,1,7,3,8,1,7,4,8,1,7,3,8,1,7,3,8,1,7,3,8,2,7,3,8,1,7,3,8,1,7,3,8,1,7,3,8,2,7,3,8,1,7,3,8,1,7,4,8,255,7,33,7,4,8,3,7,3,8,3,7,89,8,1,7,255,8,255,8,255,8,255,8,255,8,255,8,6,8};
static const u16 SKY_DAY_PAL[256] = {0xFFDC,0xFFB9,0xFF95,0xFF72,0xFF70,0xF36F,0xFB4F,0xDB8D,0xDB8D,0xD78D,0xDB6D,0xDB6D,0xDB6D,0xDF6D,0xDB6D,0xDB6D,0xDF6D,0xDB6D,0xDB6D,0xDB6C,0xDF6C,0xDF6C,0xDF4B,0xDF4B,0xDF4A,0xE72A,0xDF4A,0xE329,0xE329,0xEB09,0xE708,0xE707,0xE707,0xE6E6,0xE6E5,0xEAE5,0xEAC5,0xE6C4,0xEAC4,0xEAC4,0xEAC4,0xEAC3,0xEAA3,0xEAA3,0xEAA3,0xE6A3,0xE6A3,0xE6A3,0xEAA3,0xEAA3,0xE6A3,0xE6A3,0xE6A3,0xE683,0xE6A2,0xE682,0xE682,0xE682,0xE682,0xE682,0xE682,0xE682,0xE682,0xE682,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000};
static const u8 SKY_NIGHT_RLE[15034] = {160,62,1,58,2,57,23,56,2,57,83,62,6,63,6,62,1,61,1,58,3,57,2,56,19,57,2,56,2,57,1,58,255,62,48,62,4,61,1,58,5,61,28,62,3,63,12,62,1,57,1,48,26,43,1,41,2,43,1,51,1,58,79,62,1,61,1,57,1,56,1,53,2,48,1,45,32,43,1,48,1,55,1,58,2,61,198,62,55,61,2,58,50,61,2,58,7,57,2,58,21,61,2,62,1,61,1,56,1,48,1,43,2,39,8,37,2,39,1,37,32,29,1,37,1,51,3,58,1,59,72,61,1,55,1,37,15,29,12,37,7,29,2,37,1,39,1,43,1,48,1,58,38,61,1,59,163,61,1,59,1,61,3,59,7,61,4,59,9,61,4,59,8,61,5,59,8,61,3,59,1,61,1,59,2,63,1,59,22,61,4,59,5,61,3,59,1,58,2,59,5,61,1,59,1,58,5,59,1,61,2,59,3,58,1,57,2,56,1,55,1,57,9,58,5,59,7,58,1,48,1,37,1,13,49,7,1,13,1,51,1,58,1,61,73,58,1,57,1,48,4,43,4,39,1,37,1,13,17,7,3,13,1,29,1,39,1,48,1,50,1,53,1,56,1,58,2,59,29,58,9,57,1,58,1,57,40,58,1,59,4,58,4,59,2,58,1,59,7,61,2,59,1,61,1,59,1,58,1,59,7,61,5,59,4,61,4,59,4,61,5,59,4,61,4,59,4,61,5,59,4,61,4,59,5,61,4,59,4,61,4,59,5,61,4,59,4,61,4,59,5,61,4,59,1,61,1,58,52,59,1,58,1,63,1,29,1,6,1,63,1,58,10,59,1,58,10,59,2,58,2,57,5,59,3,57,1,58,17,59,6,58,1,57,2,56,4,57,5,58,1,57,3,58,5,57,1,56,1,37,53,6,1,13,1,43,1,53,1,58,1,61,4,57,5,56,59,57,2,58,1,57,2,58,5,59,3,61,1,57,1,43,9,39,6,37,1,39,1,43,1,45,1,48,1,53,1,58,2,61,2,59,6,58,6,57,8,56,10,57,1,58,1,59,1,62,1,61,2,62,2,61,1,59,7,58,1,59,1,61,2,62,1,61,1,59,2,58,4,57,5,58,12,57,1,58,7,57,14,58,4,59,1,58,5,59,3,58,96,59,55,58,1,61,1,48,1,43,1,61,10,58,2,57,40,58,1,56,4,57,2,58,1,63,1,58,2,57,2,56,2,57,10,58,1,57,1,56,1,55,1,15,2,5,18,6,35,5,2,6,1,29,1,48,1,53,1,56,2,58,1,62,1,61,2,58,5,56,10,55,14,56,4,55,3,56,1,55,1,56,3,55,18,56,6,57,8,56,3,58,1,57,1,58,6,57,4,58,2,59,2,58,1,56,1,55,1,53,1,51,2,48,2,50,5,51,2,50,2,48,1,50,2,48,2,50,5,53,1,55,3,56,1,57,1,58,1,59,2,61,1,58,1,56,1,50,1,43,1,39,1,29,1,13,2,7,8,6,2,7,1,13,1,29,1,37,1,43,1,48,1,53,1,58,2,61,1,59,1,58,3,57,3,56,7,57,1,58,1,57,12,58,3,57,4,56,2,57,1,56,3,57,10,58,1,57,96,58,2,57,1,58,2,57,3,58,2,57,3,58,1,57,3,58,1,57,12,58,1,57,3,58,1,57,12,58,1,57,3,58,1,57,2,58,1,59,1,57,1,59,1,63,2,58,1,57,3,58,1,57,3,58,1,57,2,63,1,57,1,58,1,57,6,58,1,57,4,56,3,57,1,56,1,55,8,56,3,57,2,56,1,57,2,58,2,57,3,58,6,57,1,55,1,13,2,57,3,55,1,56,1,58,1,57,2,56,1,57,6,58,1,57,1,56,2,53,1,37,1,6,50,5,6,4,3,5,2,6,1,7,1,13,1,37,1,48,1,57,1,59,1,57,2,53,1,55,1,56,1,57,4,58,1,57,1,56,14,53,10,55,1,56,5,55,1,53,1,55,12,53,1,51,4,50,1,51,1,50,4,48,6,45,3,48,2,50,2,53,2,51,4,53,1,51,2,48,1,45,1,43,4,39,3,43,3,45,3,48,2,50,3,51,2,53,1,55,1,53,1,56,1,55,1,56,2,55,1,56,1,58,1,59,1,58,1,51,1,41,1,29,1,7,1,6,3,5,18,4,3,5,1,6,1,7,1,15,1,39,1,50,1,57,2,58,1,57,1,58,1,57,2,58,5,59,1,58,2,57,1,58,1,57,2,56,2,57,2,56,1,57,1,58,2,56,1,55,1,56,11,57,3,58,2,57,102,58,2,55,2,56,8,55,1,56,1,55,3,56,2,55,2,56,2,55,3,56,1,55,3,56,1,55,3,56,2,55,1,56,3,55,3,56,1,55,3,56,2,55,2,56,2,55,1,48,3,55,3,56,1,55,3,56,3,55,1,61,1,13,1,29,1,62,1,55,1,56,1,55,2,56,4,55,1,53,23,55,1,56,11,55,1,53,1,37,6,53,1,55,4,53,8,55,2,53,1,55,1,53,1,43,1,29,1,7,1,6,2,5,50,4,1,3,6,2,1,3,1,4,1,5,1,13,1,45,2,55,1,51,1,45,1,39,2,37,1,29,1,37,1,39,1,43,1,55,1,57,1,55,1,53,1,51,1,53,13,51,3,53,2,55,1,53,2,55,1,53,2,51,6,53,1,51,1,50,5,51,2,50,11,48,1,45,5,43,2,41,2,39,4,43,2,39,2,41,7,43,1,45,2,48,2,50,1,51,9,53,2,51,4,53,1,51,1,53,1,55,1,58,1,53,1,39,1,7,1,6,1,5,1,4,1,3,4,2,21,3,3,2,1,3,2,4,1,5,1,7,1,37,1,48,2,55,1,53,1,50,5,48,1,50,1,56,1,58,5,55,4,53,1,55,4,53,7,55,6,56,2,55,102,56,5,55,1,53,5,55,26,56,1,55,1,63,1,56,2,60,1,55,9,56,1,58,1,48,1,5,1,53,11,56,1,55,1,58,1,39,1,43,1,58,1,55,3,56,1,55,4,53,1,55,1,56,2,55,4,56,2,55,11,56,1,55,3,53,2,55,3,56,7,53,1,60,17,53,5,51,1,53,2,55,1,56,1,55,1,48,1,41,1,37,1,13,1,7,2,6,2,5,5,4,3,3,34,4,1,3,7,2,3,1,1,2,1,4,3,5,1,4,1,3,4,2,1,3,1,4,1,5,1,7,1,39,1,51,1,55,1,51,17,50,1,51,1,50,2,51,7,50,1,51,1,50,1,51,1,50,3,51,4,50,6,51,2,53,3,51,1,50,1,48,2,43,9,39,1,41,4,43,1,45,2,48,2,50,4,51,1,53,1,51,1,53,2,51,3,50,2,48,5,50,3,51,1,53,1,55,1,53,1,41,1,7,1,5,1,3,4,1,30,2,4,1,1,3,1,4,3,5,7,4,1,5,1,6,1,37,1,50,1,51,17,53,1,55,1,56,3,55,2,56,1,55,1,53,1,55,102,56,1,55,2,56,2,55,27,56,1,55,2,56,1,55,1,60,1,37,1,48,1,43,1,48,1,58,11,56,1,62,9,56,4,53,1,51,2,56,1,51,7,53,1,51,1,50,1,51,1,53,1,56,1,55,3,53,1,51,1,60,1,56,1,51,2,54,13,53,1,55,3,56,8,55,1,56,2,55,1,53,1,51,1,53,3,55,4,53,1,55,3,53,10,51,1,53,2,55,3,56,1,54,1,50,1,45,1,43,1,39,2,37,1,15,1,7,1,6,1,5,1,4,3,3,29,4,2,3,13,2,4,1,6,2,1,1,1,2,1,3,1,5,1,13,43,48,3,50,2,51,2,50,3,48,1,45,4,43,3,45,2,48,1,49,12,50,3,48,1,50,2,51,1,50,1,48,1,50,1,53,1,56,1,58,1,56,2,55,1,53,1,55,1,57,1,58,1,56,1,48,1,15,1,5,1,4,3,1,39,2,13,1,1,4,1,15,1,48,1,53,1,55,7,53,2,55,3,56,3,55,4,56,1,55,3,56,1,55,103,56,3,53,4,54,3,53,1,54,2,53,1,54,2,53,4,54,3,53,1,54,2,53,1,54,2,53,2,54,1,53,1,60,1,55,2,53,1,56,1,7,1,43,1,7,1,29,1,60,1,53,3,54,5,53,1,54,1,53,1,51,5,54,2,53,1,54,6,53,2,51,8,53,2,56,1,51,1,60,1,6,1,29,1,56,2,51,1,55,1,37,1,39,1,55,2,51,14,53,7,54,8,53,2,51,6,53,2,51,1,50,2,51,1,53,1,51,11,50,2,48,1,49,3,50,1,51,1,53,1,45,1,7,2,5,1,4,1,3,3,2,2,3,31,4,16,3,3,4,5,3,2,2,1,6,14,48,28,45,3,48,14,50,2,48,1,50,21,48,1,53,1,45,1,37,1,7,1,6,5,5,3,6,1,5,1,2,2,1,3,2,31,1,13,2,7,3,1,4,1,5,1,37,2,50,5,51,12,53,1,54,3,53,1,54,3,53,73,54,2,53,27,54,1,53,2,55,1,60,28,55,1,56,1,29,1,48,1,56,1,55,1,53,1,63,1,56,2,60,1,54,4,55,1,56,1,60,28,55,1,53,1,62,1,7,1,6,1,62,1,53,1,50,1,51,2,55,1,53,1,59,1,13,1,29,1,63,1,29,1,6,1,59,1,53,22,55,1,51,1,50,1,53,2,54,2,53,7,51,2,50,2,51,6,50,3,48,11,50,1,51,1,29,1,5,1,4,1,3,3,2,11,3,40,4,3,3,1,4,1,5,2,6,1,7,1,15,1,39,1,50,1,48,42,45,1,43,5,45,4,48,14,45,4,43,8,45,2,48,1,50,1,43,1,6,1,4,1,2,11,1,4,2,21,1,6,2,15,3,6,4,1,3,1,4,2,5,1,6,1,37,2,53,1,51,1,53,8,51,1,53,1,55,1,51,1,50,1,51,55,55,2,53,27,55,1,54,1,60,1,56,1,54,27,55,1,53,1,54,1,37,1,51,28,55,1,29,1,48,1,55,1,53,1,55,1,50,1,53,1,51,3,53,1,54,2,55,2,39,1,56,2,53,2,54,1,55,2,53,1,54,1,55,2,53,3,54,2,53,4,55,1,54,3,53,1,54,4,55,2,48,2,53,4,55,1,54,1,53,2,60,17,53,1,54,3,55,7,54,2,51,2,53,1,51,20,50,1,48,6,50,5,49,1,50,1,51,1,50,1,43,1,37,1,29,2,7,2,6,3,5,5,4,11,3,19,4,4,3,5,4,3,3,3,2,1,5,1,29,1,56,1,55,1,51,1,48,1,43,14,45,36,43,10,45,4,43,2,45,1,49,2,50,1,51,2,53,3,50,1,48,3,45,1,43,1,39,1,29,1,5,9,1,9,2,12,1,4,2,7,3,20,4,5,3,1,5,1,29,1,43,1,50,1,55,1,53,3,51,1,50,1,54,1,51,3,50,1,53,5,54,2,51,4,54,35,55,1,54,2,53,12,55,1,54,2,60,1,54,25,55,1,53,1,60,1,6,1,37,1,60,1,53,26,55,1,54,1,50,1,6,1,48,1,54,1,51,20,53,1,52,3,53,1,51,1,50,1,60,1,55,1,50,1,51,1,53,2,51,1,50,1,53,2,51,1,50,1,48,1,63,1,37,1,29,1,55,1,51,1,53,2,50,1,53,2,51,1,48,3,53,1,50,2,51,1,53,1,51,4,53,2,51,2,53,1,51,3,53,1,51,2,54,1,53,1,51,4,53,2,51,1,50,4,51,1,53,1,50,2,51,1,53,1,50,4,51,1,50,3,51,1,50,3,53,5,50,1,49,3,50,1,49,1,48,2,49,1,48,3,45,1,43,3,45,2,48,3,49,1,48,2,49,8,48,2,45,3,48,5,45,1,48,3,50,1,53,1,51,1,50,2,48,1,45,1,39,2,37,2,29,1,15,1,13,4,7,3,6,1,5,2,4,3,3,3,2,2,3,20,4,2,3,2,4,1,5,1,6,1,39,1,45,64,43,1,45,1,49,2,50,1,43,1,39,1,29,1,7,2,6,4,5,7,4,1,3,1,1,18,2,2,1,6,2,7,3,21,4,6,3,2,4,1,5,1,6,1,7,1,29,1,45,1,53,1,50,6,48,12,49,6,50,9,53,1,52,3,53,1,51,8,53,1,52,7,53,1,51,5,53,1,51,1,50,1,51,10,53,1,51,1,56,1,29,1,37,1,56,1,51,25,53,1,55,1,39,1,45,1,55,27,53,2,50,1,60,1,52,3,50,2,51,1,50,1,51,1,52,3,50,3,51,1,50,3,51,1,50,1,51,7,50,1,53,1,48,1,54,1,60,2,51,1,53,2,50,1,52,1,51,1,55,1,43,1,6,1,29,1,55,1,60,1,51,1,52,1,51,1,52,1,53,3,51,1,60,1,54,1,51,2,52,3,51,1,50,4,49,5,50,4,49,4,50,4,49,4,50,18,51,2,50,1,51,1,53,1,51,3,53,1,50,3,53,6,50,2,49,1,45,2,43,6,41,3,43,4,45,3,48,2,45,6,48,7,45,4,43,3,45,3,48,2,49,6,50,2,51,1,45,1,39,1,29,1,15,2,7,3,6,1,5,1,4,3,3,3,2,11,3,2,2,1,3,1,5,1,13,1,37,1,43,1,49,1,50,1,45,23,43,26,41,9,43,2,41,1,43,1,45,2,49,1,43,1,37,1,7,1,6,1,5,1,4,1,3,3,1,3,0,12,1,18,2,7,3,1,4,10,3,8,4,5,3,1,2,3,3,2,4,1,5,2,6,1,13,1,29,1,43,1,49,1,53,1,54,1,51,1,48,1,45,5,48,3,49,3,48,1,49,3,50,2,49,1,50,1,51,2,50,3,51,1,53,1,51,1,50,3,51,1,50,1,51,9,50,2,51,1,50,1,51,5,50,1,51,7,50,2,51,1,50,1,51,1,50,11,51,1,50,1,56,1,7,1,13,1,56,1,50,26,51,1,55,1,54,28,51,2,52,1,50,8,52,1,51,2,60,1,51,12,52,1,50,2,52,1,53,1,50,1,60,1,43,1,13,1,55,2,51,1,60,1,56,1,51,2,52,1,54,1,50,1,13,1,50,1,51,1,53,4,52,1,53,1,52,1,55,1,6,1,39,1,55,1,52,3,53,1,52,43,50,4,52,17,50,2,48,4,45,2,43,1,41,7,39,2,43,2,45,4,48,6,45,25,43,2,45,1,48,4,49,1,50,1,49,1,39,1,13,1,7,4,6,11,5,1,6,1,7,1,13,1,39,1,49,1,45,1,43,1,41,1,39,3,41,19,39,6,41,22,39,4,41,1,39,1,41,3,39,1,43,1,49,1,48,1,37,1,7,1,5,1,4,1,2,1,1,2,0,17,1,1,2,1,1,14,2,17,3,3,4,7,3,3,2,2,3,3,4,1,5,2,6,1,7,1,26,1,37,1,43,1,46,1,51,1,52,1,51,1,50,1,48,14,45,3,48,1,49,3,50,2,49,8,50,50,52,1,51,2,60,1,51,57,52,10,51,1,50,1,56,1,6,1,7,1,56,1,50,10,51,1,52,1,55,2,51,1,50,1,56,1,7,1,13,1,39,1,51,1,49,1,56,1,6,1,29,1,56,4,51,1,60,1,51,4,50,1,51,3,50,1,51,1,39,1,48,1,51,3,50,27,51,1,49,16,45,1,48,4,51,13,49,2,48,2,49,1,45,5,48,3,49,1,48,2,45,6,43,1,41,6,43,1,45,4,43,6,45,17,43,11,41,1,43,1,46,2,48,6,49,6,48,1,46,1,48,2,49,1,45,1,43,12,41,50,39,1,43,1,45,1,29,1,6,1,5,1,2,1,1,1,0,12,1,7,2,36,3,4,2,3,3,1,4,3,5,2,6,1,7,1,13,1,29,1,39,1,43,1,45,2,49,2,50,1,49,1,46,4,45,2,43,8,45,2,46,1,45,3,46,7,48,1,45,5,48,4,49,51,51,1,49,1,50,58,51,11,50,1,52,2,39,1,52,10,50,1,52,1,39,1,7,1,52,1,49,1,52,1,43,1,5,1,43,1,56,2,50,1,54,1,29,1,39,1,54,2,50,1,51,1,50,2,49,3,50,6,49,1,52,1,50,1,48,48,49,4,51,8,46,4,48,1,46,1,45,1,46,1,43,1,41,1,46,8,45,1,46,2,45,1,46,2,45,2,43,2,45,4,43,1,42,6,43,17,45,6,43,1,41,1,43,12,41,1,39,1,41,78,39,1,43,1,37,1,5,1,2,1,0,4,1,1,2,1,1,6,2,43,3,1,2,1,3,1,4,2,5,2,6,2,7,1,13,1,29,1,38,1,43,1,45,3,46,1,48,1,46,1,45,3,43,1,41,16,43,1,45,1,43,1,45,6,43,13,45,4,46,2,51,109,50,12,49,1,54,1,52,11,49,1,50,1,48,1,43,1,50,3,49,1,55,1,52,2,49,1,50,1,48,1,13,6,49,2,45,11,46,2,45,2,46,2,45,2,46,3,45,42,46,4,48,8,45,1,46,1,45,1,52,1,13,1,7,1,52,1,43,3,45,3,43,2,41,7,39,3,41,39,43,2,41,5,43,2,41,5,43,5,41,29,39,38,38,1,37,1,43,1,7,1,2,1,0,2,1,3,2,19,3,10,2,16,3,4,2,1,3,1,4,1,5,1,6,1,29,1,41,1,43,1,45,2,48,1,46,2,45,3,43,1,41,4,39,11,41,1,43,1,45,1,46,1,48,1,49,1,46,2,45,5,43,1,46,1,48,4,46,3,43,11,45,1,48,1,46,2,48,69,49,1,50,1,49,1,48,1,50,38,49,1,46,26,49,1,51,4,49,1,48,5,49,1,37,1,46,3,49,1,48,2,45,4,46,4,45,3,46,2,45,2,46,3,45,5,46,37,45,5,46,2,45,1,46,1,49,1,48,1,46,7,45,2,43,2,46,5,43,3,41,2,39,3,37,6,29,1,36,1,37,1,38,1,39,3,41,1,39,10,41,25,39,9,41,1,39,4,41,1,43,2,41,11,39,3,38,9,39,8,38,36,37,1,39,1,13,2,5,1,4,1,3,17,2,3,3,4,4,3,5,3,6,1,5,7,4,6,3,4,4,3,5,1,6,1,13,1,29,1,41,1,45,1,43,3,39,1,38,2,39,1,40,11,39,3,41,3,39,1,41,1,45,1,46,1,43,1,29,1,7,1,6,3,5,5,4,4,5,1,6,1,7,1,29,1,39,2,46,3,45,1,43,1,44,7,43,5,45,1,46,67,49,1,54,1,60,39,49,5,46,22,49,1,46,4,49,1,46,1,45,4,49,1,52,4,49,1,46,1,52,1,51,2,46,2,49,4,46,2,49,9,46,3,49,55,46,1,44,14,43,2,41,1,39,14,37,1,36,3,37,1,38,5,39,6,41,17,39,3,38,1,40,7,39,2,40,8,39,4,40,5,39,1,37,2,38,8,37,4,38,42,37,1,41,1,43,1,41,1,38,1,29,1,13,2,7,12,6,2,7,1,13,1,15,1,29,3,37,1,39,1,41,3,43,1,42,2,43,1,39,4,37,1,38,2,29,1,26,2,15,2,29,1,36,1,37,1,39,1,41,3,43,1,42,2,41,1,39,1,38,15,39,4,41,4,39,1,41,1,45,1,37,1,7,1,5,1,4,1,2,1,1,14,0,2,1,1,4,1,5,1,7,1,37,1,39,1,43,1,45,1,46,5,49,1,46,1,45,1,43,1,44,1,45,3,46,13,49,2,46,5,49,2,46,43,49,1,46,1,52,1,29,1,7,1,52,1,46,37,49,1,45,31,46,1,49,1,60,9,46,1,50,2,37,1,50,64,46,12,45,1,42,1,41,3,43,8,41,1,42,1,44,2,43,5,42,3,41,2,43,4,41,1,39,1,40,1,39,1,38,9,37,1,38,1,40,2,39,3,41,2,39,3,40,4,38,92,37,3,36,1,37,1,38,4,39,11,41,1,39,1,41,2,39,2,38,11,37,5,38,8,39,1,40,1,39,2,38,4,37,4,38,2,39,2,38,9,39,2,38,4,39,2,41,1,45,1,29,1,6,1,3,1,1,3,0,16,1,3,0,1,1,1,3,1,4,5,5,2,6,1,8,1,29,1,41,1,45,9,46,1,45,8,46,1,54,1,49,5,46,1,55,1,49,43,46,1,45,1,52,1,29,1,7,1,52,1,45,40,46,1,45,27,46,1,49,1,41,1,5,1,45,7,46,1,45,1,52,1,6,1,7,1,52,1,45,63,46,1,43,2,42,1,46,3,45,1,44,8,42,1,43,13,41,1,43,2,42,1,43,11,41,2,39,2,40,6,38,4,37,1,38,2,40,3,41,2,39,1,40,4,39,3,40,6,38,55,37,26,36,6,37,9,36,3,33,1,36,2,33,7,36,28,37,12,38,4,40,2,38,1,39,1,41,1,43,2,44,1,41,1,39,1,40,1,39,1,38,1,13,1,6,1,3,2,0,24,1,9,0,1,1,1,2,1,4,1,5,1,13,1,39,1,43,2,46,1,44,1,43,1,44,1,45,1,44,1,42,3,46,1,45,2,46,1,49,1,7,1,39,1,49,3,46,1,49,1,7,1,39,1,49,44,46,1,52,1,54,70,46,1,47,1,44,1,13,10,46,2,52,57,46,2,45,2,42,4,44,4,42,1,44,2,42,2,43,1,42,2,44,1,42,3,41,1,42,2,45,7,46,1,42,2,41,3,40,2,39,6,41,2,42,9,41,5,39,2,41,5,39,3,41,1,39,1,41,3,39,2,40,2,39,4,40,2,38,21,37,8,36,8,33,58,36,4,33,12,36,30,37,2,38,1,37,3,38,1,37,2,38,2,37,1,38,2,41,1,37,1,13,1,6,2,5,3,4,2,3,1,1,2,0,6,1,4,0,14,1,11,2,4,1,1,2,1,7,1,40,1,41,2,42,3,44,1,43,1,52,1,49,2,46,1,52,1,49,1,45,1,49,1,7,1,37,1,49,3,46,1,49,1,7,1,39,1,49,45,46,1,45,39,46,33,44,1,52,10,44,1,42,1,43,52,44,4,42,5,41,1,42,3,44,4,42,8,44,1,42,1,44,1,46,1,42,1,38,1,26,1,8,1,7,5,6,1,7,1,8,1,29,1,40,1,44,1,45,1,44,1,41,4,40,2,39,3,40,1,39,1,40,1,39,6,41,2,39,3,41,1,39,2,40,3,39,4,40,2,39,3,40,5,38,18,37,17,36,12,33,17,29,5,33,25,29,13,33,8,36,1,33,8,36,9,37,8,36,8,37,1,36,3,37,1,38,1,40,1,39,1,41,1,38,1,7,1,5,1,2,1,1,9,0,12,1,26,2,1,1,2,2,1,4,1,7,1,40,1,41,1,44,2,42,1,44,1,43,1,49,1,5,1,15,2,47,1,6,1,37,1,47,1,42,1,52,1,47,1,42,3,44,1,42,1,52,1,47,1,42,85,44,1,42,2,44,1,41,1,42,2,44,3,43,1,44,1,42,2,44,2,43,4,44,3,43,1,44,1,43,3,44,1,43,3,44,2,42,2,44,2,43,3,44,1,43,3,44,1,43,3,44,1,43,4,44,1,43,3,44,1,43,3,44,1,43,3,44,1,43,2,42,1,43,25,44,8,42,3,44,1,43,4,42,11,41,1,42,1,40,1,13,1,6,1,4,1,3,2,1,7,0,1,1,1,2,1,3,1,5,1,6,1,15,1,38,2,40,3,38,1,40,1,41,1,42,1,41,1,40,4,38,4,40,2,38,2,40,11,38,6,36,1,33,3,36,1,33,11,36,4,33,1,29,1,33,1,29,3,33,111,29,9,36,4,33,1,29,1,33,1,36,1,40,2,41,1,40,1,36,1,13,1,7,1,6,1,4,6,0,10,1,23,2,2,3,4,2,2,1,2,2,1,3,1,4,1,5,1,6,1,7,1,36,2,41,1,42,1,41,4,42,1,44,1,29,1,39,2,44,1,37,1,39,3,41,1,42,1,44,4,42,1,41,1,42,1,44,63,42,1,44,2,42,1,44,18,42,4,41,108,44,1,46,1,47,1,46,1,47,4,44,1,42,1,36,1,6,1,4,1,1,17,0,1,1,1,3,1,4,4,3,1,4,1,5,1,6,1,7,1,33,4,41,4,42,2,41,2,40,1,36,1,33,3,36,4,37,2,36,1,33,14,29,2,33,2,36,1,37,2,36,1,37,1,36,1,37,4,36,2,37,4,36,3,33,1,29,2,33,34,29,9,26,4,29,8,26,59,29,1,36,2,40,1,29,1,7,1,6,1,5,1,4,1,2,1,1,4,0,7,1,26,2,3,3,3,2,1,1,1,3,2,4,2,5,2,6,1,13,1,29,1,40,1,44,2,46,2,44,5,42,3,44,2,47,4,44,2,41,74,44,1,47,20,44,1,40,1,41,1,42,3,41,1,42,2,41,55,42,1,47,1,44,42,42,3,41,1,36,1,7,1,6,7,5,1,4,31,0,1,2,1,4,1,5,4,4,3,5,1,6,1,7,1,15,1,36,2,40,2,36,2,29,1,30,1,33,1,29,1,30,1,29,1,33,15,29,2,30,5,29,1,33,16,36,2,33,8,29,28,26,1,29,29,26,9,29,2,30,34,29,1,40,1,33,1,6,1,4,1,2,1,1,3,0,3,1,36,2,3,1,1,2,1,3,1,5,1,6,1,8,1,33,1,38,1,40,1,42,2,44,1,41,3,40,7,41,86,42,1,44,1,5,1,37,1,47,17,42,8,41,1,40,3,41,2,42,3,41,2,42,5,41,4,42,2,41,4,42,4,41,5,42,21,41,1,44,1,29,1,39,1,44,2,41,1,42,5,41,4,42,6,41,2,42,6,41,3,42,1,41,1,42,10,41,1,38,1,29,1,6,1,4,1,1,52,0,1,1,1,3,1,5,1,7,1,36,1,40,2,38,2,36,1,30,2,29,4,30,10,29,2,30,2,29,3,30,1,29,1,30,1,29,2,30,1,29,1,30,1,29,2,33,11,36,3,33,1,36,3,33,1,29,2,30,1,33,2,29,1,30,8,29,3,26,5,29,1,30,1,29,1,33,4,29,2,30,18,26,7,29,2,30,5,29,2,30,2,33,2,30,2,29,12,26,6,30,1,29,1,30,11,29,1,38,1,7,1,1,3,0,10,1,3,2,1,3,1,4,1,2,2,1,6,2,15,1,1,2,2,3,1,4,2,5,1,6,1,7,1,29,1,40,1,42,1,41,9,40,1,41,2,40,1,41,1,40,8,41,1,42,7,41,2,42,7,41,1,42,4,41,1,40,2,41,1,42,13,41,1,40,3,41,1,42,7,41,1,42,4,41,1,40,11,41,1,42,13,41,1,37,2,41,1,42,8,41,1,42,20,41,1,40,17,41,33,40,1,41,1,6,1,37,1,41,40,40,1,38,1,36,1,6,11,1,48,0,1,4,1,5,2,6,1,8,1,29,2,38,1,36,2,30,3,33,8,30,1,29,2,30,5,29,1,30,3,29,8,30,3,33,6,36,2,29,4,30,6,29,1,30,1,29,1,30,3,29,1,30,1,29,2,30,1,29,1,33,5,36,3,33,1,36,3,30,2,29,1,30,3,29,9,30,1,29,1,30,3,29,2,30,2,29,6,30,4,29,1,30,4,29,16,26,6,29,1,30,2,26,1,15,2,26,1,29,4,30,1,29,1,38,1,42,1,7,9,5,3,6,2,7,1,13,1,15,1,33,1,6,1,3,5,1,2,2,2,3,2,4,4,5,8,6,1,7,1,8,1,15,1,30,1,36,1,40,1,41,1,44,1,41,2,40,1,38,8,40,6,41,26,40,1,41,64,40,1,41,32,40,1,47,24,40,2,38,5,40,3,38,17,40,1,44,39,40,3,38,1,40,1,38,1,13,1,6,1,5,1,4,1,3,2,2,8,1,3,2,19,1,28,0,1,2,1,4,1,5,1,7,1,36,1,33,3,29,1,30,16,33,3,30,2,33,7,30,2,33,8,36,3,33,4,30,1,29,3,26,6,15,1,30,1,26,5,30,5,33,1,29,2,30,1,29,1,30,3,36,3,33,7,30,2,29,6,30,9,26,4,30,5,26,22,15,1,29,1,36,2,38,2,36,1,33,2,36,1,33,1,36,1,33,1,8,1,6,1,5,1,4,2,2,1,3,1,4,12,5,6,6,2,7,1,13,1,15,1,30,1,36,1,38,3,40,1,41,11,40,1,38,3,36,16,38,126,40,1,42,1,6,1,29,1,42,19,40,10,38,4,36,12,38,4,40,3,38,2,40,1,38,10,40,1,38,29,40,1,41,1,40,1,36,1,26,1,13,1,7,2,6,1,5,2,4,1,3,1,2,6,1,14,2,12,1,22,0,1,1,1,5,1,30,1,36,1,30,1,29,1,30,2,26,6,30,6,33,1,35,2,36,3,33,4,30,3,33,2,36,1,33,10,30,1,29,9,30,1,29,2,26,2,15,1,27,5,26,1,30,1,29,5,30,1,29,2,30,1,26,1,30,1,29,1,30,1,33,5,30,4,29,4,30,6,26,18,15,8,13,6,15,3,26,1,30,1,33,1,38,1,26,1,6,2,5,1,4,4,3,1,2,1,3,1,2,17,0,1,2,2,4,1,13,1,41,1,40,5,38,2,36,1,35,1,33,6,30,2,33,2,30,4,33,5,36,1,38,3,36,14,38,5,40,2,38,34,40,3,38,3,40,5,38,3,40,4,38,5,40,3,38,12,40,1,38,1,40,3,38,4,40,3,38,5,40,1,38,2,40,1,38,8,40,3,38,15,40,1,15,1,38,8,40,5,38,2,40,5,38,4,36,1,35,11,36,18,38,1,40,4,38,2,40,2,38,7,40,1,38,5,40,1,38,2,40,1,38,11,40,7,38,7,40,1,38,1,35,1,26,1,8,1,7,1,6,2,5,1,4,1,3,4,1,10,2,2,1,1,2,20,1,13,0,1,5,1,8,2,13,1,30,2,36,1,30,1,26,1,15,1,26,2,15,3,26,5,15,1,26,3,15,1,26,1,15,15,26,1,15,5,26,1,15,1,26,1,27,4,26,1,15,1,26,1,36,2,38,1,36,3,33,2,38,1,33,1,26,5,15,1,26,1,15,4,26,1,15,44,13,4,15,2,26,1,30,1,29,4,30,1,7,1,4,1,1,12,0,9,1,1,2,1,4,1,5,2,6,1,7,1,13,1,29,1,38,1,40,1,33,2,30,1,27,14,30,5,33,1,36,4,33,7,36,23,38,8,40,2,38,17,40,84,38,1,40,2,38,5,40,3,38,3,40,1,38,5,40,3,38,4,36,1,35,4,30,7,33,1,35,1,36,3,33,1,35,2,36,2,38,3,36,1,38,5,36,7,38,2,36,4,38,3,40,1,38,3,40,2,38,7,40,1,38,8,40,17,38,3,36,1,38,4,40,1,36,1,15,1,6,2,5,1,4,1,2,8,1,16,2,3,1,2,2,12,1,6,0,2,1,1,2,1,4,1,5,1,7,1,27,1,36,1,26,40,13,1,8,2,13,1,15,1,30,1,26,1,6,1,5,1,4,4,3,1,4,1,5,1,6,1,30,1,33,3,30,3,33,1,27,1,15,2,13,1,15,1,26,2,30,1,26,4,13,1,8,1,13,10,8,8,13,13,8,6,13,2,15,3,26,2,30,1,27,1,33,1,8,1,5,5,6,1,5,1,4,1,2,1,1,1,2,8,4,2,5,2,6,1,8,4,36,1,33,1,30,1,26,2,15,5,26,4,27,13,30,9,33,11,36,1,35,1,36,5,38,3,36,1,38,3,40,2,38,8,40,2,38,5,40,5,38,4,40,105,38,1,36,5,38,1,36,2,35,1,33,17,30,1,32,2,33,1,35,2,36,1,35,1,36,1,35,1,36,3,35,1,33,1,35,3,36,3,33,1,35,4,36,37,38,1,36,1,38,12,36,3,38,1,36,1,30,1,8,2,6,2,5,1,4,1,3,2,2,26,1,5,2,6,1,8,0,1,2,1,5,1,15,1,26,1,14,3,13,4,15,3,13,1,8,19,13,7,8,1,13,2,30,1,15,1,13,1,6,1,2,10,0,1,3,1,5,1,4,1,3,2,4,1,5,1,4,1,3,1,2,2,1,2,2,1,4,1,5,1,6,3,7,1,8,2,13,16,8,2,13,1,15,1,26,1,27,9,30,1,33,3,30,1,27,3,26,3,15,4,26,1,27,1,33,3,36,4,33,1,30,1,8,1,7,1,13,1,27,3,30,2,27,1,30,1,35,1,36,1,35,1,36,1,35,1,30,1,15,4,13,5,15,8,26,10,27,12,30,6,33,1,35,2,33,1,35,1,36,2,35,4,36,1,38,3,36,30,38,82,36,3,38,6,36,13,38,1,36,1,38,5,36,1,35,2,33,5,30,1,27,4,26,8,27,2,30,1,32,3,33,3,32,1,33,2,32,2,33,2,35,3,33,3,30,3,33,1,35,17,38,16,36,4,38,3,36,2,35,1,30,1,27,1,15,1,13,1,8,1,13,1,15,1,27,2,30,1,33,2,30,1,35,4,38,1,36,1,35,1,27,1,13,2,7,2,6,3,5,14,4,1,3,2,2,18,1,6,0,1,6,1,38,1,30,1,26,1,15,1,8,5,7,1,13,3,30,1,26,1,15,1,13,1,8,9,13,1,10,10,8,1,13,1,7,1,5,1,4,1,1,30,0,2,1,1,2,1,3,1,5,2,13,1,8,1,10,1,13,1,10,1,8,2,13,1,10,1,8,1,13,1,15,1,26,2,27,1,15,1,8,1,7,2,6,13,5,2,6,1,7,1,13,1,26,1,30,2,33,1,30,1,26,4,15,2,13,2,15,4,13,2,15,1,14,13,13,1,14,9,15,3,26,3,15,5,26,1,15,1,26,2,27,1,26,5,27,13,30,7,33,1,35,3,33,1,35,4,36,3,35,3,36,4,38,3,36,1,38,5,36,8,38,6,36,2,38,30,36,1,38,45,36,3,38,10,36,9,38,1,36,3,38,4,36,2,33,3,32,5,30,12,27,4,30,5,32,3,30,4,33,2,30,2,32,2,30,4,35,1,36,3,38,1,36,6,38,6,36,1,35,2,33,1,32,1,33,1,32,2,33,2,35,3,33,2,35,1,33,2,30,2,33,2,36,1,35,1,33,1,27,1,15,1,8,6,7,1,8,1,13,1,27,4,30,5,27,2,30,1,32,1,35,3,36,1,35,1,33,1,32,1,30,2,27,3,26,1,15,3,26,2,27,1,26,1,13,2,7,7,6,15,5,3,6,1,5,1,4,1,2,1,1,6,0,1,1,1,3,1,4,1,5,1,6,1,7,1,15,1,13,20,8,1,13,1,7,1,4,2,3,1,2,8,1,1,0,12,1,1,2,1,3,4,4,2,5,1,6,3,7,5,8,1,10,2,8,1,13,1,15,2,27,1,8,1,6,2,5,1,4,1,2,1,1,19,0,1,1,1,2,1,4,1,5,1,6,1,8,1,32,1,33,1,26,6,15,6,26,1,15,1,14,14,13,1,14,3,13,1,15,1,14,1,13,1,14,8,15,7,26,1,15,2,26,2,27,1,26,5,27,2,30,2,27,16,30,1,33,2,35,1,33,1,35,1,33,3,35,1,36,2,38,3,36,3,38,5,36,7,38,5,36,4,38,19,36,2,35,68,36,1,35,7,36,4,35,2,33,3,35,1,33,1,35,2,33,1,32,8,30,1,27,8,26,1,28,1,30,2,27,1,31,5,33,2,32,6,33,2,35,2,33,4,35,13,36,2,35,2,32,1,33,3,32,1,30,1,32,10,30,1,32,1,30,4,27,5,26,1,27,4,26,2,15,2,27,4,26,7,27,1,26,7,15,8,26,6,15,2,26,1,27,7,30,2,32,10,30,1,35,1,13,1,4,1,1,17,0,1,6,1,30,5,8,3,7,6,8,3,7,3,8,1,7,1,13,2,26,1,15,1,8,1,7,7,6,3,5,1,4,1,2,3,3,2,4,1,5,1,7,1,13,1,14,1,30,1,33,1,35,1,33,2,35,1,33,1,30,1,27,1,26,2,14,1,26,2,27,2,30,1,27,2,30,1,13,1,6,1,4,1,1,31,0,1,3,1,6,3,7,11,6,1,7,1,14,1,13,1,10,12,13,1,14,2,13,2,14,1,13,1,15,2,14,11,15,2,26,2,15,2,26,1,15,2,26,1,27,2,26,6,27,3,30,2,32,3,30,1,32,1,33,2,32,4,33,4,35,3,36,1,35,13,36,2,35,8,36,1,35,2,36,1,35,3,36,91,35,4,36,7,35,5,33,1,35,2,32,1,30,1,32,7,30,5,27,3,26,1,27,4,30,4,32,4,30,4,32,4,35,1,32,1,33,4,35,4,36,13,35,1,32,4,27,1,32,3,30,1,27,3,30,4,32,1,30,1,27,2,26,2,15,1,14,1,13,5,14,1,13,5,14,2,13,2,14,1,15,2,26,4,27,6,26,3,15,4,26,12,14,1,13,2,14,1,13,1,14,7,10,7,8,1,13,1,8,1,5,13,4,3,5,2,6,1,10,1,14,21,8,3,7,2,8,1,14,1,13,1,26,1,30,1,35,3,33,1,32,1,30,1,27,1,8,3,7,6,6,9,5,5,6,6,5,1,4,1,1,50,0,1,4,1,13,1,15,1,14,1,10,1,13,13,14,1,13,10,14,3,15,4,26,2,15,3,26,1,15,4,26,1,15,1,26,8,27,2,30,1,27,3,30,1,32,2,30,4,32,25,35,3,36,2,35,1,36,3,35,4,36,1,35,2,36,1,35,1,33,1,30,1,33,2,32,1,33,1,32,30,33,1,32,35,33,5,35,2,36,3,35,1,33,1,32,5,35,1,36,8,35,2,32,1,31,1,30,3,32,2,31,8,30,1,31,2,30,1,31,4,32,2,30,1,31,3,32,2,31,1,30,3,31,8,32,1,31,1,32,1,34,1,33,12,35,1,33,1,32,2,33,3,35,1,30,4,27,2,30,1,31,2,30,2,27,1,30,4,32,2,28,1,27,1,26,2,14,1,13,3,14,7,13,2,14,2,13,1,14,1,13,3,14,3,15,1,26,11,15,23,14,1,13,1,14,2,13,4,14,1,10,2,8,1,14,2,30,2,26,1,15,6,14,1,15,3,26,2,27,2,26,1,13,1,8,13,7,2,8,4,7,2,8,5,7,2,8,1,6,1,5,2,4,1,3,3,2,4,1,62,0,5,1,2,0,3,1,1,2,1,3,1,4,2,5,1,6,1,7,2,14,2,10,2,13,1,14,3,10,1,13,3,14,4,10,22,14,8,15,4,26,4,27,1,26,1,27,1,28,6,27,4,30,1,32,6,35,2,32,11,35,1,33,1,35,1,33,8,35,1,36,11,35,1,33,1,32,1,33,8,35,4,33,4,35,2,33,34,35,3,33,3,35,9,33,5,35,1,32,7,35,1,33,1,32,9,35,3,34,1,35,1,34,3,31,1,28,3,32,4,30,2,28,1,30,1,28,2,27,1,28,1,30,1,28,1,27,4,32,2,28,1,31,4,32,2,30,12,32,1,34,2,35,2,34,1,33,9,35,1,33,1,30,2,32,1,34,2,35,2,32,9,30,1,28,5,27,1,26,1,21,1,26,1,14,1,13,1,14,1,13,10,14,2,13,2,14,2,10,7,14,1,17,3,14,3,17,4,15,7,14,2,13,1,14,2,13,1,14,5,13,5,14,8,10,4,8,2,7,8,8,13,7,3,8,21,7,1,14,1,7,1,4,1,1,7,0,6,1,6,2,4,1,15,2,20,1,11,2,8,1,3,2,1,5,2,7,1,13,1,26,2,27,1,15,1,13,4,8,11,10,5,14,5,13,7,14,1,15,6,17,5,15,4,17,1,15,4,26,2,27,3,26,4,27,2,28,5,30,1,31,1,32,1,30,5,32,4,35,2,32,1,35,3,32,4,35,6,32,1,33,1,34,9,35,1,33,4,32,2,34,68,33,2,35,1,34,3,35,2,32,1,34,1,35,2,32,4,35,1,34,1,32,2,34,1,35,2,34,1,35,3,34,1,32,1,31,2,28,1,27,1,31,3,32,1,31,2,28,1,27,2,28,3,27,3,28,1,27,1,28,3,31,3,32,1,31,3,32,1,31,2,32,11,31,1,32,3,35,1,34,1,32,6,35,1,34,13,32,3,28,4,32,5,28,1,27,1,21,3,14,1,10,6,14,1,10,12,14,1,10,39,14,9,10,25,8,1,7,3,8,18,7,4,8,2,10,1,7,3,6,4,5,2,4,2,3,10,2,1,3,5,2,3,3,27,2,4,3,2,2,2,3,1,2,3,3,1,4,5,5,3,6,1,7,1,8,2,14,1,10,7,8,13,10,18,14,15,15,1,17,1,21,3,26,1,27,4,26,4,27,1,28,3,32,2,30,3,32,1,31,3,32,1,31,2,32,1,34,1,35,1,34,1,32,1,31,1,32,1,35,1,32,1,31,1,30,2,35,10,32,1,34,5,35,3,32,2,27,2,28,2,31,2,28,1,27,3,28,1,27,4,28,4,27,4,28,3,27,6,28,2,27,7,28,2,27,6,28,3,27,23,28,1,32,2,35,1,32,13,35,1,32,3,35,1,34,11,32,1,31,1,28,12,27,1,26,1,27,2,28,4,27,3,28,1,27,1,28,3,31,1,27,3,31,1,27,6,31,3,32,1,31,5,32,2,31,1,28,1,31,3,32,1,30,1,32,2,35,3,32,1,30,1,28,1,27,1,28,2,32,1,30,6,28,1,26,1,17,16,14,1,17,1,21,1,15,1,21,1,22,1,27,2,22,1,26,1,21,4,26,7,21,24,14,1,10,2,14,4,10,3,14,1,10,2,8,10,10,13,8,2,7,10,8,2,7,2,8,1,7,9,8,1,7,2,8,7,14,1,10,2,7,1,5,1,2,1,1,4,0,4,1,23,2,4,1,8,0,1,1,2,2,1,4,1,5,2,6,5,7,1,8,1,10,1,14,1,17,1,15,2,26,1,21,3,14,1,10,7,8,7,10,1,14,10,10,20,14,4,21,2,15,5,26,1,21,1,27,4,28,5,27,3,28,1,31,12,32,2,34,3,35,2,32,21,35,3,34,1,30,1,32,1,34,2,31,1,32,9,31,1,27,1,31,1,32,5,31,1,28,1,27,4,31,10,32,1,31,8,32,1,31,14,32,3,31,6,32,2,31,6,32,2,35,2,34,9,35,1,34,9,35,1,34,6,32,1,31,3,27,1,28,1,31,1,28,13,27,1,28,8,27,1,31,1,32,1,28,2,31,1,32,3,31,3,32,1,31,1,28,2,27,2,28,2,31,11,28,1,32,1,31,2,32,1,31,1,28,1,31,5,28,2,31,1,28,1,31,1,28,1,27,1,26,1,21,9,14,3,10,2,14,1,10,2,8,1,10,1,14,1,17,2,21,1,27,1,28,3,27,3,26,1,22,1,27,1,22,1,21,3,26,2,21,5,17,10,14,2,10,2,14,10,10,1,8,3,10,9,8,1,10,3,8,1,10,1,8,3,10,2,8,1,10,9,14,8,8,10,7,3,8,2,7,2,8,5,7,1,8,2,7,2,8,1,9,1,7,6,6,4,5,2,4,5,3,8,2,4,3,5,4,2,5,6,4,7,5,1,6,1,17,1,14,1,8,1,10,5,8,3,7,3,8,1,7,9,8,1,10,3,14,1,10,2,8,3,10,2,8,5,10,1,8,7,10,7,14,1,17,1,21,1,26,1,22,3,27,1,31,1,27,3,22,1,21,2,17,4,21,1,26,4,27,5,28,1,32,4,28,1,27,2,28,2,31,2,27,4,28,2,32,2,34,3,35,2,34,3,35,1,34,3,35,2,34,8,35,2,34,1,32,1,34,1,35,1,34,1,35,10,32,1,28,3,31,2,32,2,30,2,32,1,31,1,28,1,31,55,32,1,35,6,34,1,35,18,34,5,31,2,28,4,32,1,31,4,28,4,22,15,28,1,27,11,28,1,22,7,28,3,27,2,28,3,27,1,28,1,31,1,28,1,27,12,28,2,31,1,28,2,27,5,21,7,17,3,14,2,10,2,14,1,17,1,22,1,27,6,22,1,21,1,26,1,21,2,22,1,26,1,27,1,31,1,28,1,22,1,21,1,17,12,14,13,10,1,9,2,10,1,14,3,10,4,14,1,17,1,21,1,17,3,14,1,10,1,8,1,9,5,8,3,7,10,6,7,7,2,8,5,10,1,9,14,8,5,7,2,8,3,10,7,14,1,10,1,8,5,7,7,6,6,7,3,8,1,10,10,14,1,17,3,21,1,15,1,10,3,7,18,8,1,9,1,8,5,9,5,8,1,10,2,9,15,10,5,14,1,10,2,7,5,6,4,5,2,6,1,7,7,17,1,21,1,15,1,21,4,22,9,27,3,28,1,27,1,31,1,28,4,27,9,31,1,32,2,31,1,32,5,31,1,27,5,31,5,32,1,34,1,32,2,31,3,28,5,31,4,28,1,31,2,32,2,31,4,28,3,34,1,32,4,28,1,31,1,28,2,32,3,31,3,28,1,31,1,34,1,32,3,31,1,28,1,31,1,28,2,32,3,31,2,28,2,31,1,34,1,32,3,31,1,28,1,31,1,28,2,32,3,31,2,28,2,31,1,34,1,32,1,31,2,34,1,31,2,32,1,34,1,32,1,34,3,32,1,31,3,34,1,31,3,34,1,32,3,34,2,32,11,34,1,32,1,28,3,27,4,28,10,27,2,22,1,27,4,28,4,27,4,28,5,27,4,28,1,27,8,31,8,32,1,34,3,31,2,32,1,31,1,32,2,31,1,28,2,27,3,31,1,27,1,22,3,21,1,22,1,28,1,31,3,35,1,31,1,28,1,21,4,17,3,21,5,27,1,28,1,31,1,22,1,26,1,27,1,22,1,27,1,22,2,21,3,17,1,21,3,17,1,14,1,17,4,14,5,10,1,14,4,10,2,14,4,10,1,11,1,10,1,14,1,10,1,7,3,6,3,5,6,4,7,3,2,2,7,1,2,2,2,3,8,4,4,5,1,6,1,7,6,8,6,7,7,8,9,7,4,8,1,9,4,10,1,8,4,10,8,8,19,7,1,8,1,9,1,11,2,10,1,9,27,8,2,9,1,10,1,9,3,10,1,14,1,11,7,10,8,14,1,8,9,6,3,7,1,8,21,17,2,14,1,17,2,22,1,21,2,22,3,21,1,31,1,28,3,27,1,28,3,31,1,28,3,31,1,34,1,31,1,28,3,31,3,27,4,31,2,27,3,22,2,27,2,28,2,31,1,28,1,27,3,28,1,31,2,32,1,28,1,27,1,28,3,27,1,31,1,34,2,32,1,27,1,22,2,27,4,28,1,31,3,27,1,28,1,31,3,32,1,31,3,27,1,28,3,32,1,31,3,27,1,28,1,31,3,32,1,31,3,27,1,28,3,32,1,31,3,27,1,28,1,31,3,32,1,31,4,27,1,31,2,32,3,31,1,32,6,31,1,32,2,34,1,31,1,32,2,34,2,31,2,34,1,32,1,31,3,32,11,31,1,32,7,31,2,32,4,28,3,31,1,32,7,31,2,32,7,31,1,32,7,31,2,32,1,31,1,27,3,28,8,31,1,27,8,31,4,27,1,31,1,21,1,25,1,21,1,31,1,34,1,31,1,28,1,22,1,17,1,14,1,6,3,5,1,6,1,7,1,11,1,27,4,28,1,31,1,32,1,31,1,27,1,21,1,25,2,21,5,14,1,17,2,14,3,17,1,21,2,17,3,14,22,10,1,12,1,9,1,7,25,6,7,7,12,6,2,7,1,8,1,7,1,8,4,7,1,8,5,7,6,6,14,7,4,8,3,7,2,8,19,7,5,8,5,7,4,6,2,7,4,8,2,7,14,8,1,11,3,14,4,8,4,10,1,9,2,8,5,9,9,10,1,14,1,17,6,21,1,17,1,21,4,17,5,14,4,17,1,14,14,17,3,21,1,27,4,21,2,27,2,21,1,27,2,28,1,22,1,27,1,28,4,32,1,28,1,27,7,31,1,32,2,31,2,28,1,27,4,31,1,28,2,31,2,32,5,31,1,28,1,31,1,28,1,27,1,28,3,32,4,31,2,28,54,31,2,28,1,31,1,27,1,28,1,31,1,28,2,31,1,28,2,31,1,28,3,31,1,28,7,31,1,28,4,31,1,28,3,31,1,28,12,31,1,28,16,31,1,28,7,31,1,28,8,31,1,28,12,31,1,28,2,31,1,27,1,21,4,31,1,27,2,28,2,31,4,27,1,26,1,27,1,28,1,8,1,6,2,5,2,4,1,3,1,2,1,1,2,0,1,1,1,2,1,3,1,4,3,5,4,6,1,7,1,9,3,21,2,17,1,14,4,17,2,14,3,17,3,14,11,10,3,11,1,10,1,8,10,10,2,14,2,17,2,21,5,17,1,21,1,25,2,28,2,27,2,31,2,32,2,31,4,27,1,17,1,8,5,7,1,8,1,12,1,21,1,31,1,21,4,17,1,16,2,14,1,11,9,8,3,7,20,6,1,7,7,8,2,7,23,8,1,9,1,7,3,6,4,5,2,6,1,7,1,8,1,10,2,8,1,10,1,14,4,17,1,16,1,14,1,12,1,10,2,9,1,14,2,17,1,7,3,6,1,5,4,4,3,5,3,6,1,8,2,14,11,12,1,14,1,17,3,14,1,11,3,12,4,14,1,16,3,14,3,17,2,21,2,17,1,14,1,17,7,21,2,27,1,21,1,27,1,21,1,27,1,28,6,27,4,21,1,22,3,27,1,21,1,22,7,27,1,28,1,31,1,27,1,31,9,27,1,28,5,27,1,28,3,31,1,28,2,27,1,22,2,27,2,28,1,27,4,31,1,27,1,28,1,27,2,28,23,27,1,28,29,27,3,31,1,28,1,27,2,28,1,31,2,28,2,27,1,28,5,31,1,28,3,31,2,28,1,31,2,28,3,31,2,28,3,31,1,28,3,31,2,28,2,31,1,28,4,31,1,28,2,31,4,28,1,31,2,28,3,31,5,28,2,31,1,28,4,31,2,28,3,31,3,28,1,31,1,28,2,31,10,28,1,31,1,28,6,31,2,28,1,31,3,28,3,31,1,28,1,22,1,25,1,7,1,6,21,5,1,6,1,17,1,21,1,17,1,14,3,16,2,17,1,16,1,17,1,21,1,23,1,25,2,27,1,25,2,28,1,27,1,25,4,21,5,17,1,16,3,17,2,21,1,25,1,27,2,31,1,27,2,21,2,17,1,16,1,14,2,11,1,9,1,8,2,9,2,8,1,7,3,6,10,5,2,4,1,2,1,1,6,0,1,1,1,2,1,4,1,6,8,7,2,8,1,10,2,9,6,8,1,9,8,10,1,9,9,8,5,10,1,12,1,14,2,17,2,14,1,12,6,10,3,14,1,10,14,8,2,9,1,8,2,10,1,12,1,11,1,12,1,14,1,12,2,10,1,8,1,9,1,8,1,7,2,6,3,5,3,4,3,3,1,4,3,5,8,4,2,5,1,6,1,7,1,8,1,14,1,10,3,12,2,11,1,12,2,14,1,16,3,12,4,14,2,11,1,12,5,14,1,11,1,14,7,17,3,16,2,12,1,14,1,17,3,21,1,17,2,21,3,22,2,21,1,25,2,28,1,27,1,25,3,27,2,21,2,22,1,25,2,28,5,31,1,28,1,27,4,28,1,31,1,28,7,31,3,28,5,31,5,28,2,31,2,27,4,28,4,31,2,28,1,27,1,28,5,31,3,28,5,31,4,28,5,31,3,28,5,31,4,28,5,31,3,28,5,31,4,28,5,31,1,27,1,31,1,25,1,20,1,27,4,28,2,27,1,31,1,28,1,27,4,28,3,27,3,28,1,31,1,28,4,27,1,31,12,28,4,27,1,31,7,28,5,27,3,28,1,31,1,27,4,28,4,27,12,28,1,25,1,22,1,27,2,28,4,31,1,27,4,28,3,27,1,28,1,31,1,28,1,31,1,28,1,27,4,28,1,25,1,22,1,27,2,31,1,32,3,31,1,27,1,25,2,21,4,25,1,27,2,25,1,21,1,17,1,14,1,16,2,17,1,10,2,12,1,11,2,12,1,16,2,12,1,14,1,8,1,7,5,6,6,5,13,4,4,5,4,6,2,7,1,6,2,5,6,4,1,3,1,2,4,1,22,0,6,2,2,3,2,4,1,5,1,7,14,8,3,7,6,8,1,7,1,8,2,7,6,6,5,5,2,4,4,3,1,4,1,5,1,6,1,7,1,10,1,9,18,8,2,7,5,8,1,9,1,7,1,6,14,5,7,6,3,7,1,8,2,10,1,9,2,8,1,9,1,10,3,8,1,9,6,10,1,12,2,10,1,12,5,10,1,12,1,10,1,12,2,10,1,12,1,11,1,12,2,10,1,12,3,10,4,12,1,16,3,17,7,21,1,17,1,16,3,17,9,21,1,27,1,28,2,27,5,25,5,22,3,25,1,22,4,21,17,25,5,22,4,25,4,21,3,25,1,22,13,25,1,21,4,25,3,21,9,25,1,21,4,25,3,21,9,25,1,21,2,25,1,22,3,21,1,17,1,21,1,25,5,27,1,25,1,21,1,25,1,27,1,25,1,23,4,25,1,21,1,25,1,27,6,25,1,21,4,25,1,23,1,25,2,21,1,25,1,27,1,25,1,23,4,25,1,21,2,25,2,21,1,25,1,27,1,23,1,21,4,25,1,21,1,27,1,25,1,17,1,25,2,27,5,25,1,23,1,21,1,27,1,21,3,25,3,21,10,27,1,25,1,17,1,25,2,27,5,25,1,21,1,23,1,27,3,25,1,27,6,25,16,21,1,22,1,17,1,16,3,17,1,16,3,12,3,16,1,17,1,10,2,16,1,7,1,6,4,5,12,4,7,3,9,2,5,3,17,2,1,3,2,5,4,6,19,5,2,6,2,7,21,8,2,7,1,8,1,7,6,6,14,5,1,6,1,7,28,8,1,9,1,10,1,11,9,12,2,17,1,16,2,17,1,16,2,12,3,10,1,11,1,12,1,16,2,11,4,9,1,10,2,11,1,12,1,11,4,9,1,10,4,12,4,10,4,12,3,10,2,12,1,14,3,12,1,16,6,12,5,17,1,21,2,22,2,21,2,22,1,21,1,17,18,21,6,25,1,21,8,25,2,21,1,25,1,21,2,25,1,22,1,25,2,21,2,25,1,27,8,25,1,21,7,25,1,22,2,21,1,25,1,21,1,25,1,23,1,25,3,21,6,25,2,21,8,25,1,21,7,25,1,21,3,25,1,23,4,25,1,21,7,25,1,21,3,25,1,21,1,20,2,21,1,20,1,21,7,25,1,23,1,21,1,24,1,21,1,20,8,25,2,21,1,25,2,21,1,23,4,25,1,21,1,25,1,24,9,25,1,23,11,25,1,24,1,20,1,21,1,20,1,17,4,25,3,21,2,24,1,21,6,25,2,20,10,21,1,20,1,17,4,25,4,21,2,20,1,25,1,21,1,24,15,25,1,21,1,19,1,17,2,16,1,20,3,12,1,16,1,12,3,16,9,12,1,11,1,12,1,11,1,12,1,16,1,17,1,16,2,17,1,18,3,17,1,16,1,12,1,11,1,10,1,9,2,8,15,7,8,6,16,5,1,6,1,7,1,9,3,12,1,11,2,12,1,11,1,9,2,8,3,9,1,10,3,9,1,10,1,9,1,10,1,9,1,11,1,12,1,16,1,12,1,10,11,9,5,8,4,9,5,8,1,9,1,11,1,12,1,16,4,12,1,16,5,17,1,20,1,12,4,17,2,12,1,10,4,9,1,8,25,9,4,8,4,9,7,8,7,9,2,10,2,11,5,10,5,11,4,10,2,11,2,12,4,11,3,12,1,11,1,12,2,11,1,12,1,11,12,12,11,16,1,17,1,21,2,25,1,24,1,19,1,16,2,17,1,21,1,24,1,21,1,16,2,17,1,21,1,25,1,24,2,20,1,25,1,21,1,20,3,25,1,23,9,25,1,21,19,25,1,23,4,25,2,21,1,25,1,20,1,21,1,23,20,25,1,20,2,25,1,21,1,20,1,21,1,25,1,20,1,24,3,25,2,21,1,24,1,21,1,20,12,25,2,21,1,24,1,21,1,20,2,21,3,20,8,21,3,20,1,17,4,21,1,23,4,21,2,20,2,17,3,21,4,20,10,21,1,23,2,21,2,23,9,21,1,20,1,21,1,23,3,21,3,20,2,21,3,20,2,21,3,20,2,21,10,20,5,21,1,23,4,19,3,17,1,16,1,17,15,20,2,17,1,16,3,17,3,11,2,16,2,17,1,16,2,17,2,16,1,17,1,16,1,17,1,12,2,16,1,19,1,17,4,11,1,12,1,16,2,17,1,16,2,11,8,16,2,17,1,20,2,17,4,16,2,17,1,21,2,17,1,16,4,17,2,16,4,17,1,16,1,12,5,16,5,17,1,16,1,10,6,8,6,9,3,10,6,9,1,8,4,9,7,10,26,9,2,8,6,9,1,8,2,9,1,11,51,9,1,10,3,11,3,12,16,11,2,12,1,16,1,12,2,16,1,11,1,16,4,11,1,16,3,17,4,16,6,17,4,16,4,17,6,16,3,17,1,16,3,11,5,17,2,16,1,17,3,20,2,21,1,20,2,17,6,21,2,17,1,20,2,21,5,20,4,21,2,23,1,21,2,17,1,20,14,21,1,20,1,17,1,20,2,21,5,20,14,21,1,17,3,20,1,21,2,20,1,17,1,20,4,21,3,20,1,17,4,21,1,23,8,21,4,20,1,23,3,24,1,23,1,24,14,25,1,24,1,21,3,20,1,21,15,25,1,24,1,21,4,20,1,21,2,25,1,23,5,21,7,25,1,24,1,21,2,25,1,17,1,21,1,25,1,21,4,24,2,21,3,24,1,21,1,24,15,25,1,21,7,20,25,21,1,20,11,21,1,20,5,21,1,20,13,16,2,11,1,16,1,12,1,11,5,12,4,11,2,12,1,11,1,12,26,11,33,12,21,11,2,12,4,11,4,12,2,11,1,12,55,11,2,12,7,16,2,12,32,16,24,17,1,12,1,16,1,20,2,21,1,20,4,21,1,24,13,25,2,21,1,22,2,24,1,25,5,24,1,21,1,23,2,24,1,21,1,24,6,25,1,24,2,21,1,25,2,24,1,21,3,20,1,21,1,24,14,25,1,24,2,21,1,25,1,24,1,23,1,21,2,20,1,21,1,24,19,25,1,23,5,21,1,24,6,25,1,24,2,17,1,22,2,19,1,21,7,25,1,23,6,25,2,20,3,25,1,20,1,19,12,25,1,23,1,25,1,20,1,19,4,25,1,19,2,25,1,17,1,20,3,21,2,20,6,25,1,16,1,23,1,20,1,24,1,25,1,19,1,16,1,19,1,20,1,25,1,20,2,21,1,25,1,23,2,21,1,19,1,16,1,24,11,25,1,23,2,25,1,20,8,21,1,20,1,17,3,20,8,21,1,20,1,17,1,21,1,20,1,17,2,14,2,17,1,12,1,16,2,17,1,16,2,12,5,17,4,12,1,17,17,12,1,10,1,8,27,10,1,8,162,10,34,12,17,17,1,21,8,25,3,23,2,25,1,20,1,19,2,21,1,19,1,23,1,20,1,25,3,21,1,25,1,24,1,20,1,21,1,19,1,17,1,20,1,23,4,25,1,20,1,17,1,21,2,25,1,23,4,25,1,20,1,21,3,25,2,23,1,24,4,25,2,23,1,24,1,25,1,17,1,20,3,25,1,24,3,25,1,24,1,16,2,23,4,25,1,24,2,23,10,25,1,17,1,20,2,21,1,24,2,21,2,25,2,23,2,25,1,17,1,21,1,23,4,21,1,23,1,20,2,24,3,23,1,17,1,21,2,20,1,24,1,23,2,21,1,24,3,23,1,20,1,17,1,23,2,20,2,24,1,20,1,23,1,24,3,23,2,17,1,24,1,20,1,21,2,24,1,21,1,24,1,21,3,23,6,17,1,24,2,20,2,24,1,20,2,16,2,17,1,23,2,17,1,21,1,20,1,21,1,24,1,21,1,20,2,24,2,23,1,21,2,17,1,21,1,20,3,24,1,20,2,24,3,23,1,17,3,20,1,24,1,23,2,21,1,24,4,23,1,20,1,24,2,21,2,24,1,21,1,23,1,24,3,23,1,21,1,17,1,25,2,20,2,21,2,20,1,16,2,17,1,20,1,17,2,16,1,19,3,20,1,19,4,16,1,20,3,17,1,16,4,17,1,16,55,12,1,11,4,12,3,11,8,12,1,11,7,12,2,11,7,12,1,11,6,12,1,11,5,12,1,11,3,12,2,11,11,12,1,10,2,12,1,11,7,12,1,11,7,12,2,11,6,12,5,11,5,12,1,11,48,12,1,16,30,17,1,21,1,24,1,23,1,21,3,20,3,24,1,21,2,24,1,23,3,21,1,24,1,21,1,20,2,24,3,23,3,17,2,24,2,21,3,17,1,23,1,20,1,21,2,24,1,20,2,24,2,23,1,21,3,17,1,20,3,24,1,21,2,17,1,21,1,20,1,21,2,24,2,21,4,23,1,20,3,17,4,24,3,17,1,21,1,20,3,24,1,21,2,24,3,23,3,17,4,24,3,17,1,24,1,20,1,21,2,24,1,20,2,24,3,23,3,17,1,21,3,24,1,21,2,17,1,21,1,20,1,19,1,21,1,25,2,21,1,25,1,21,1,20,1,17,1,21,1,20,1,23,1,21,1,20,3,21,1,20,1,24,1,25,2,21,1,25,4,24,2,25,1,21,1,25,1,24,1,25,1,20,1,23,1,25,3,24,3,25,1,21,1,25,1,24,1,25,1,20,2,25,3,24,7,25,1,21,1,25,1,24,1,25,1,20,2,17,2,25,1,24,2,25,1,23,1,21,1,25,1,24,1,25,1,20,2,25,3,24,2,25,2,21,3,24,1,20,2,25,3,24,2,25,1,21,1,23,2,22,2,21,3,22,3,20,2,17,1,25,2,22,1,20,1,21,3,22,2,21,1,20,3,17,1,20,3,17,1,12,1,16,15,12,1,16,1,12,1,16,1,12,4,16,1,12,5,16,39,12,1,16,3,12,4,11,3,12,1,11,4,12,3,11,2,12,1,11,2,9,4,11,3,9,1,10,1,11,3,12,1,11,3,9,1,10,3,12,1,11,1,9,2,10,1,11,2,12,5,11,1,9,1,11,3,12,1,10,1,9,3,11,2,12,2,11,1,10,1,11,2,10,1,12,3,11,1,10,1,9,2,10,1,11,2,12,2,11,1,10,1,9,2,11,2,12,3,11,1,10,3,9,1,10,6,11,1,9,1,10,1,9,3,11,13,12,4,16,2,12,2,16,1,12,5,16,8,12,5,16,7,12,30,16,1,17,1,21,1,20,3,17,1,16,1,19,1,20,2,21,1,17,1,19,2,20,1,16,1,17,1,21,2,24,1,20,1,25,1,24,1,20,2,21,11,25,1,21,1,25,1,24,1,25,1,20,2,25,3,24,11,25,1,21,1,25,1,24,1,25,2,21,1,25,4,24,10,25,2,21,3,24,1,20,2,25,3,24,11,25,1,21,1,25,1,24,1,25,1,20,2,25,3,24,11,25,2,21,1,24,1,23,1,24,1,23,3,20,1,23,1,21,1,17,2,23,1,24,2,20,2,17,88,25,1,21,4,17,9,25,1,19,1,16,3,17,1,16,2,17,1,20,4,17,6,20,28,17,1,20,12,17,1,20,2,17,1,19,19,17,1,12,2,11,14,17,4,11,1,12,2,11,1,12,2,16,1,12,1,16,3,17,1,16,1,11,3,12,3,16,2,11,2,12,1,16,3,17,1,16,4,11,1,17,1,16,2,17,2,12,2,11,1,16,3,17,1,16,1,12,1,11,2,12,4,17,5,12,4,17,1,12,3,11,1,16,4,17,1,12,1,11,3,12,1,16,4,17,1,16,2,11,1,16,3,17,4,16,4,17,2,16,5,17,1,16,4,17,6,16,44,17,1,20,1,17,1,20,4,17,2,20,1,12,1,11,1,17,2,24,1,20,1,16,1,12,3,16,1,12,2,16,1,21,1,20,1,17,1,20,1,23,1,25,1,24,1,20,2,17,98,25,1,20,1,21,1,24,1,20,1,17,1,24,7,25,1,17,1,20,1,17,1,23,102,25,2,23,6,25,1,23,4,20,9,25,9,20,1,24,4,25,4,20,4,25,1,21,2,20,1,24,3,25,1,24,1,21,4,25,3,20,4,25,2,23,12,25,1,23,2,20,1,23,8,25,1,20,8,25,1,24,7,20,1,25,1,21,3,20,1,21,1,25,1,24,1,20,1,21,2,25,6,20,4,25,1,24,8,20,4,25,1,23,2,20,1,21,4,25,1,21,4,25,2,20,1,24,1,25,1,24,1,25,1,20,1,21,4,25,4,20,4,25,2,21,1,25,1,24,5,20,8,25,1,21,3,20,1,21,4,25,1,20,4,25,1,21,1,20,1,24,1,25,1,24,1,25,7,20,9,25,4,20,4,25,1,21,3,20,1,24,4,25,4,20,4,25,1,23,7,20,1,21,4,25,6,20,1,21,1,25,1,23,1,24,1,23,1,21,3,20,1,21,1,20,1,25,1,27,2,25,1,21,1,20,1,23,1,25,1,24,1,25,2,20,98,25,1,20,1,22,2,20,2,21,4,20,1,21,3,17,2,24,4,20,5,21,2,20,1,21,1,20,2,21,2,20,5,21,2,20,1,21,1,20,3,21,1,20,3,21,2,20,3,21,1,20,3,21,1,20,3,21,1,20,3,21,2,20,3,21,1,20,3,21,1,20,3,21,2,20,2,21,2,20,3,21,1,20,3,21,1,20,3,21,2,20,3,21,1,20,3,21,1,20,1,21,3,20,3,21,2,20,3,21,1,20,1,21,255,20,33,20,4,21,1,22,2,20,1,21,2,20,1,21,2,20,90,21,1,20,1,21,1,24,2,21,1,25,1,21,4,23,1,25,2,20,4,25,3,23,1,24,3,25,1,24,2,23,1,25,1,21,2,25,2,23,4,25,3,23,1,24,1,21,1,25,2,24,1,21,2,25,1,24,1,21,1,24,1,25,2,24,1,21,1,25,2,24,1,21,1,25,2,24,1,21,2,25,1,24,2,21,1,25,2,24,1,21,1,25,2,24,1,21,1,25,2,24,1,21,1,24,1,25,1,24,2,21,1,25,2,24,1,21,1,25,2,24,1,21,2,25,1,24,1,21,1,24,1,25,1,24,2,21,1,25,2,24,1,21,1,25,2,24,1,21,2,25,1,24,1,21,1,24,1,25,1,24,1,23,1,21,1,23,255,20,30,20,4,21,4,25,1,21,1,23,1,24,1,21,1,24,1,25,2,23,1,24,89,25,1,23,255,25,255,25,255,25,255,25,255,25,255,25,6,25};
static const u16 SKY_NIGHT_PAL[256] = {0xCD6A,0xC949,0xC548,0xC128,0xC127,0xB8E6,0xACA4,0xA883,0xA883,0xA883,0xA483,0xA482,0xA462,0xA483,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA462,0xA062,0xA062,0xA062,0xA062,0xA062,0xA062,0xA062,0xA062,0x9C62,0x9C42,0x9C42,0x9C41,0x9C41,0x9C41,0x9841,0x9841,0x9841,0x9841,0x9841,0x9841,0x9821,0x9821,0x9421,0x9421,0x9421,0x9421,0x9421,0x9420,0x9420,0x9420,0x9020,0x9420,0x9020,0x9020,0x9000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000,0x8000};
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
    glColorTableEXT(0, 0, 256, 0, 0, SKY_DAY_PAL);       /* v40: el cielo turquesa original (a Emi le gusta asi) */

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
    if (ps < -ANG(5)) {                                               /* mirando arriba: el cono del cenit */
        const v16 yz = (v16)((DOME_YZ * 4096) / DOME_SC);
        glBegin(GL_TRIANGLES);
        for (k = 0; k < DOME_SEGS; k++) {
            int a0 = k * 32768 / DOME_SEGS, a1 = (k + 1) * 32768 / DOME_SEGS;
            int u0 = (k < 6) ? k * 512 / 6 : 512 - (k - 6) * 512 / 6;
            int u1 = (k < 6) ? (k + 1) * 512 / 6 : 512 - (k + 1 - 6) * 512 / 6;
            glTexCoord2t16(inttot16(u0), 0);               glVertex3v16((v16)(sinLerp(a0) * 5), yt, (v16)(-cosLerp(a0) * 5));
            glTexCoord2t16(inttot16(u1), 0);               glVertex3v16((v16)(sinLerp(a1) * 5), yt, (v16)(-cosLerp(a1) * 5));
            glTexCoord2t16(inttot16((u0 + u1) / 2), 0);    glVertex3v16(0, yz, 0);
        }
        glEnd();
    }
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
    glPolyFmt(POLY_ALPHA(31) | POLY_CULL_NONE | POLY_ID(PID_NONE));     /* v82: el mismo ID que el suelo: el horizonte sin contorno */
    drawDomeLayer(skyTex[1], I2F(DOME_SC), yaw, pitch, ps, 31, 31, 31);
    if (skyT > 0) {
        int al = (skyT >= 32) ? 31 : skyT;
        glPolyFmt(POLY_ALPHA(al) | POLY_CULL_NONE | POLY_ID(al == 31 ? PID_NONE : 5));   /* v82: opaco (de dia): sin contorno en el horizonte */
        drawDomeLayer(skyTex[0], floattof32(15.8), yaw, pitch, ps, 31, skyTintG, skyTintB);
    }
    glBindTexture(0, 0);                                     /* lo demas va sin textura */
    glPolyFmt(POLY_OPACO);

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
static void drawRemotePlayers(void);

/* ------------------------------------------------------------------ */
/* Presupuesto de poligonos (v37)                                      */
/* ------------------------------------------------------------------ */
/* La DS dibuja como mucho 2048 poligonos y 6144 vertices por cuadro; lo que pase de ahi
 * simplemente no aparece. Con 48 slimes en el rancho eso se puede pasar, asi que antes de
 * dibujar slimes y objetos se mira cuanto gasto ya el resto (el contador de la propia DS)
 * y se reparte lo que queda: los mas cercanos con todo el detalle, los lejanos mas simples. */
#define POLY_LIMIT   2040
#define VERT_LIMIT   5900                   /* margen: al recortar en el borde de la pantalla salen vertices extra */
#define VIEW_P       120                    /* aspiradora y mira (se dibujan despues). v78: con culling la DS guarda ~110 de 185 */
#define VIEW_V       768

#ifndef GPU_COUNT_STUB
/* Poligonos y vertices que ya tiene la DS en este cuadro (registro RAM_COUNT, 0x4000604) */
static void gpuCount(int *p, int *v)
{
    u32 c;
    while (GFX_STATUS & BIT(27)) ;              /* que termine de procesar lo ya enviado */
    c = *(vu32 *)0x04000604;
    *p = c & 0xFFF;
    *v = (c >> 16) & 0x1FFF;
}
#endif

/* Costo de un slime segun su detalle (poligonos y vertices; medido, ver pruebas) */
static const unsigned char bodyP[3] = { 32, 21, 14 }, bodyV[3] = { 92, 58, 40 };   /* v61: completo +5 cuadros de la cara. v80: la tapa de abajo no cuenta (de arriba la descarta el culling) */
static const unsigned char accP[NUM_TYPES] = { 0, 5, 8, 12, 6, 19, 0, 0 },
                           accV[NUM_TYPES] = { 0, 15, 24, 36, 18, 72, 0, 0 };   /* v77: el Agua ya no lleva gota */
static void slimeCost(int type, int lod, int *p, int *v)
{
    int ta = partA(type), tb = partB(type);
    *p = bodyP[lod];  *v = bodyV[lod];
    if (lod == LOD_TINY) return;
    if (IS_AMAL(type)) { *p += AMAL_ACC_P;  *v += AMAL_ACC_P * 4;  return; }   /* v57 */
    *p += accP[ta];  *v += accV[ta];
    if (tb != ta) { *p += accP[tb];  *v += accV[tb]; }
    if (hasPart(type, T_HADA)) { *p += 8;  *v += 24; }      /* alas */
}
/* Costo de un objeto: su forma, mas la sombra si va completo */
static const unsigned char foodP[NUM_FOODS] = { 10, 10, GALLINA_POLYS, 10, 10, 10, 10, 5, GALLO_POLYS },
                           foodV[NUM_FOODS] = { 40, 40, GALLINA_VERTS, 40, 40, 40, 40, 20, GALLO_VERTS };
static void itemCost(int kind, int lod, int *p, int *v)
{
    if (IS_PLORT(kind)) { *p = 8;  *v = 24; }
    else if (IS_RES(kind)) { *p = 10;  *v = 40; }         /* v56: el coral y la pieza son 2 cajas */
    else if (IS_WATER(kind)) { *p = 8;  *v = 24; }
    else { *p = foodP[kind - ITEM_FOOD0];  *v = foodV[kind - ITEM_FOOD0]; }
    if (lod == LOD_FULL) { *p += 1;  *v += 4; }
}

static unsigned char slimeLod[MAX_SLIMES], itemLod[MAX_ITEMS];
static int planDrop = 0;                    /* cuantos se quedaron sin dibujar en el ultimo cuadro (pruebas) */

static void planDetail(int vac)
{
    static short ent[MAX_SLIMES + MAX_ITEMS];   /* >= 0 slime, < 0 objeto (~indice) */
    static int dist[MAX_SLIMES + MAX_ITEMS];
    static unsigned char want[MAX_SLIMES + MAX_ITEMS];
    int n = 0, i, j, usedP, usedV, bp, bv, p, v, p2, v2;

    for (i = 0; i < MAX_SLIMES; i++) slimeLod[i] = LOD_SKIP;
    for (i = 0; i < MAX_ITEMS; i++)  itemLod[i]  = LOD_SKIP;
    planDrop = 0;

    /* lo que se ve: con su distancia (en cuartos de metro, al cuadrado) */
    for (i = 0; i < MAX_SLIMES + MAX_ITEMS; i++) {
        f32 x, z;
        int dx, dz, w;
        if (i < MAX_SLIMES) {
            const Slime *s = &slimes[i];
            if (!s->active || i == heldLargo || culled(s->x, s->z, 2)) continue;
            x = s->x;  z = s->z;
            fogFor(x, z);
            w = (fogK > 4) ? LOD_LOW : LOD_FULL;           /* ya en la niebla: menos detalle (como antes) */
        } else {
            const Item *it = &items[i - MAX_SLIMES];
            if (!it->active || culled(it->x, it->z, 1)) continue;
            x = it->x;  z = it->z;
            w = LOD_FULL;
        }
        dx = (x - gpx) >> 10;  dz = (z - gpz) >> 10;
        /* de cerca a lejos (insercion: son pocos) */
        for (j = n; j > 0 && dist[j - 1] > dx * dx + dz * dz; j--) {
            ent[j] = ent[j - 1];  dist[j] = dist[j - 1];  want[j] = want[j - 1];
        }
        ent[j] = (short)(i < MAX_SLIMES ? i : ~(i - MAX_SLIMES));
        dist[j] = dx * dx + dz * dz;
        want[j] = (unsigned char)w;
        n++;
    }
    gpuCount(&usedP, &usedV);
    if (n == 0) {                                          /* v53: sin slimes ni objetos: la maquina cercana completa si cabe */
        int k2, bp0 = POLY_LIMIT - usedP - (vac >= 0 ? VIEW_P : 0) - SUCK_N, bv0 = VERT_LIMIT - usedV - (vac >= 0 ? VIEW_V : 0) - SUCK_N * 4;
        bp0 -= machNearPods();  bv0 -= machNearPods() * 4;
        for (k2 = 0; k2 < machN; k2++) {                   /* v79: todas las cercanas completas, mientras quepan */
            int ep = machUpP(machList[k2]);
            if (ep > bp0 || ep * 4 > bv0) break;
            bp0 -= ep;  bv0 -= ep * 4;  machState[machList[k2]] = 2;
        }
        return;
    }
    bp = POLY_LIMIT - usedP - (vac >= 0 ? VIEW_P : 0) - (vac > 0 && heldLargo < 0 ? SUCK_N : 0);       /* v52: + el aire al aspirar */
    bv = VERT_LIMIT - usedV - (vac >= 0 ? VIEW_V : 0) - (vac > 0 && heldLargo < 0 ? SUCK_N * 4 : 0);
    if (vac >= 0 && heldLargo >= 0 && slimes[heldLargo].active) {     /* el largo de la boquilla */
        slimeCost(slimes[heldLargo].type, LOD_FULL, &p, &v);
        bp -= p;  bv -= v;
    }
    if (machN > 0) {                                       /* v79: las boquillas cercanas, al menos simples */
        bp -= machNearPods();  bv -= machNearPods() * 4;
    }
    bp -= fxN * 2;  bv -= fxN * 8;                         /* v82: las chispitas (se dibujan despues) */

    /* 1) todos los que quepan, al minimo (de cerca a lejos) */
    for (i = 0; i < n; i++) {
        int e = ent[i];
        if (e >= 0) slimeCost(slimes[e].type, LOD_TINY, &p, &v);
        else        itemCost(items[~e].kind, LOD_LOW, &p, &v);
        if (p > bp || v > bv) { planDrop = n - i; n = i; break; }
        bp -= p;  bv -= v;
        if (e >= 0) slimeLod[e] = LOD_TINY; else itemLod[~e] = LOD_LOW;
    }
    /* v53: si sobra, la maquina cercana con el modelo de Emi (antes que mejorar slimes) */
    if (machN > 0 && machFirstNear) {                      /* v53: la mas cercana (a menos de MACH_FIRST) con el modelo de Emi antes que mejorar slimes */
        int ep = machUpP(machList[0]);
        if (ep <= bp && ep * 4 <= bv) { bp -= ep;  bv -= ep * 4;  machState[machList[0]] = 2; }
    }
    /* 2) con lo que sobra, se mejoran los cercanos */
    for (i = 0; i < n; i++) {
        int e = ent[i], l;
        if (e >= 0) {
            slimeCost(slimes[e].type, LOD_TINY, &p, &v);
            for (l = want[i]; l < LOD_TINY; l++) {
                slimeCost(slimes[e].type, l, &p2, &v2);
                if (p2 - p <= bp && v2 - v <= bv) { bp -= p2 - p;  bv -= v2 - v;  slimeLod[e] = (unsigned char)l;  break; }
            }
        } else {
            itemCost(items[~e].kind, LOD_LOW, &p, &v);
            itemCost(items[~e].kind, LOD_FULL, &p2, &v2);
            if (p2 - p <= bp && v2 - v <= bv) { bp -= p2 - p;  bv -= v2 - v;  itemLod[~e] = LOD_FULL; }
        }
    }
    /* 3) v79: con lo que sobre, las demas boquillas cercanas con el modelo de Emi (de la mas cercana a la mas lejana) */
    for (i = 1; i < machN; i++) {
        int ep = machUpP(machList[i]);
        if (machState[machList[i]] == 2) continue;
        if (ep > bp || ep * 4 > bv) break;
        bp -= ep;  bv -= ep * 4;  machState[machList[i]] = 2;
    }
}

/* v57: adentro de la cueva (y que tan oscuro: va bajando la luz del tunel a la sala) */
static void caveUpdate(f32 px, f32 pz)
{
    int k = 0;
    caveIn = caveAt(px, pz) != 0;
    if (caveIn) k = clampi((I2F(CAVE_FACE_Z) - pz) * 32 / I2F(9), 0, 32);
    caveDark = k;
    lightK = dayLightK;  skyR = daySkyR;  skyG = daySkyG;  skyB = daySkyB;
    if (k > 0) {
        if (lightK > CAVE_LIGHT) lightK += ((CAVE_LIGHT - lightK) * k) >> 5;
        skyR += ((1 - skyR) * k) >> 5;  skyG += ((2 - skyG) * k) >> 5;  skyB += ((5 - skyB) * k) >> 5;
    }
    glClearColor(skyR, skyG, skyB, 31);
}

/* Un cuadro plano del techo, de (x0, z0) a (x1, z1) unidades (lados de 16 o menos) */
static void caveCeilQuad(int x0, int z0, int x1, int z1, f32 y)
{
    f32 cx = I2F(x0 + x1) / 2, cz = I2F(z0 + z1) / 2;
    v16 hx = (v16)((x1 - x0) * 2048), hz = (v16)((z1 - z0) * 2048);
    t16 tu = inttot16((x1 - x0) * 16), tv = inttot16((z1 - z0) * 16);
    if (culled(cx, cz, 8)) return;
    fogFor(cx, cz);
    if (fogK >= 30) return;                               /* en la niebla del todo: no se ve */
    glPushMatrix();
    glTranslatef32(cx, y, cz);
    glBegin(GL_QUADS);
    setColor(9, 9, 13);
    glTexCoord2t16(0, 0);    glVertex3v16(-hx, 0, -hz);
    setColor(7, 7, 11);
    glTexCoord2t16(tu, 0);   glVertex3v16(hx, 0, -hz);
    setColor(9, 9, 13);
    glTexCoord2t16(tu, tv);  glVertex3v16(hx, 0, hz);
    setColor(7, 8, 12);
    glTexCoord2t16(0, tv);   glVertex3v16(-hx, 0, hz);
    glEnd();
    glPopMatrix(1);
}

/* racimo de cristales que brillan (no se aspiran: solo alumbran la cueva) */
static const short caveGlow[6][3] = { { 21, -137, 0 }, { 47, -139, 1 }, { 25, -148, 2 }, { 42, -132, 0 }, { 39, -149, 1 }, { 29, -131, 2 } };
static const short caveDrip[7][2] = { { 27, -140 }, { 33, -145 }, { 39, -139 }, { 31, -135 }, { 44, -141 }, { 36, -133 }, { 23, -143 } };
static void drawCrystalCluster(int seed, int big)
{
    static const unsigned char cc[3][3] = { { 12, 29, 31 }, { 22, 14, 31 }, { 14, 31, 25 } };   /* celeste, morado, verde agua */
    int k, savedLight = lightK;
    lightK = 32;
    for (k = 0; k < 3; k++) {
        const unsigned char *c = cc[(seed + k) % 3];
        glPushMatrix();
        glTranslatef32((k - 1) * floattof32(0.22), 0, (k == 1) ? -floattof32(0.12) : floattof32(0.08));
        glRotateZi(((k - 1) * 2600) & 0x7FFF);
        glRotateXi(((k & 1) ? 1200 : -900) & 0x7FFF);
        drawBlob(floattov16(0.11 + 0.04 * big), 0, floattov16(0.12), (v16)(floattov16(0.55 + 0.25 * big) - k * 500), c[0], c[1], c[2]);
        glPopMatrix(1);
    }
    lightK = savedLight;
}

static void drawCave(void)
{
    f32 dx = I2F(CAVE_CX) - gpx, dz = I2F(CAVE_CZ) - gpz, ceil = caveFloor + CAVE_CEIL_H;
    int near_ = abs(dx) < I2F(24) && abs(dz) < I2F(22), tex, i;
    if (abs(dx) > I2F(50) || abs(dz) > I2F(56)) return;
    tex = abs(I2F(30) - gpx) < I2F(GT_OBJ_NEAR) && abs(I2F(-124) - gpz) < I2F(GT_OBJ_NEAR + 6);
    if (tex) glBindTexture(0, groundTex[GT_STONE]);
    caveCeilQuad(24, -128, 36, CAVE_FACE_Z, ceil);                /* techo del tunel (se ve desde afuera) */
    if (caveIn || near_) {                                             /* techo de la sala: 4 x 3 cuadros */
        int a, b;
        for (b = 0; b < 3; b++)
            for (a = 0; a < 4; a++) caveCeilQuad(16 + a * 9, -152 + b * 8, 25 + a * 9, -144 + b * 8, ceil);
    }
    if (tex) glBindTexture(0, 0);
    {                                                                  /* la cara de roca encima de la boca */
        f32 hl = latH[10 * GRID_N + 46], hr = latH[10 * GRID_N + 49];
        if (!culled(I2F(30), I2F(CAVE_FACE_Z), 6)) {
        fogFor(I2F(30), I2F(CAVE_FACE_Z));
        glPushMatrix();
        glTranslatef32(I2F(30), ceil, I2F(CAVE_FACE_Z));
        glBegin(GL_QUADS);
        setColor(10, 11, 16);
        glVertex3v16(-floattov16(6.0), 0, 0);  glVertex3v16(floattov16(6.0), 0, 0);
        setColor(13, 14, 19);
        glVertex3v16(floattov16(6.0), (v16)(hr - ceil + floattof32(0.2)), 0);  glVertex3v16(-floattov16(6.0), (v16)(hl - ceil + floattof32(0.2)), 0);
        glEnd();
        glPopMatrix(1);
        }
    }
    for (i = 0; i < 2; i++) {                                          /* los lados de roca de la boca (como un arco) */
        f32 x = I2F(i ? 34 : 26) + (i ? floattof32(0.3) : -floattof32(0.3)), z = I2F(CAVE_FACE_Z) - floattof32(0.2);
        if (culled(x, z, 3)) continue;
        fogFor(x, z);
        glPushMatrix();
        glTranslatef32(x, caveFloor - floattof32(0.3), z);
        glRotateYi(i ? -1400 : 1400);
        glRotateZi(i ? 300 : -300);
        texBegin(GT_STONE, x, z);
        drawBox(floattov16(1.1), (v16)(CAVE_CEIL_H + floattof32(0.6)), floattov16(1.0), 12, 13, 18);
        glTranslatef32(i ? floattof32(0.5) : -floattof32(0.5), 0, floattof32(0.5));
        drawBox(floattov16(1.0), floattov16(1.7), floattov16(0.9), 11, 12, 16);
        texEnd();
        glPopMatrix(1);
    }
    if (!caveIn && !near_) return;
    for (i = 0; i < 7; i++) {                                          /* estalactitas */
        f32 x = I2F(caveDrip[i][0]), z = I2F(caveDrip[i][1]);
        if (culled(x, z, 1)) continue;
        fogFor(x, z);
        glPushMatrix();
        glTranslatef32(x, ceil + floattof32(0.05), z);
        glRotateYi(i * 3000);
        drawPyramid(floattov16(0.28 + 0.03 * (i % 3)), 0, -(v16)floattov16(0.8 + 0.25 * (i % 3)), 11, 11, 16);
        glPopMatrix(1);
    }
    for (i = 0; i < 6; i++) {                                          /* cristales en las paredes */
        f32 x = I2F(caveGlow[i][0]), z = I2F(caveGlow[i][1]);
        if (culled(x, z, 1)) continue;
        fogFor(x, z);
        glPushMatrix();
        glTranslatef32(x, terrainY(x, z) - floattof32(0.1), z);
        glRotateYi(i * 5100);
        drawCrystalCluster(caveGlow[i][2], i & 1);
        glPopMatrix(1);
    }
}

static void renderScene(f32 px, f32 py, f32 pz, int yaw, int pitch, int vac)
{
    int i;

    caveUpdate(px, pz);                                    /* v57: adentro de la cueva: oscuro */
    glPolyFmt(POLY_OPACO);
    glLoadIdentity();
    drawSky(yaw & 0x7FFF, pitch & 0x7FFF);
    glLoadIdentity();
    glRotateXi(pitch & 0x7FFF);
    glRotateYi((-yaw) & 0x7FFF);
    glTranslatef32(-px, -(EYE_H + py), -pz);

    drawTerrain();
    TWO_SIDED(drawWater());                                           /* v54: lago, rio y mar */
    TWO_SIDED(drawGrass());
    TWO_SIDED(drawCave());                                            /* v57: techo, boca y cristales */

    edgeFogColor();
    setPid(PID_OBJ);                                      /* v82: contornos */
    for (i = 0; i < numObjs; i++) {
        if (culled(objs[i].x, objs[i].z, 2)) continue;
        { int id = pidNear(objs[i].x, objs[i].z, PID_OBJ);  if (id != curPid) setPid(id); }
        fogFor(objs[i].x, objs[i].z);
        if (objs[i].kind == OBJ_TREE)        drawTree(&objs[i]);
        else if (objs[i].kind == OBJ_PILLAR) drawPillar(&objs[i]);
        else if (objs[i].kind == OBJ_VEIN)   drawVein(&objs[i], i);
        else                                 drawRock(&objs[i]);
    }

    machPickFull();                                      /* v53: que maquina va con el modelo completo */
    for (i = 0; i < NUM_PLOTS; i++) { setPid(pidNear(I2F(plotCX[i]), I2F(plotCZ[i]), PID_PLOT));  drawPlotStructure(i); }

    for (i = 0; i < MAX_PLANTS; i++) {
        if (!plants[i].active) continue;
        if (pidNear(plants[i].x, plants[i].z, PID_PLOT) != curPid) setPid(pidNear(plants[i].x, plants[i].z, PID_PLOT));
        if (plants[i].plot >= 0) drawPlot(&plants[i]);
        drawPlant(&plants[i]);
    }

    setPid(pidNear(MKT_X, MKT_Z, PID_BUILD));
    drawMarket();
    setPid(pidNear(HOUSE_X, HOUSE_Z, PID_BUILD));
    drawHouse();
    setPid(pidNear(TALLER_X, TALLER_Z, PID_BUILD));
    TWO_SIDED(drawTaller());                                          /* v56 */
    setPid(PID_NONE);
    if (TERRACE_DECO) { TWO_SIDED(drawWell());  drawTerraceDeco(); }   /* v73/v74 (v83: quitados) */
    drawStairs();                                          /* v83: la escalera de madera */
    TWO_SIDED(drawGate());
    drawCanadaGate();
    TWO_SIDED(drawGordos());                                          /* v63: Gordos y teletransportadores (sin contorno) */
    for (i = 0; i < NUM_CAPS; i++) drawCapsule(i);          /* v64 */
    setPid(PID_NONE);

    drawRemotePlayers();

    drawTongues();                                         /* v70: (antes de repartir lo que sobra para los slimes) */
    planDetail(vac);                                       /* cuanto detalle cabe para slimes y objetos */
    for (i = 0; i < MAX_ITEMS; i++)  if (items[i].active) {
        int k = items[i].kind;                             /* v82: plorts con el contorno de su slime */
        setPid(pidNear(items[i].x, items[i].z, IS_PLORT(k) ? slimeEdgeG[k - ITEM_PLORT0] * 8 + (i & 7) : PID_FOOD + (i & 1)));
        drawItem(&items[i], itemLod[i]);
    }
    for (i = 0; i < MAX_SLIMES; i++) if (slimes[i].active && i != heldLargo) {
        setPid(pidNear(slimes[i].x, slimes[i].z, slimePid(slimes[i].type, i)));              /* v82: el contorno del color del slime */
        drawSlime(&slimes[i], slimeLod[i]);                /* el pegado va en la boquilla */
    }
    setPid(PID_NONE);
    drawMachineFull();                                     /* v53: la maquina cercana (planDetail ya decidio cuanto detalle) */
    setPid(PID_NONE);
    fxDraw();                                              /* v82: chispitas */

    /* aspiradora y mira: se dibujan pegadas a la camara, sin niebla (vac = -1: sin ellas, en el menu de inicio) */
    fogK = 0;
    glLoadIdentity();
    if (vac >= 0) {
        setPid(PID_BUILD);                 /* v84: la aspiradora con contorno oscuro (pedido de Emi) */
        drawViewmodel(vac);                /* v78: con culling (21 caras de adentro volteadas) */
        setPid(PID_NONE);
        drawCrosshair();
        if (hurtFlash > 0) {                              /* v57: te mordieron: la vista se pone roja un momento */
            const v16 W = floattov16(1.5), Z = floattov16(-0.45);
            glPolyFmt(POLY_ALPHA(hurtFlash) | POLY_CULL_NONE | POLY_ID(6));
            glColor(RGB15(31, 2, 2));
            glBegin(GL_QUADS);
            glVertex3v16(-W, -W, Z);  glVertex3v16(W, -W, Z);  glVertex3v16(W, W, Z);  glVertex3v16(-W, W, Z);
            glEnd();
            glPolyFmt(POLY_OPACO);
        }
    }
}

/* ------------------------------------------------------------------ */
/* Inicio                                                              */
/* ------------------------------------------------------------------ */

/* Dos slimes y algo de semillas en el rancho para empezar */
#define START_CORRAL  4                     /* v82 */
#define START_X       I2F(-8)                /* v82: apareces en el patio, al pie de la escalera, viendo hacia el corral */
#define START_Z       I2F(76)
static void placeStarter(void)
{
    int i;
    /* v82: como el original: empiezas con un corral ya hecho (parcela 4, la de enfrente de la escalera)
     * y 2 slimes y comida en el patio, entre donde apareces y el corral */
    plotType[START_CORRAL] = PLOT_CORRAL;  plotUp[START_CORRAL] = 0;
    initSlime(&slimes[0], 0, I2F(-6), I2F(66));
    initSlime(&slimes[1], 2, I2F(4), I2F(62));
    for (i = 0; i < 3; i++) {
        spawnItem(ITEM_FOOD0,     I2F(-8 + i * 2), 0, I2F(72), 0, 0, 0);
        spawnItem(ITEM_FOOD0 + 1, I2F(-7 + i * 2), 0, I2F(74), 0, 0, 0);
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

/* ------------------------------------------------------------------ */
/* Jugadores y red (preparado para multijugador local por wifi)        */
/* ------------------------------------------------------------------ */
/*
 * Diseno pensado para 2 jugadores: uno es el ANFITRION y manda; el otro es CLIENTE.
 *  - El anfitrion simula todo (slimes, comida, plorts, parcelas, silos, dinero y reloj).
 *  - El cliente manda su posicion/acciones y recibe el estado del mundo.
 *  - Para unirse, el anfitrion le envia un SaveBlob completo (el mismo que se guarda en la SD).
 *  - El terreno sale de reglas fijas (semilla), asi que no hace falta mandarlo.
 * De momento solo existe el jugador local; el modo de red esta apagado.
 */
#define MAX_PLAYERS   2
#define NET_OFF       0
#define NET_HOST      1
#define NET_CLIENT    2
typedef struct {
    int active;
    f32 x, y, z;          /* y = altura absoluta de los pies */
    int yaw, pitch;
} Player;
static Player players[MAX_PLAYERS];
static int localPlayer = 0;
static int netMode = NET_OFF;

/* Avatar de otro jugador: cuerpo, cabeza y la aspiradora a la espalda */
static void drawAvatar(const Player *p, int id)
{
    static const int col[MAX_PLAYERS][3] = { { 8, 16, 30 }, { 30, 14, 6 } };
    if (culled(p->x, p->z, 2)) return;
    fogFor(p->x, p->z);
    drawShadow(p->x, p->z, floattov16(0.5));
    glPushMatrix();
    glTranslatef32(p->x, p->y + SHADOW_LIFT, p->z);
    glRotateYi(p->yaw & 0x7FFF);
    drawBox(floattov16(0.30), floattov16(0.70), floattov16(0.18), col[id][0], col[id][1], col[id][2]);   /* cuerpo */
    glPushMatrix();
    glTranslatef32(0, floattof32(0.70), 0);
    drawBox(floattov16(0.20), floattov16(0.34), floattov16(0.20), 29, 23, 18);                          /* cabeza */
    glPopMatrix(1);
    glPushMatrix();
    glTranslatef32(0, floattof32(0.2), floattof32(0.28));
    drawBox(floattov16(0.2), floattov16(0.5), floattov16(0.12), 14, 24, 26);                             /* tanque */
    glPopMatrix(1);
    glPopMatrix(1);
}

static void drawRemotePlayers(void)
{
    int i;
    for (i = 0; i < MAX_PLAYERS; i++)
        if (i != localPlayer && players[i].active) drawAvatar(&players[i], i);
}

/* ------------------------------------------------------------------ */
/* Guardado en la tarjeta SD                                           */
/* ------------------------------------------------------------------ */

#define SAVE_MAGIC    0x53524453u           /* 'SRDS' */
#define SAVE_VERSION  6                     /* v76: 8 tipos de slime (con el de Agua). 5 = v49-v75; v49: 11 parcelas + ampliaciones compradas (4 = con mapa, 3 = sin mapa, 2 = 24 slimes) */
#define SAVE_PATH     "slimeranch.sav"
#define SAVE_TMP      "slimeranch.tmp"

/* ---- v51: MODO TESTER (para probar mejoras sin juntar dinero) ----
 * En el menu de inicio: manten L + R y aprieta SELECT. Dinero infinito y su propia partida
 * (slimeranch_tester.sav), asi la partida de verdad no se toca.
 * PARA QUITARLO DEL JUEGO: cambia el 1 por 0 en la linea de abajo y ya. */
#define MODO_TESTER   1
#define TESTER_PATH   "slimeranch_tester.sav"
#define TESTER_TMP    "slimeranch_tester.tmp"
#define TESTER_MONEY  999999
static int tester = 0;
#define SAVE_FILE()   (tester ? TESTER_PATH : SAVE_PATH)
#define SAVE_TMPF()   (tester ? TESTER_TMP : SAVE_TMP)

/* Todo lo que cambia en una partida. Tambien sirve como "foto" del mundo para el multijugador.
 * NP = cuantas parcelas (8 hasta v48, 11 desde v49). NT = tipos de slime (7 hasta v75, 8 desde v76 con el de Agua). */
#define OLD_TYPES     7                     /* v76: tipos de slime que habia antes del Slime de Agua */
#define SAVE_COMMON_NT(NP, NT)              \
    int money, dayClock, energy;            \
    int price[NT];                          \
    int plotType[NP];                       \
    int plotUp[NP];                         \
    int siloAmt[NP][NUM_FOODS + (NT)];      \
    Plant gardens[(NP) * SPOTS_PER];        \
    Slot slots[NUM_SLOTS];
#define SAVE_COMMON_N(NP)  SAVE_COMMON_NT(NP, OLD_TYPES)   /* los guardados de antes */
#define SAVE_PLOTS1  11                     /* v72: las parcelas de antes van donde siempre; las de El Mirador, al final (mir) */
#define MIR_PLOTS    (NUM_PLOTS - SAVE_PLOTS1)
#define SAVEBLOB_BODY(NT, NS)                                                                   \
    SAVE_COMMON_NT(SAVE_PLOTS1, NT)                                                         \
    Slime slimes[SAVE_SLIMES1];             /* v60: los primeros 60 (lo demas va en slimes2) */ \
    Item items[MAX_ITEMS];                                                                  \
    u8 mapSeen[OMAP_BYTES];                 /* v45: mapa viejo (desde v58 va en mapSeen2) */ \
    int expOpen;                            /* v49: ampliaciones compradas */               \
    int soldToday[NT];                      /* v50: lo vendido hoy */                       \
    int feedKind[SAVE_PLOTS1], feedAmt[SAVE_PLOTS1];      /* v53: alimentadores */         \
    int colKind[SAVE_PLOTS1][2], colAmt[SAVE_PLOTS1][2];  /* v53: recolectores */          \
    int resStore[NUM_RES];                                /* v56: deposito del taller */   \
    int upLevel[4];                                       /* v56: mejoras del jugador */   \
    int veinKey[VEIN_KEYS], veinTaken[VEIN_KEYS], veinKeys;   /* v56: vetas */             \
    int upLevel2[2];                                      /* v57: vida y tanque de agua */ \
    int hp;                                               /* v57 */                        \
    u8 mapSeen2[MAP_BYTES];                               /* v58: el mapa mas grande */    \
    int coopStock[SAVE_PLOTS1];                           /* v60: nidos de los gallineros */ \
    Slime slimes2[(NS) - SAVE_SLIMES1];                   /* v60: los slimes que no cabian antes */ \
    int gordoFed[NUM_GORDOS], gordoDone;                  /* v63: Gordos */                \
    int capsOpen;                                         /* v64: capsulas abiertas */     \
    u32 pediaSeen[2], pediaRead[2];                       /* v65: Slimepedia */            \
    struct {                                              /* v72: las 4 parcelas de El Mirador */ \
        int plotType[MIR_PLOTS], plotUp[MIR_PLOTS], siloAmt[MIR_PLOTS][NUM_FOODS + (NT)]; \
        Plant gardens[MIR_PLOTS * SPOTS_PER];                                               \
        int feedKind[MIR_PLOTS], feedAmt[MIR_PLOTS], colKind[MIR_PLOTS][2], colAmt[MIR_PLOTS][2], coopStock[MIR_PLOTS]; \
    } mir;                                                                                  \
    int pediaVer;                           /* v72: 1 = ya trae El Mirador; v76: 2 = ya trae el Slime de Agua */
typedef struct { SAVEBLOB_BODY(NUM_TYPES, MAX_SLIMES) } SaveBlob;     /* version 6 (v76) */
typedef struct { SAVEBLOB_BODY(OLD_TYPES, OLD_MAX_SLIMES) } SaveBlobV5;   /* version 5 (v49-v75): 7 tipos de slime */
/* una parcela del guardado: las primeras 11 en su lugar de siempre, las demas en mir */
#define SB_PLOT(b, fld, i)  (*((i) < SAVE_PLOTS1 ? &(b)->fld[i] : &(b)->mir.fld[(i) - SAVE_PLOTS1]))
#define V5K_SIZE  sizeof(SaveBlobV5)                /* version 5 de v72-v75 */
#define V5J_SIZE  offsetof(SaveBlobV5, mir)         /* version 5 de v65-v71 (11 parcelas) */
#define V5I_SIZE  offsetof(SaveBlobV5, pediaSeen)   /* version 5 de v64 (sin Slimepedia) */
#define V5H_SIZE  offsetof(SaveBlobV5, capsOpen)    /* version 5 de v63 (sin capsulas) */
#define V5G_SIZE  offsetof(SaveBlobV5, gordoFed)    /* version 5 de v60-v62 (sin Gordos) */
#define V5F_SIZE  offsetof(SaveBlobV5, coopStock)   /* version 5 de v58-v59 (dia de 10 min) */
#define V5A_SIZE  offsetof(SaveBlobV5, soldToday)   /* version 5 de v49 */
#define V5B_SIZE  offsetof(SaveBlobV5, feedKind)    /* version 5 de v50-v52 (sin maquinas) */
#define V5C_SIZE  offsetof(SaveBlobV5, resStore)    /* version 5 de v53-v55 (sin taller) */
#define V5D_SIZE  offsetof(SaveBlobV5, upLevel2)    /* version 5 de v56 (sin vida ni tanque) */
#define V5E_SIZE  offsetof(SaveBlobV5, mapSeen2)    /* version 5 de v57 (mapa chico) */

/* Guardados viejos (8 parcelas). Se siguen pudiendo cargar. */
typedef struct { SAVE_COMMON_N(BASE_PLOTS) } SaveCommon8;
typedef struct {                            /* version 4 (v45-v48) */
    SAVE_COMMON_N(BASE_PLOTS)
    Slime slimes[SAVE_SLIMES1];
    Item items[MAX_ITEMS];
    u8 mapSeen[OMAP_BYTES];
} SaveBlobV4;
#define V3_SIZE  offsetof(SaveBlobV4, mapSeen)   /* version 3 (v37-v44): lo mismo sin el mapa */
#define V2_SLIMES 24                        /* version 2 (antes de v37): 24 slimes y 40 objetos */
#define V2_ITEMS  40
typedef struct {
    SAVE_COMMON_N(BASE_PLOTS)
    Slime slimes[V2_SLIMES];
    Item items[V2_ITEMS];
} SaveBlobV2;

typedef struct { u32 magic, version, size, sum; } SaveHeader;

static SaveBlob saveBlob;                   /* copia leida del disco (para "Continuar") */
static int hasSave = 0;
static int fsReady = 0;
static int fsErr = 0;                       /* 1 = falta libfat, 2 = la SD no responde */

/* libfat es obligatoria (-lfat en el Makefile, antes de -lnds9).
 * Antes se declaraba fatInitDefault como simbolo "debil": el enlazador no
 * lo sacaba de libfat y el juego siempre decia "Falta -lfat". Ahora se llama
 * normal; si faltara -lfat, la compilacion falla con un error claro. */
/* v68: a veces la SD tarda en despertar: se intenta hasta 5 veces (1/3 s entre una y otra).
 * Y si en la carpeta de trabajo no esta lo del juego (algunos menus no le dicen al juego de
 * que carpeta lo abrieron y entonces busca en la raiz), se busca la carpeta del .nds. */
static int homeHas(void)
{
    struct stat st;
    return stat("slimeranch_audio", &st) == 0 || stat("slimeranch.sav", &st) == 0 ||
           stat("slimeranch.cfg", &st) == 0 || stat("slimeranch_tester.sav", &st) == 0;
}
#ifdef ARGV_MAGIC
static int homeTry(const char *dir) { return chdir(dir) == 0 && homeHas(); }
static void findHome(void)
{
    static char orig[256], argDir[256], path[300];
    DIR *d;
    struct dirent *e;
    int n = 0;
    if (homeHas()) return;
    if (!getcwd(orig, sizeof orig)) strcpy(orig, "/");
    argDir[0] = 0;
    if (__system_argv && __system_argv->argvMagic == ARGV_MAGIC && __system_argv->argc >= 1 && __system_argv->argv[0]) {
        char *sl;
        strncpy(argDir, __system_argv->argv[0], sizeof argDir - 1);  argDir[sizeof argDir - 1] = 0;
        sl = strrchr(argDir, '/');
        if (sl) { sl[1] = 0;  if (homeTry(argDir)) return; } else argDir[0] = 0;
    }
    if (homeTry("/")) return;
    d = opendir("/");                                        /* las carpetas de la raiz y las de adentro (2 niveles) */
    while (d && (e = readdir(d)) != NULL && n < 160) {
        DIR *d2;
        struct dirent *e2;
        char top[300];
        if (e->d_name[0] == '.') continue;
        snprintf(top, sizeof top, "/%s", e->d_name);
        n++;
        if (homeTry(top)) { closedir(d);  return; }
        d2 = opendir(top);
        while (d2 && (e2 = readdir(d2)) != NULL && n < 160) {
            if (e2->d_name[0] == '.') continue;
            snprintf(path, sizeof path, "%s/%s", top, e2->d_name);
            n++;
            if (homeTry(path)) { closedir(d2);  closedir(d);  return; }
        }
        if (d2) closedir(d2);
    }
    if (d) closedir(d);
    if (chdir(argDir[0] ? argDir : orig) != 0) { if (chdir(orig) != 0) { } }   /* nada: partida nueva junto al .nds */
}
#else
static void findHome(void) { (void)homeHas; }
#endif
static int fsTries = 0;                     /* (pruebas) cuantas veces se intento */
static void initStorage(void)
{
    int k, w;
    fsErr = 2;
    for (fsTries = 1; fsTries <= 5; fsTries++) {
        if (fatInitDefault()) { fsErr = 0;  break; }
        for (w = 0; w < 20; w++) swiWaitForVBlank();
    }
    (void)k;
    fsReady = (fsErr == 0);
    if (fsReady) findHome();
}

/* ------------------------------------------------------------------ */
/* Carga de los efectos y musica que se lee de la SD poco a poco (v30) */
/* ------------------------------------------------------------------ */
/* La musica no cabe en la memoria (1-2 MB cada cancion), asi que se toca */
/* desde un "anillo" de 1 segundo: el chip lo repite sin parar y nosotros */
/* vamos escribiendo lo que sigue de la cancion detras de lo que ya sono. */
#define MUS_N       16384                   /* muestras en el anillo (1 segundo) */
#define MUS_MARGIN  1024                    /* nunca escribir tan cerca de lo que esta sonando */
#define MUS_STEP    4096                    /* lo maximo que se lee de la SD en un cuadro */
#define MUS_VOL     60                      /* volumen de la musica (0..127) */
#define MUS_HOLD    90                      /* cuadros que hay que estar en otra zona para cambiar de cancion */
enum { MUS_RANCHO, MUS_DIA, MUS_NOCHE, MUS_COUNT };
static const char *const musFile[MUS_COUNT] = { "musica_rancho", "musica_pradera_dia", "musica_pradera_noche" };
static s16  musBuf[MUS_N] __attribute__((aligned(32)));
static FILE *musF = NULL;
static int  musHave[MUS_COUNT];
static int  musCur = -1, musWant = -1, musCh = -1, musVol = 0, musSetVol = -1;
static int  musCand = -1, musCandT = 0;
static volatile u32 musVbl = 0;             /* cuenta los VBlank (60 por segundo), aunque el juego vaya lento */
static u32  musVbl0 = 0;                    /* musVbl cuando empezo a sonar el anillo */
static u32  musWritten = 0;                 /* muestras escritas al anillo desde que empezo */
static char sndDir[40] = "";                /* carpeta donde se encontraron los audios */

static void musVblank(void) { musVbl++; }

static FILE *sndOpen(const char *name)
{
    char path[96];
    snprintf(path, sizeof path, "%s%s.pcm", sndDir, name);
    return fopen(path, "rb");
}

/* Muestras que ya toco el chip. Un VBlank dura exactamente 560190/2048 muestras a 16384 Hz.
 * v80: se cuenta con un reloj de la DS (timers 0 y 1) que corre al mismo paso que el chip de sonido
 * (33513982 / 2048 = 16364.25 por segundo), aunque el juego vaya lento o la SD tape interrupciones.
 * Antes se contaban los VBlank: si se perdia alguno, la musica se iba atrasando hasta fallar. */
#ifndef MUS_CLOCK_STUB
static u32  musClk = 0, musClkVbl = 0;
static u16  musClkLast = 0;
static void musClockInit(void)
{
    TIMER_CR(0) = 0;  TIMER_CR(1) = 0;
    TIMER_DATA(0) = (u16)(65536 - 2048);
    TIMER_DATA(1) = 0;
    TIMER_CR(1) = TIMER_ENABLE | TIMER_CASCADE;
    TIMER_CR(0) = TIMER_ENABLE | TIMER_DIV_1;
    musClkLast = TIMER_DATA(1);  musClkVbl = musVbl;
}
static u32 musClock(void)
{
    u16 c = TIMER_DATA(1);
    u32 dv = musVbl - musClkVbl;
    if (dv > 180) musClk += (u32)((unsigned long long)dv * 560190u / 2048u);   /* trabado mas de 3 s: el reloj dio la vuelta */
    else          musClk += (u16)(c - musClkLast);
    musClkLast = c;  musClkVbl = musVbl;
    return musClk;
}
#else
static void musClockInit(void) {}
static u32 musClock(void) { return (u32)((unsigned long long)musVbl * 560190u / 2048u); }
#endif
static u32  musClk0 = 0;
static u32 musPlayed(void)
{
    return musClock() - musClk0;
}

/* Escribe al anillo las siguientes n muestras de la cancion (al acabar, vuelve al principio) */
static void musFill(u32 n)
{
    while (n > 0) {
        u32 pos = musWritten % MUS_N, k = MUS_N - pos, got;
        if (k > n) k = n;
        got = (u32)fread(&musBuf[pos], 2, k, musF);
        if (got < k) {
            fseek(musF, 0, SEEK_SET);                         /* fin de la cancion: otra vez */
            if (got == 0) {
                got = (u32)fread(&musBuf[pos], 2, k, musF);
                if (got == 0) { memset(&musBuf[pos], 0, k * 2); got = k; }   /* archivo roto: silencio */
            }
        }
        DC_FlushRange(&musBuf[pos], got * 2);                 /* que el procesador de sonido vea lo nuevo */
        musWritten += got;
        n -= got;
    }
}

static void musStop(void)
{
    if (musCh >= 0) { soundKill(musCh); musCh = -1; }
    if (musF) { fclose(musF); musF = NULL; }
}

static void musStart(int t)
{
    musStop();
    musCur = t;
    musVol = 0;  musSetVol = -1;
    if (t < 0 || !sfxOn || !musHave[t]) return;
    musF = sndOpen(musFile[t]);
    if (!musF) { musHave[t] = 0; return; }
    memset(musBuf, 0, sizeof musBuf);
    DC_FlushRange(musBuf, sizeof musBuf);
    musWritten = 0;
    musFill(MUS_N - MUS_MARGIN);
    musCh = soundPlaySample(musBuf, SoundFormat_16Bit, MUS_N * 2, SND_RATE, 0, 64, true, 0);
    musSetVol = 0;
    musVbl0 = musVbl;
    musClk0 = musClock();
    if (musCh < 0) musStop();
}

/* Que cancion toca: en el rancho (o el menu/la casa) la del rancho; fuera, la de dia o la de noche */
static void musicChoose(int t)
{
    if (musWant < 0 || t == musWant) { musWant = t; musCand = -1; musCandT = 0; return; }
    if (t != musCand) { musCand = t; musCandT = 0; }
    if (++musCandT >= MUS_HOLD) { musWant = t; musCand = -1; musCandT = 0; }
}

/* Cada cuadro: sube/baja el volumen al cambiar de cancion y rellena el anillo */
static void musicUpdate(void)
{
    if (musWant != musCur) {                                  /* se apaga la vieja y entra la nueva */
        musVol -= 3;
        if (musVol <= 0 || musCh < 0) musStart(musWant);
    } else if (musVol < MUS_VOL) {
        musVol += 2;
        if (musVol > MUS_VOL) musVol = MUS_VOL;
    }
    if (musCh < 0) return;
    if (musVol != musSetVol) { soundSetVolume(musCh, (u8)(musVol < 0 ? 0 : musVol)); musSetVol = musVol; }
    {
        u32 played = musPlayed();
        int need = (int)(played + MUS_N - MUS_MARGIN - musWritten);
        if (need > MUS_N - MUS_MARGIN) {                      /* el juego se trabo (guardar, dormir...): */
            musWritten = played;                              /* se salta lo que no dio tiempo */
            need = MUS_N - MUS_MARGIN;
        } else if (need > MUS_STEP) need = MUS_STEP;
        if (need >= 2048) musFill((u32)need);
    }
}

/* ---- v78: AMBIENTE de cada zona (olas, pajaros, viento, grillos, gotas) ----
 * Archivos amb_*.pcm de la misma carpeta: 8 bits con signo, mono, 8192 Hz, hechos para repetirse sin corte
 * (herramientas/sonidos_v78.py). Pesan poquito y solo hay UNO en la memoria: al cambiar de zona se apaga
 * despacito, se lee el nuevo de la SD de a poco (4 KB por cuadro, sin trabar el juego) y vuelve a subir. */
#define AMB_RATE    8192
#define AMB_MAX     (64 * 1024)             /* 8 segundos */
#define AMB_STEP    4096                    /* bytes que se leen de la SD en un cuadro */
#define AMB_HOLD    60                      /* cuadros en el mismo lugar antes de cambiar de ambiente */
enum { AMB_PLAYA, AMB_LLANURAS, AMB_BOSQUE, AMB_CANTERA, AMB_RUINAS, AMB_NOCHE, AMB_CUEVA, AMB_COUNT };
static const char *const ambFile[AMB_COUNT] = { "amb_playa", "amb_llanuras", "amb_bosque", "amb_cantera", "amb_ruinas", "amb_noche", "amb_cueva" };
static signed char ambBuf[AMB_MAX] __attribute__((aligned(32)));
static int  ambHave[AMB_COUNT];
static int  ambCur = -1, ambWant = -1, ambCh = -1, ambVol = 0, ambSetVol = -1, ambTarget = 0, ambAsked = 0;
static int  ambCand = -1, ambCandT = 0;
static FILE *ambF = NULL;                   /* abierto mientras se lee */
static u32  ambLen = 0, ambGot = 0;

/* v80: SONIDOS SUELTOS del ambiente (Emi: los grillos y pajaros se repetian mucho).
 * El fondo (amb_*) ya no trae pajaros ni grillos: solo viento, hojas, olas... Encima, el juego toca
 * de vez en cuando un ev_*.pcm al azar de la zona, con tono, volumen y lado distintos cada vez.
 * Pesan poquito (3-15 KB cada uno) y se cargan a la memoria al empezar, como los efectos. */
enum { EV_PAJARO1, EV_PAJARO2, EV_PAJARO3, EV_PALOMA, EV_GRILLO1, EV_GRILLO2, EV_BUHO,
       EV_PIEDRAS, EV_CAMPANA, EV_GOTA, EV_GAVIOTA, EV_OLA, EV_COUNT };
static const char *const evFile[EV_COUNT] = { "ev_pajaro1", "ev_pajaro2", "ev_pajaro3", "ev_paloma", "ev_grillo1", "ev_grillo2",
                                              "ev_buho", "ev_piedras", "ev_campana", "ev_gota", "ev_gaviota", "ev_ola" };
#define EV_MAXBYTES (16 * 1024)
#define EV_GAIN     120                     /* volumen de los sueltos comparado con el fondo (%) */
typedef struct { unsigned char ev[4], n; short minF, maxF; } AmbEv;   /* sueltos de cada ambiente y espera (cuadros) */
static const AmbEv ambEv[AMB_COUNT] = {
    { { EV_GAVIOTA, EV_OLA }, 2, 240, 720 },                              /* playa: 4 a 12 s */
    { { EV_PAJARO1, EV_PAJARO2, EV_PAJARO3 }, 3, 180, 540 },              /* llanuras: 3 a 9 s */
    { { EV_PAJARO1, EV_PAJARO2, EV_PAJARO3, EV_PALOMA }, 4, 120, 360 },   /* bosque: 2 a 6 s */
    { { EV_PIEDRAS }, 1, 300, 960 },                                      /* cantera: 5 a 16 s */
    { { EV_CAMPANA }, 1, 720, 1800 },                                     /* ruinas: 12 a 30 s */
    { { EV_GRILLO1, EV_GRILLO2, EV_BUHO }, 3, 90, 360 },                  /* noche: 1.5 a 6 s (el buho casi nunca) */
    { { EV_GOTA }, 1, 90, 300 },                                          /* cueva: 1.5 a 5 s */
};
static signed char *evData[EV_COUNT];
static u32  evBytes[EV_COUNT];
static int  evT = 120, evLast = -1, evPlays = 0;

/* Cada cuadro (desde ambUpdate): cuenta hacia atras y toca un suelto de la zona */
static void ambEvents(void)
{
    const AmbEv *z;
    int e, rate, vol;
    if (ambCur < 0 || ambCur != ambWant || ambCh < 0 || ambF || ambVol < 4) { if (evT < 60) evT = 60;  return; }
    if (--evT > 0) return;
    z = &ambEv[ambCur];
    e = z->ev[rand() % z->n];
    if (e == evLast && z->n > 1) e = z->ev[rand() % z->n];               /* casi nunca el mismo dos veces */
    if (e == EV_BUHO && rand() % 8) e = (evLast == EV_GRILLO1) ? EV_GRILLO2 : EV_GRILLO1;
    evT = z->minF + rand() % (z->maxF - z->minF + 1);
    if (!evData[e]) return;
    evLast = e;
    rate = AMB_RATE * (88 + rand() % 27) / 100;                          /* tono: 88% a 114% */
    vol = ambVol * (50 + rand() % 51) / 100 * EV_GAIN / 100;
    evT += (int)(evBytes[e] * 60 / (u32)rate);                           /* que no se encimen */
    if (soundPlaySample(evData[e], SoundFormat_8Bit, evBytes[e], (u16)rate, (u8)clampi(vol, 1, 127), (u8)(20 + rand() % 88), false, 0) >= 0)
        evPlays++;
}

static void ambStop(void)
{
    if (ambCh >= 0) { soundKill(ambCh); ambCh = -1; }
    if (ambF) { fclose(ambF); ambF = NULL; }
    ambCur = -1;  ambVol = 0;  ambSetVol = -1;
}

/* El juego dice cada cuadro que ambiente quiere y a que volumen (0..127); -1 = ninguno */
static void ambChoose(int a, int vol)
{
    ambAsked = 1;
    ambTarget = vol;
    if (a >= 0 && !ambHave[a]) a = -1;
    if (a == ambWant) { ambCand = -1;  ambCandT = 0;  return; }
    if (a != ambCand) { ambCand = a;  ambCandT = 0; }
    if (++ambCandT >= AMB_HOLD || ambWant < 0) { ambWant = a;  ambCand = -1;  ambCandT = 0; }
}

static void ambUpdate(void)
{
    if (!ambAsked) ambWant = -1;                              /* en la casa o los menus no hay ambiente */
    ambAsked = 0;
    if (!sfxOn) { if (ambCh >= 0 || ambF) ambStop();  return; }
    if (ambF) {                                               /* leyendo el nuevo de a poco */
        u32 k = mini(AMB_STEP, (int)(ambLen - ambGot)), got = (u32)fread(ambBuf + ambGot, 1, k, ambF);
        ambGot += got;
        if (got < k || ambGot >= ambLen) {
            fclose(ambF);  ambF = NULL;
            ambLen = ambGot & ~3u;
            if (ambLen >= 1024) {
                DC_FlushRange(ambBuf, ambLen);
                ambCh = soundPlaySample(ambBuf, SoundFormat_8Bit, ambLen, AMB_RATE, 0, 64, true, 0);
                ambVol = 0;  ambSetVol = 0;
            } else ambCur = -1;
        }
        return;
    }
    if (ambWant != ambCur) {                                  /* se apaga el de antes */
        ambVol -= 2;
        if (ambVol <= 0 || ambCh < 0) {
            ambStop();
            if (ambWant >= 0 && (ambF = sndOpen(ambFile[ambWant])) != NULL) {
                fseek(ambF, 0, SEEK_END);  ambLen = (u32)mini((int)ftell(ambF), AMB_MAX);  fseek(ambF, 0, SEEK_SET);
                ambGot = 0;  ambCur = ambWant;
            } else if (ambWant >= 0) ambHave[ambWant] = 0;
        }
    } else if (ambVol != ambTarget) ambVol += (ambVol < ambTarget) ? 1 : -1;
    if (ambCh >= 0 && ambVol != ambSetVol) { soundSetVolume(ambCh, (u8)clampi(ambVol, 0, 127)); ambSetVol = ambVol; }
    ambEvents();                                              /* v80 */
}

/* Que ambiente toca donde estas: cueva, mar cerca (olas mas fuertes mientras mas cerca), noche o la zona */
static int ambSea = 0;                      /* 0..8: cuantos de los puntos de alrededor son mar */
static void ambPick(f32 px, f32 pz)
{
    int zn, k;
    if ((tick & 15) == 0) {                               /* cada 16 cuadros: mira 8 puntos a 10 de ti */
        ambSea = 0;
        for (k = 0; k < 8; k++) {
            int a = k * 4096;
            if (waterAt(px + sinLerp(a) * 10, pz + cosLerp(a) * 10) == W_SEA) ambSea++;
        }
        if (waterAt(px, pz) == W_SEA) ambSea += 2;
    }
    if (caveIn) { ambChoose(AMB_CUEVA, 50);  return; }
    zn = zoneAt(F2I(px), F2I(pz));
    if (ambSea > 0 || zn == Z_BEACH) { ambChoose(AMB_PLAYA, 26 + mini(ambSea, 8) * 5);  return; }
    if (skyT <= 8 && zn != Z_RUINS) { ambChoose(AMB_NOCHE, zn == Z_RANCH ? 26 : 36);  return; }
    switch (zn) {
    case Z_MOSS:   ambChoose(AMB_BOSQUE, 42);  break;
    case Z_QUARRY: ambChoose(AMB_CANTERA, 40); break;
    case Z_RUINS:  ambChoose(AMB_RUINAS, 44);  break;
    case Z_RANCH:  ambChoose(AMB_LLANURAS, 26); break;      /* en el rancho, mas bajito (ahi manda la musica) */
    default:       ambChoose(AMB_LLANURAS, 38); break;
    }
}

/* Lo que hay que llamar cada cuadro en todos los menus y en el juego */
static void audioFrame(void)
{
    sfxUpdate();
    if (hopCool > 0) hopCool--;
    if (voiceCool > 0) voiceCool--;                            /* v61 */
    musicUpdate();
    ambUpdate();                                               /* v78 */
}

/* Busca la carpeta slimeranch_audio y carga los efectos. Va despues de initStorage. */
static void audioInit(void)
{
    static const char *const dirs[3] = { "slimeranch_audio/", "/slimeranch_audio/", "/_nds/slimeranch_audio/" };
    int d, i;
    sndLoaded = 0;
    for (i = 0; i < MUS_COUNT; i++) musHave[i] = 0;
    for (i = 0; i < AMB_COUNT; i++) ambHave[i] = 0;
    for (i = 0; i < EV_COUNT; i++) { if (evData[i]) free(evData[i]);  evData[i] = NULL;  evBytes[i] = 0; }   /* v80 */
    sndDir[0] = 0;
    if (!fsReady) return;
    for (d = 0; d < 3 && !sndDir[0]; d++) {
        strcpy(sndDir, dirs[d]);
        for (i = 0; i < SN_COUNT + MUS_COUNT + AMB_COUNT; i++) {
            FILE *f = sndOpen(i < SN_COUNT ? sndFile[i] : i < SN_COUNT + MUS_COUNT ? musFile[i - SN_COUNT]
                              : ambFile[i - SN_COUNT - MUS_COUNT]);
            if (f) { fclose(f); break; }
        }
        if (i == SN_COUNT + MUS_COUNT + AMB_COUNT) sndDir[0] = 0;          /* aqui no hay nada */
    }
    if (!sndDir[0]) return;

    for (i = 0; i < SN_COUNT; i++) {
        FILE *f = sndOpen(sndFile[i]);
        long n;
        if (!f) continue;
        fseek(f, 0, SEEK_END);  n = ftell(f);  fseek(f, 0, SEEK_SET);
        if (n > SND_MAXBYTES) n = SND_MAXBYTES;
        n &= ~3L;                                             /* el chip toca de 4 en 4 bytes */
        if (n >= 64) {
            sndData[i] = (s16 *)memalign(32, (size_t)n);
            if (sndData[i] && fread(sndData[i], 1, (size_t)n, f) == (size_t)n) {
                DC_FlushRange(sndData[i], (u32)n);
                sndBytes[i] = (u32)n;
                sndLoaded++;
            } else if (sndData[i]) { free(sndData[i]); sndData[i] = NULL; }
        }
        fclose(f);
    }
    for (i = 0; i < MUS_COUNT; i++) {
        FILE *f = sndOpen(musFile[i]);
        if (!f) continue;
        fseek(f, 0, SEEK_END);
        musHave[i] = (ftell(f) >= 8192);
        fclose(f);
    }
    for (i = 0; i < EV_COUNT; i++) {                          /* v80: los sueltos, a la memoria */
        FILE *f = sndOpen(evFile[i]);
        long n;
        if (!f) continue;
        fseek(f, 0, SEEK_END);  n = ftell(f);  fseek(f, 0, SEEK_SET);
        if (n > EV_MAXBYTES) n = EV_MAXBYTES;
        n &= ~3L;
        if (n >= 64 && (evData[i] = (signed char *)memalign(32, (size_t)n)) != NULL) {
            if (fread(evData[i], 1, (size_t)n, f) == (size_t)n) { DC_FlushRange(evData[i], (u32)n);  evBytes[i] = (u32)n; }
            else { free(evData[i]);  evData[i] = NULL; }
        }
        fclose(f);
    }
    for (i = 0; i < AMB_COUNT; i++) {                         /* v78: ambientes (se leen al usarlos) */
        FILE *f = sndOpen(ambFile[i]);
        if (!f) continue;
        fseek(f, 0, SEEK_END);
        ambHave[i] = (ftell(f) >= 1024);
        fclose(f);
    }
    irqSet(IRQ_VBLANK, musVblank);
    irqEnable(IRQ_VBLANK);
    musClockInit();                                       /* v80 */
}

static int musCount(void) { return musHave[0] + musHave[1] + musHave[2]; }

static u32 blobSum(const void *p, u32 n)
{
    const u8 *b = (const u8 *)p;
    u32 s = 0x1234567u;
    while (n--) s = s * 33u + *b++;
    return s;
}

static void buildSaveBlob(SaveBlob *b)
{
    int i;
    memset(b, 0, sizeof(*b));
    b->money = money;
    b->dayClock = dayClock;
    b->energy = energy;
    memcpy(b->price, price, sizeof(price));
    for (i = 0; i < NUM_PLOTS; i++) {                     /* v72: parcela por parcela (las de El Mirador van en mir) */
        SB_PLOT(b, plotType, i) = plotType[i];  SB_PLOT(b, plotUp, i) = plotUp[i];
        memcpy(SB_PLOT(b, siloAmt, i), siloAmt[i], sizeof(siloAmt[i]));
        SB_PLOT(b, feedKind, i) = feedKind[i];  SB_PLOT(b, feedAmt, i) = feedAmt[i];
        memcpy(SB_PLOT(b, colKind, i), colKind[i], sizeof(colKind[i]));
        memcpy(SB_PLOT(b, colAmt, i), colAmt[i], sizeof(colAmt[i]));
        SB_PLOT(b, coopStock, i) = coopStock[i];
    }
    memcpy(b->gardens, plants, sizeof(b->gardens));
    memcpy(b->mir.gardens, plants + SAVE_PLOTS1 * SPOTS_PER, sizeof(b->mir.gardens));
    b->pediaVer = 2 | ((tutStep + 1) << 8) | (1 << 16);   /* v82: bit 16 = parcelas ya en su lugar nuevo */               /* v81: el paso del tutorial va en los bits de arriba (0 = partida de antes) */
    memcpy(b->slots, slots, sizeof(slots));
    memcpy(b->mapSeen2, mapSeen, sizeof(mapSeen));
    mapToOld(b->mapSeen);                                 /* el de antes tambien, por si acaso */
    b->expOpen = expOpen;
    memcpy(b->soldToday, soldToday, sizeof(soldToday));
    memcpy(b->resStore, resStore, sizeof(resStore));  memcpy(b->upLevel, upLevel, sizeof(b->upLevel));
    b->upLevel2[0] = upLevel[PU_HEALTH];  b->upLevel2[1] = upLevel[PU_TANK];  b->hp = hp;
    memcpy(b->veinKey, veinKey, sizeof(veinKey));     memcpy(b->veinTaken, veinTaken, sizeof(veinTaken));
    b->veinKeys = veinKeys;
    for (i = 0; i < MAX_SLIMES; i++) {                    /* solo lo del rancho, en reposo */
        const Slime *s = &slimes[i];
        Slime *bs = (i < SAVE_SLIMES1) ? &b->slimes[i] : &b->slimes2[i - SAVE_SLIMES1];   /* v60 */
        if (i == heldLargo && s->active) {               /* el largo de la boquilla se guarda donde estas */
            *bs = *s;
            bs->sucked = 0;
        } else if (!s->active || s->sucked || !inRanchM(s->x, s->z, 0)) continue;
        else *bs = *s;
        bs->y = 0;
        bs->vx = bs->vy = bs->vz = 0;
        bs->thrown = bs->bumped = 0;
        bs->ignoreVac = 0;
    }
    memcpy(b->gordoFed, gordoFed, sizeof(gordoFed));  b->gordoDone = gordoDone;   /* v63 */
    b->capsOpen = capsOpen;                                /* v64 */
    memcpy(b->pediaSeen, pediaSeen, sizeof(pediaSeen));  memcpy(b->pediaRead, pediaRead, sizeof(pediaRead));   /* v65 */
    for (i = 0; i < MAX_ITEMS; i++) {
        const Item *it = &items[i];
        if (!it->active || it->sucked || !inRanchM(it->x, it->z, 0)) continue;
        b->items[i] = *it;
        b->items[i].y = 0;
        b->items[i].vx = b->items[i].vy = b->items[i].vz = 0;
        b->items[i].thrown = 0;
        b->items[i].ignoreVac = 0;
    }
}

/* v82: las parcelas 0..7 cambiaron de lugar. En una partida de antes, los slimes, objetos y matas
 * que estaban dentro de una parcela se mueven con ella (asi no quedan fuera del corral). */
static const short oldPlotX82[8] = { 34, 34, -14, -30, -14, -30, -14, -30 };
static const short oldPlotZ82[8] = { 46, 62, 46, 46, 62, 62, 98, 98 };
static int oldPlotAt82(f32 x, f32 z)
{
    int p;
    for (p = 0; p < 8; p++)
        if (abs(x - I2F(oldPlotX82[p])) <= I2F(PAD_HALF) && abs(z - I2F(oldPlotZ82[p])) <= I2F(PAD_HALF)) return p;
    return -1;
}
static void layoutMove82(void)
{
    int i, p;
    for (i = 0; i < MAX_SLIMES; i++) {
        Slime *s = &slimes[i];
        if (!s->active || (p = oldPlotAt82(s->x, s->z)) < 0) continue;
        s->x += I2F(plotCX[p] - oldPlotX82[p]);  s->z += I2F(plotCZ[p] - oldPlotZ82[p]);
    }
    for (i = 0; i < MAX_ITEMS; i++) {
        Item *it = &items[i];
        if (!it->active || (p = oldPlotAt82(it->x, it->z)) < 0) continue;
        it->x += I2F(plotCX[p] - oldPlotX82[p]);  it->z += I2F(plotCZ[p] - oldPlotZ82[p]);
    }
    for (i = 0; i < 8 * SPOTS_PER; i++) {
        Plant *pl = &plants[i];
        if (!pl->active || pl->plot >= 8) continue;
        pl->x += I2F(plotCX[pl->plot] - oldPlotX82[pl->plot]);  pl->z += I2F(plotCZ[pl->plot] - oldPlotZ82[pl->plot]);
        pl->gy = terrainY(pl->x, pl->z);
    }
}
static void applySaveBlob(const SaveBlob *b)
{
    int i, j;
    for (i = 0; i < 4; i++) upLevel[i] = clampi(b->upLevel[i], 0, pupMax[i]);   /* v56: primero (cambian los topes) */
    upLevel[PU_HEALTH] = clampi(b->upLevel2[0], 0, pupMax[PU_HEALTH]);
    upLevel[PU_TANK]   = clampi(b->upLevel2[1], 0, pupMax[PU_TANK]);
    hp = b->hp > 0 ? clampi(b->hp, 1, HP_MAX) : HP_MAX;   /* las de antes no traen vida: llena */
    hurtFlash = 0;  hurtCalm = 0;  knockX = knockZ = 0;
    for (i = 0; i < NUM_RES; i++) resStore[i] = clampi(b->resStore[i], 0, RES_MAX);
    veinKeys = clampi(b->veinKeys, 0, VEIN_KEYS);  veinNext = 0;
    for (i = 0; i < VEIN_KEYS; i++) { veinKey[i] = b->veinKey[i];  veinTaken[i] = clampi(b->veinTaken[i], 0, VEIN_CHARGES); }
    tallerOpen = 0;  nearTaller = 0;
    money    = clampi(b->money, 0, 99999999);
    dayClock = clampi(b->dayClock, 0, DAY_FRAMES - 1);
    energy   = clampi(b->energy, 0, ENERGY_MAX);
    tired = 0;  energyCool = 0;  sprintNow = 0;
    for (i = 0; i < NUM_TYPES; i++) price[i] = b->price[i] > 0 ? clampi(b->price[i], 1, 9999) : basePrice[i];   /* v76: el plort nuevo empieza en su precio base */
    for (i = 0; i < NUM_PLOTS; i++) {
        int pt = SB_PLOT(b, plotType, i);
        plotType[i] = (pt >= 0 && pt <= NUM_BUILDS) ? pt : PLOT_EMPTY;
        plotUp[i]   = SB_PLOT(b, plotUp, i) & (UP_IRRIG * 2 - 1);
        for (j = 0; j < SILO_KINDS; j++) siloAmt[i][j] = clampi(SB_PLOT(b, siloAmt, i)[j], 0, 9999);
    }
    for (i = 0; i < MAX_PLANTS; i++) plants[i].active = 0;
    memcpy(plants, b->gardens, sizeof(b->gardens));
    memcpy(plants + SAVE_PLOTS1 * SPOTS_PER, b->mir.gardens, sizeof(b->mir.gardens));   /* v72 */
    for (i = 0; i < NUM_SPOTS; i++) {
        plants[i].stage = clampi(plants[i].stage, 0, 2);
        plants[i].count = clampi(plants[i].count, 0, 99);
        plants[i].food  = clampi(plants[i].food, 0, NUM_FOODS - 1);
        if (FOOD_IS_MEAT(plants[i].food)) plants[i].food = 0;
        plants[i].plot  = i / SPOTS_PER;                 /* v72: cada huerto es de su parcela, siempre */
        if (plants[i].stage == 2) {                      /* v68: huertos de antes: las piezas que faltan, por bits */
            plants[i].count = mini(plants[i].count, GARDEN_SPOTS);
            plants[i].timer = 0xFFFF & ~((1 << plants[i].count) - 1);
        }
    }
    for (i = 0; i < NUM_SLOTS; i++) {
        slots[i] = b->slots[i];
        if (slots[i].item < 0 || slots[i].item >= NUM_ITEMS || slots[i].count < 0) slots[i].count = 0;
        slots[i].count = clampi(slots[i].count, 0, capOf(slots[i].item));
        if (slots[i].count == 0) slots[i].hsum = 0;
    }
    for (i = 0; i < NUM_PLOTS; i++) coopStock[i] = clampi(SB_PLOT(b, coopStock, i), 0, COOP_STOCK);   /* v60 */
    for (i = 0; i < NUM_GORDOS; i++) gordoFed[i] = clampi(b->gordoFed[i], 0, gordoDef[i].need);   /* v63 */
    gordoDone = b->gordoDone & ((1 << NUM_GORDOS) - 1);  gordoNear = -1;  tpNear = -1;
    capsOpen = b->capsOpen & ((1 << NUM_CAPS) - 1);       /* v64 */
    memset(gordoEatT, 0, sizeof(gordoEatT));  memset(gordoBurstT, 0, sizeof(gordoBurstT));
    capPopT = 0;  lavaCool = 0;
    for (i = 0; i < MAX_SLIMES; i++) {
        slimes[i] = (i < SAVE_SLIMES1) ? b->slimes[i] : b->slimes2[i - SAVE_SLIMES1];
        if (slimes[i].active && (slimes[i].type < 0 || slimes[i].type >= NUM_STYPES)) slimes[i].active = 0;   /* puros, largos y amalgama */
        slimes[i].sucked = 0;
    }
    for (i = 0; i < MAX_ITEMS; i++) {
        items[i] = b->items[i];
        if (items[i].active && (items[i].kind < 0 || items[i].kind >= NUM_ITEMS)) items[i].active = 0;
    }
    {
        int any = 0;
        if (!mapReady) mapInit();
        for (i = 0; i < MAP_BYTES; i++) any |= b->mapSeen2[i];
        if (any) memcpy(mapSeen, b->mapSeen2, sizeof(mapSeen));
        else {                                            /* v58: guardado de antes: se pasa el mapa chico al grande */
            for (i = 0; i < OMAP_BYTES; i++) any |= b->mapSeen[i];
            if (any) mapFromOld(b->mapSeen);
        }
        if (any) { mapRecount();  mapCellX = mapCellZ = 9999; }
        else mapReset();                                  /* partida de antes del mapa: empieza con el rancho */
    }
    mapOpen = 0;  marketOpen = 0;  nearMarket = 0;
    expOpen = b->expOpen & EXP_ALL;  nearSign = 0;  signConfirm = 0;
    for (i = 0; i < NUM_TYPES; i++) soldToday[i] = clampi(b->soldToday[i], 0, 9999);
    for (i = 0; i < NUM_PLOTS; i++) {                     /* v53: lo que guardan las maquinas */
        feedKind[i] = clampi(SB_PLOT(b, feedKind, i), 0, NUM_FOODS - 1);
        feedAmt[i]  = clampi(SB_PLOT(b, feedAmt, i), 0, FEED_MAX);
        for (j = 0; j < 2; j++) {
            colKind[i][j] = clampi(SB_PLOT(b, colKind, i)[j], 0, NUM_TYPES - 1);
            colAmt[i][j]  = clampi(SB_PLOT(b, colAmt, i)[j], 0, COL_MAX);
        }
    }
    memset(pullTo, 0, sizeof(pullTo));
    nearMach = -1;  machTimer = 0;
    menuPlot = -1;  nearPlot = -1;  nearSilo = -1;  siloSel = 0;  selSlot = 0;
    heldLargo = -1;
    noteTimer = 0;  saleMsgTimer = 0;  harvestCd = 0;
    chunkCX = 9999;  chunkCZ = 9999;
    lastClockTen = -1;  hudDirty = 1;
    {                                                     /* v65: Slimepedia (las partidas de antes se llenan con lo que tenias) */
        u32 hi = (PEDIA_N >= 64) ? 0xFFFFFFFFu : (PEDIA_N > 32 ? (1u << (PEDIA_N - 32)) - 1 : 0);
        pediaSeen[0] = b->pediaSeen[0];  pediaSeen[1] = b->pediaSeen[1];
        pediaRead[0] = b->pediaRead[0];  pediaRead[1] = b->pediaRead[1];
        if ((b->pediaVer & 255) < 1) { pediaShift(pediaSeen, PE_MIRADOR - 1);  pediaShift(pediaRead, PE_MIRADOR - 1); }   /* v72: El Mirador entro en medio (antes del Agua: 27) */
        if ((b->pediaVer & 255) < 2) { pediaShift(pediaSeen, PE_AGUA);  pediaShift(pediaRead, PE_AGUA); }                 /* v76: y el Slime de Agua (7) */
        pediaSeen[1] &= hi;
        pediaRead[0] &= pediaSeen[0];  pediaRead[1] &= pediaSeen[1];
        pediaOpen = 0;  pediaRd = -1;  pediaCat = 0;  memset(pediaSel, 0, sizeof(pediaSel));
        if (!pediaSeen[0] && !pediaSeen[1]) pediaFromState();
    }
    {                                                     /* v81: tutorial (las partidas de antes ya lo pasaron) */
        int ts = (b->pediaVer >> 8) & 255;
        tutStep = (ts == 0 || ts - 1 > TUT_N) ? TUT_N : ts - 1;
        tutOkT = 0;  tutEndT = 0;  tutDirty = 1;  tutSold = 0;
    }
    if (!((b->pediaVer >> 16) & 1)) layoutMove82();      /* v82: partida de antes: lo de cada parcela se muda con ella */
}

/* Pasa un guardado de 8 parcelas al formato nuevo (las parcelas de las ampliaciones quedan vacias) */
static void convertOld(SaveBlobV5 *out, const SaveCommon8 *c, const Slime *sl, int ns, const Item *it, int ni, const u8 *map)
{
    int i;
    memset(out, 0, sizeof(*out));
    out->money = c->money;  out->dayClock = c->dayClock;  out->energy = c->energy;
    memcpy(out->price, c->price, sizeof(c->price));
    memcpy(out->plotType, c->plotType, sizeof(c->plotType));
    memcpy(out->plotUp, c->plotUp, sizeof(c->plotUp));
    memcpy(out->siloAmt, c->siloAmt, sizeof(c->siloAmt));
    memcpy(out->gardens, c->gardens, sizeof(c->gardens));
    for (i = BASE_PLOTS * SPOTS_PER; i < SAVE_PLOTS1 * SPOTS_PER; i++) out->gardens[i].plot = i / SPOTS_PER;
    memcpy(out->slots, c->slots, sizeof(c->slots));
    memcpy(out->slimes, sl, ns * sizeof(Slime));
    memcpy(out->items, it, ni * sizeof(Item));
    if (map) memcpy(out->mapSeen, map, OMAP_BYTES);
    out->expOpen = 0;
}

/* v76: de la version 5 (7 tipos) a la 6 (8 tipos, con el Slime de Agua). Cambian los numeros de los
 * objetos (despues de los slimes entra uno: el Slime de Agua; despues de los plorts, su plort) y los de los largos. */
static int remapKind5(int k)
{
    if (k < OLD_TYPES) return k;                                          /* slimes */
    if (k < OLD_TYPES + NUM_FOODS + OLD_TYPES) return k + 1;               /* comidas y plorts */
    return k + 2;                                                          /* recursos y agua */
}
static int remapType5(int t)
{
    int k = 0, a, b;
    if (t >= 0 && t < OLD_TYPES) return t;
    if (t == OLD_TYPES + OLD_TYPES * (OLD_TYPES - 1) / 2) return T_AMAL;   /* el amalgama de antes */
    for (a = 0; a < OLD_TYPES; a++)
        for (b = a + 1; b < OLD_TYPES; b++, k++)
            if (t == OLD_TYPES + k) return largoType(a, b);
    return -1;
}
static void remapSlime5(Slime *d, const Slime *o)
{
    *d = *o;
    if (d->active) { d->type = remapType5(o->type);  if (d->type < 0) d->active = 0; }
}
static void convert56(SaveBlob *o, const SaveBlobV5 *v)
{
    int i, k;
    memset(o, 0, sizeof(*o));
    o->money = v->money;  o->dayClock = v->dayClock;  o->energy = v->energy;
    for (i = 0; i < NUM_TYPES; i++) o->price[i] = (i < OLD_TYPES) ? v->price[i] : 0;   /* 0: se pone el precio base al cargar */
    for (i = 0; i < NUM_TYPES; i++) o->soldToday[i] = (i < OLD_TYPES) ? v->soldToday[i] : 0;
    memcpy(o->plotType, v->plotType, sizeof(v->plotType));  memcpy(o->plotUp, v->plotUp, sizeof(v->plotUp));
    for (i = 0; i < SAVE_PLOTS1; i++) for (k = 0; k < NUM_FOODS + OLD_TYPES; k++) o->siloAmt[i][k] = v->siloAmt[i][k];
    memcpy(o->gardens, v->gardens, sizeof(v->gardens));
    for (i = 0; i < NUM_SLOTS; i++) { o->slots[i] = v->slots[i];  o->slots[i].item = remapKind5(v->slots[i].item); }
    for (i = 0; i < SAVE_SLIMES1; i++) remapSlime5(&o->slimes[i], &v->slimes[i]);
    for (i = 0; i < OLD_MAX_SLIMES - SAVE_SLIMES1; i++) remapSlime5(&o->slimes2[i], &v->slimes2[i]);
    for (i = 0; i < MAX_ITEMS; i++) { o->items[i] = v->items[i];  if (o->items[i].active) o->items[i].kind = remapKind5(v->items[i].kind); }
    memcpy(o->mapSeen, v->mapSeen, sizeof(v->mapSeen));  o->expOpen = v->expOpen;
    memcpy(o->feedKind, v->feedKind, sizeof(v->feedKind));  memcpy(o->feedAmt, v->feedAmt, sizeof(v->feedAmt));
    memcpy(o->colKind, v->colKind, sizeof(v->colKind));     memcpy(o->colAmt, v->colAmt, sizeof(v->colAmt));
    memcpy(o->resStore, v->resStore, sizeof(v->resStore));  memcpy(o->upLevel, v->upLevel, sizeof(v->upLevel));
    memcpy(o->veinKey, v->veinKey, sizeof(v->veinKey));     memcpy(o->veinTaken, v->veinTaken, sizeof(v->veinTaken));
    o->veinKeys = v->veinKeys;  memcpy(o->upLevel2, v->upLevel2, sizeof(v->upLevel2));  o->hp = v->hp;
    memcpy(o->mapSeen2, v->mapSeen2, sizeof(v->mapSeen2));  memcpy(o->coopStock, v->coopStock, sizeof(v->coopStock));
    memcpy(o->gordoFed, v->gordoFed, sizeof(v->gordoFed));  o->gordoDone = v->gordoDone;  o->capsOpen = v->capsOpen;
    memcpy(o->pediaSeen, v->pediaSeen, sizeof(v->pediaSeen));  memcpy(o->pediaRead, v->pediaRead, sizeof(v->pediaRead));
    memcpy(o->mir.plotType, v->mir.plotType, sizeof(v->mir.plotType));  memcpy(o->mir.plotUp, v->mir.plotUp, sizeof(v->mir.plotUp));
    for (i = 0; i < MIR_PLOTS; i++) for (k = 0; k < NUM_FOODS + OLD_TYPES; k++) o->mir.siloAmt[i][k] = v->mir.siloAmt[i][k];
    memcpy(o->mir.gardens, v->mir.gardens, sizeof(v->mir.gardens));
    memcpy(o->mir.feedKind, v->mir.feedKind, sizeof(v->mir.feedKind));  memcpy(o->mir.feedAmt, v->mir.feedAmt, sizeof(v->mir.feedAmt));
    memcpy(o->mir.colKind, v->mir.colKind, sizeof(v->mir.colKind));     memcpy(o->mir.colAmt, v->mir.colAmt, sizeof(v->mir.colAmt));
    memcpy(o->mir.coopStock, v->mir.coopStock, sizeof(v->mir.coopStock));
    o->pediaVer = v->pediaVer ? 1 : 0;
}

/* Lee un archivo de guardado; 1 si es valido */
static int readSaveFile(const char *path, SaveBlob *out)
{
    static SaveBlobV4 v4;
    static SaveBlobV2 v2;
    static SaveBlobV5 v5;
    static const u32 v5Size[11] = { V5K_SIZE, V5J_SIZE, V5I_SIZE, V5H_SIZE, V5G_SIZE, V5F_SIZE, V5E_SIZE, V5D_SIZE, V5C_SIZE, V5B_SIZE, V5A_SIZE };
    SaveHeader h;
    FILE *f = fopen(path, "rb");
    int ok = 0, old = 0, k;                               /* old: 1 = hay que pasarlo de la version 5 a la 6 */
    int newClock = 0;                                     /* v60: ya trae el reloj del dia nuevo */
    if (!f) return 0;
    if (fread(&h, sizeof(h), 1, f) == 1 && h.magic == SAVE_MAGIC) {
        if (h.version == SAVE_VERSION && h.size == sizeof(SaveBlob) &&
            fread(out, sizeof(SaveBlob), 1, f) == 1 && blobSum(out, sizeof(SaveBlob)) == h.sum)
            ok = 1, newClock = 1;
        else if (h.version == 5) {                        /* v49-v75: todas las medidas que hubo */
            for (k = 0; k < 11 && !ok; k++) {
                if (h.size != v5Size[k]) continue;
                memset(&v5, 0, sizeof(v5));
                if (fread(&v5, v5Size[k], 1, f) == 1 && blobSum(&v5, v5Size[k]) == h.sum) {
                    ok = 1;  old = 1;
                    newClock = (k <= 4);                  /* de v60 en adelante (K, J, I, H, G) */
                }
            }
        }
        else if (h.version == 4 && h.size == sizeof(SaveBlobV4) &&
                 fread(&v4, sizeof(SaveBlobV4), 1, f) == 1 && blobSum(&v4, sizeof(SaveBlobV4)) == h.sum) {
            convertOld(&v5, (const SaveCommon8 *)&v4, v4.slimes, SAVE_SLIMES1, v4.items, MAX_ITEMS, v4.mapSeen);
            ok = 1;  old = 1;
        }
        else if (h.version == 3 && h.size == V3_SIZE &&       /* sin mapa: el mapa queda en 0 */
                 fread(&v4, V3_SIZE, 1, f) == 1 && blobSum(&v4, V3_SIZE) == h.sum) {
            convertOld(&v5, (const SaveCommon8 *)&v4, v4.slimes, SAVE_SLIMES1, v4.items, MAX_ITEMS, NULL);
            ok = 1;  old = 1;
        }
        else if (h.version == 2 && h.size == sizeof(SaveBlobV2) &&
                 fread(&v2, sizeof(SaveBlobV2), 1, f) == 1 && blobSum(&v2, sizeof(SaveBlobV2)) == h.sum) {
            convertOld(&v5, (const SaveCommon8 *)&v2, v2.slimes, V2_SLIMES, v2.items, V2_ITEMS, NULL);
            ok = 1;  old = 1;
        }
    }
    fclose(f);
    if (ok && old) convert56(out, &v5);
    /* v60: en los guardados de antes el dia duraba 36000 cuadros: la misma hora en el reloj nuevo */
    if (ok && !newClock)
        out->dayClock = (int)((long long)clampi(out->dayClock, 0, 35999) * DAY_FRAMES / 36000);
    return ok;
}

/* Escribe primero a un temporal y luego lo cambia: un corte de luz no deja el guardado a medias */
static int writeSaveFile(const char *path, const char *tmp, const SaveBlob *b)
{
    SaveHeader h;
    FILE *f = fopen(tmp, "wb");
    int ok;
    if (!f) return 0;
    h.magic = SAVE_MAGIC;  h.version = SAVE_VERSION;  h.size = sizeof(SaveBlob);
    h.sum = blobSum(b, sizeof(SaveBlob));
    ok = (fwrite(&h, sizeof(h), 1, f) == 1 && fwrite(b, sizeof(SaveBlob), 1, f) == 1);
    if (fclose(f) != 0) ok = 0;
    if (!ok) { remove(tmp); return 0; }
    remove(path);
    if (rename(tmp, path) != 0) return 0;
    return 1;
}

static int saveGame(void)
{
    static SaveBlob tmp;
    if (!fsReady) return 0;
    buildSaveBlob(&tmp);
    if (!writeSaveFile(SAVE_FILE(), SAVE_TMPF(), &tmp)) return 0;
    saveBlob = tmp;
    hasSave = 1;
    return 1;
}

static void refreshSaveInfo(void)
{
    hasSave = fsReady ? readSaveFile(SAVE_FILE(), &saveBlob) : 0;
}

#define CFG_PATH "slimeranch.cfg"
static void uiLoadTheme(void)
{
    FILE *f;
    int t = 0;
    if (fsReady && (f = fopen(CFG_PATH, "rb")) != NULL) {
        int c = fgetc(f);
        if (c >= 'A' && c < 'A' + UI_THEMES) t = c - 'A';
        c = fgetc(f);                                     /* v81: 2a letra: T = tutorial prendido, N = apagado */
        tutOn = (c != 'N');
        fclose(f);
    }
    uiSetTheme(t);
}
static void uiSaveTheme(void)
{
    FILE *f;
    if (!fsReady || (f = fopen(CFG_PATH, "wb")) == NULL) return;
    fputc('A' + uiTheme, f);
    fputc(tutOn ? 'T' : 'N', f);                          /* v81 */
    fclose(f);
}

/* Mundo de una partida nueva */
static void newGameWorld(void)
{
    int i;
    money = START_MONEY;
    dayClock = DAY_FRAMES * 9 / 24;
    energy = ENERGY_MAX;  energyCool = 0;  tired = 0;  sprintNow = 0;
    for (i = 0; i < NUM_TYPES; i++) { price[i] = basePrice[i];  soldToday[i] = 0; }
    initPlots();
    for (i = 0; i < NUM_SLOTS; i++) { slots[i].item = 0; slots[i].count = 0; slots[i].hsum = 0; }
    for (i = 0; i < MAX_SLIMES; i++) slimes[i].active = 0;
    for (i = 0; i < MAX_ITEMS; i++) items[i].active = 0;
    placeStarter();
    mapReset();  mapOpen = 0;  marketOpen = 0;  expOpen = 0;  nearSign = 0;
    memset(upLevel, 0, sizeof(upLevel));  memset(resStore, 0, sizeof(resStore));   /* v56 */
    capsOpen = 0;                                          /* v64 */
    memset(pediaSeen, 0, sizeof(pediaSeen));  memset(pediaRead, 0, sizeof(pediaRead));   /* v65 */
    pediaOpen = 0;  pediaRd = -1;  pediaCat = 0;  memset(pediaSel, 0, sizeof(pediaSel));
    memset(gordoFed, 0, sizeof(gordoFed));  gordoDone = 0;  gordoNear = -1;  tpNear = -1;   /* v63 */
    memset(gordoEatT, 0, sizeof(gordoEatT));  memset(gordoBurstT, 0, sizeof(gordoBurstT));
    capPopT = 0;  lavaCool = 0;
    veinsRefill();  tallerOpen = 0;  nearTaller = 0;  tallerSel = 0;
    energy = ENERGY_MAX;  hp = HP_MAX;  hurtFlash = 0;  hurtCalm = 0;  knockX = knockZ = 0;
    selSlot = 0;  noteTimer = 0;  saleMsgTimer = 0;  harvestCd = 0;  siloTimer = 0;
    chunkCX = 9999;  chunkCZ = 9999;
    lastClockTen = -1;  hudDirty = 1;
    tutStep = 0;  tutOkT = 0;  tutEndT = 0;  tutDirty = 1;  tutSold = 0;   /* v81: el tutorial empieza de cero */
}

/* ------------------------------------------------------------------ */
/* Menu de inicio                                                      */
/* ------------------------------------------------------------------ */

#define TITLE_NEW     0
#define TITLE_CONT    1
#define TITLE_MULTI   2

#define TUTBTN_X0  10                     /* v81: el boton del tutorial en el menu de inicio */
#define TUTBTN_X1  124
#define TUTBTN_Y0  141
#define TUTBTN_Y1  157
static void titlePrint(int sel, const char *msg)
{
    static const char *const opt[3] = { "Nueva partida", "Continuar", "Multijugador (pronto)" };
    int i;
    uiDyn(0, sel, 57 + sel * 24, 57 + sel * 24 + 22);
    uiDyn(1, tutOn, TUTBTN_Y0, TUTBTN_Y1 + 1);             /* v81 */
    uiBegin(2, 4, hasSave);
    uiBackground();
    uiLogo(29, 5, "SLIME RANCH", 3, UC_SEL, UC_BORDER, UC_PANEL);
    uiLogo(116, 31, "DS", 2, UC_SEL, UC_BORDER, UC_PANEL);
    uiText(6, 6, TX_DIM, "prototipo homebrew 3D");
    for (i = 0; i < 3; i++) {
        int y = 57 + i * 24, s = (i == sel);
        uiRRect(12, y, 244, y + 22, s ? UC_SEL : UC_CARD, s ? UC_SEL : UC_BORDER, 5, 2, -1);
        if (i == 0) uiSlimeIcon(28, y + 5, 0);                       /* v84: iconos mas a la izquierda (separados del texto) */
        else if (i == 1) { static const int hc[4] = { UC_BORDER, UC_PANEL, UC_COIN, UC_COIN }; uiIcon(28, y + 5, IC_HOUSE, hc); }
        else { uiSlimeIcon(24, y + 5, 1); uiSlimeIcon(32, y + 5, 2); }
        uiText(6, 8 + i * 3, s ? TX_ONSEL : (i == 1 && !hasSave) || i == 2 ? TX_DIM : TX_NORMAL, "%s%s",
               opt[i], (i == 1 && !hasSave) ? " (sin partida)" : "");
    }
    uiPanel(3, 139, 253, 189);
    uiRRect(TUTBTN_X0, TUTBTN_Y0, TUTBTN_X1, TUTBTN_Y1, tutOn ? UC_SEL : UC_CARD, tutOn ? UC_SEL : UC_BORDER, 4, 1, -1);   /* v81 */
    uiText(3, 18, tutOn ? TX_ONSEL : TX_NORMAL, "Tutorial: %s", tutOn ? "SI" : "NO");
    uiText(17, 18, TX_DIM, "X o toca");
    if (!fsReady) uiText(2, 20, TX_WARN, "%s", fsErr == 1 ? "Falta -lfat: no se guarda" : "La SD no responde: sin guardar");
    else if (!sndDir[0]) uiText(2, 20, TX_DIM, "Sin carpeta slimeranch_audio");
    else uiText(2, 20, TX_DIM, "Audio: %d/%d sfx, %d/%d musica", sndLoaded, SN_COUNT, musCount(), MUS_COUNT);
    if (msg[0]) uiText(2, 22, TX_ACCENT, "%.28s", msg);
    else if (tester) uiText(2, 22, TX_WARN, "MODO TESTER: dinero infinito");
    uiEnd();
}

/* Busca un rincon de la pradera para el menu de inicio: centro libre y un arco de ~70 grados
 * sin montanas, arboles ni rocas por donde se mece la camara (a TITLE_R del centro).
 * Devuelve el centro y el angulo del medio del arco; pone ahi unos slimes de la zona. */
#define TITLE_R      8
#define TITLE_SLIMES 7
#define TITLE_SWITCH 1500                   /* cuadros en cada rincon (25 s) */
#define TITLE_SWING  ANG(25)                /* la camara se mece +-25 grados */
static int titleDirFree(f32 cx, f32 cz, int dir, f32 g0)    /* dir 0..15: camara en ese angulo */
{
    int i, yaw = dir * 2048;
    f32 px = cx + sinLerp(yaw) * TITLE_R, pz = cz + cosLerp(yaw) * TITLE_R;
    if (mountDist(F2I(px), F2I(pz)) > 0 || inRanchM(px, pz, 4)) return 0;
    if (abs(terrainY(px, pz) - g0) > I2F(2)) return 0;
    for (i = 0; i < numObjs; i++) {
        f32 dx = objs[i].x - px, dz = objs[i].z - pz, ox = objs[i].x - cx, oz = objs[i].z - cz;
        f32 lim = objs[i].r + floattof32(1.2);
        if (mulf32(dx, dx) + mulf32(dz, dz) < mulf32(lim, lim)) return 0;          /* la camara choca */
        /* algo entre la camara y el centro: distancia a la linea */
        {
            f32 ux = -sinLerp(yaw), uz = -cosLerp(yaw);                             /* de la camara al centro */
            f32 t = mulf32(-dx, ux) + mulf32(-dz, uz);
            if (t > I2F(1) && t < I2F(TITLE_R - 1)) {
                f32 qx = -dx - mulf32(ux, t), qz = -dz - mulf32(uz, t);
                if (mulf32(qx, qx) + mulf32(qz, qz) < mulf32(objs[i].r + floattof32(0.4), objs[i].r + floattof32(0.4))) return 0;
            }
        }
        (void)ox; (void)oz;
    }
    return 1;
}
static void titleView(f32 *ox, f32 *oz, int *oyaw)
{
    int tries, i;
    for (tries = 0; tries < 80; tries++) {
        int x = -110 + rand() % 221, z = -130 + rand() % 150, zn, d, best = -1;
        f32 cx = I2F(x), cz = I2F(z), g0;
        if (tries == 79) { cx = 0; cz = I2F(10); }            /* plan B: el camino a la puerta del rancho */
        zn = zoneAt(F2I(cx), F2I(cz));
        if (tries < 79 && (zn == Z_RANCH || inRanchM(cx, cz, 14) || mountDist(F2I(cx), F2I(cz)) > 0)) continue;
        g0 = terrainY(cx, cz);
        chunkCX = cx >> CHUNK_SHIFT;  chunkCZ = cz >> CHUNK_SHIFT;
        rebuildChunks(chunkCX, chunkCZ);
        for (i = 0; i < numObjs; i++) {                       /* el centro, libre */
            f32 dx = objs[i].x - cx, dz = objs[i].z - cz;
            if (mulf32(dx, dx) + mulf32(dz, dz) < I2F(9)) break;
        }
        if (i < numObjs && tries < 79) continue;
        for (d = 0; d < 16 && best < 0; d++) {                /* 3 direcciones seguidas libres */
            int k = (d + rand()) & 15;
            if (titleDirFree(cx, cz, (k + 15) & 15, g0) && titleDirFree(cx, cz, k, g0) && titleDirFree(cx, cz, (k + 1) & 15, g0))
                best = k;
        }
        if (best < 0) {
            if (tries < 79) continue;
            best = 8;                                          /* plan B: mirando al norte */
        }
        *ox = cx;  *oz = cz;  *oyaw = best * 2048;
        for (i = 0; i < MAX_SLIMES; i++) slimes[i].active = 0;
        for (i = 0; i < MAX_ITEMS; i++) items[i].active = 0;
        heldLargo = -1;
        for (i = 0; i < TITLE_SLIMES; i++) {
            int ang = rand() & 0x7FFF, r = 1 + rand() % 5;
            initSlime(&slimes[i], zoneSlime[zn == Z_RANCH ? Z_REEF : zn][rand() & 1], cx + sinLerp(ang) * r, cz + cosLerp(ang) * r);
            slimes[i].hunger = 0;
        }
        return;
    }
}

/* Devuelve TITLE_NEW o TITLE_CONT */
static int titleMenu(void)
{
    int sel = hasSave ? 1 : 0, dirty = 1, touchFrames = 0, msgT = 0, f = 0, fade = 0;
    const char *msg = "";
    f32 cx = 0, cz = I2F(10);
    int yaw0 = ANG(180);

    dayClock = DAY_FRAMES * 13 / 24 - 1;                      /* siempre de dia */
    updateDayNight();
    titleView(&cx, &cz, &yaw0);

    while (1) {
        u32 held, down;
        int yaw;
        f32 px, pz;
        scanKeys();
        held = keysHeld();
        down = keysDown();
        tick++;  f++;

        if (down & KEY_DOWN) { sel = (sel + 1) % 3; dirty = 1; SFX_BLIP(); }
        if (down & KEY_UP)   { sel = (sel + 2) % 3; dirty = 1; SFX_BLIP(); }
        if (held & KEY_TOUCH) touchFrames++; else touchFrames = 0;
        if (touchFrames == 2) {
            touchPosition t;
            touchRead(&t);
            if (t.py >= 60 && t.py < 132) {
                int idx = (t.py - 60) / 24;
                if (idx > 2) idx = 2;
                sel = idx;
                down |= KEY_A;
                dirty = 1;
            } else if (t.px >= TUTBTN_X0 - 2 && t.px < 200 && t.py >= TUTBTN_Y0 - 3 && t.py < TUTBTN_Y1 + 3) {
                down |= KEY_X;                            /* v81: tocar el boton del tutorial */
            }
        }
        if (down & KEY_X) {                               /* v81: prender o apagar el tutorial */
            tutOn ^= 1;  uiSaveTheme();
            msg = tutOn ? "Tutorial prendido" : "Tutorial apagado";  msgT = 120;  dirty = 1;
            SFX_BLIP();
        }
#if MODO_TESTER
        if ((down & KEY_SELECT) && (held & KEY_L) && (held & KEY_R)) {   /* combinacion secreta */
            tester = !tester;
            refreshSaveInfo();                            /* el tester tiene su propia partida */
            if (sel == TITLE_CONT && !hasSave) sel = TITLE_NEW;
            msg = tester ? "Modo tester activado" : "Modo tester apagado";  msgT = 120;  dirty = 1;
            SFX_BUY();
        }
#endif
        if (down & (KEY_A | KEY_START)) {
            if (sel == TITLE_NEW) { setBrightness(3, 0); return TITLE_NEW; }
            if (sel == TITLE_CONT) {
                if (hasSave) { setBrightness(3, 0); return TITLE_CONT; }
                msg = "No hay partida guardada";  msgT = 120;  dirty = 1;
            } else {
                msg = "Multijugador: proximamente";  msgT = 120;  dirty = 1;
            }
        }
        if (msgT > 0 && --msgT == 0) { msg = "";  dirty = 1; }
        if (dirty) { titlePrint(sel, msg);  dirty = 0; }

        /* cada ~25 s: la pantalla se oscurece y pasa a otro rincon de la pradera */
        if (f % TITLE_SWITCH >= TITLE_SWITCH - 20) {
            fade = f % TITLE_SWITCH - (TITLE_SWITCH - 20) + 1;
            setBrightness(1, -(fade * 16 / 20));
            if (fade == 20) titleView(&cx, &cz, &yaw0);
        } else if (fade > 0) {
            fade--;
            setBrightness(1, -(fade * 16 / 20));
        }

        /* la camara se mece despacio por el arco libre, mirando al centro */
        dayClock = DAY_FRAMES * 13 / 24 - 1;
        updateDayNight();
        yaw = (yaw0 + mulf32(sinLerp((f * 40) & 0x7FFF), TITLE_SWING)) & 0x7FFF;
        px = cx + sinLerp(yaw) * TITLE_R;
        pz = cz + cosLerp(yaw) * TITLE_R;
        gpx = px;  gpz = pz;
        if ((px >> CHUNK_SHIFT) != chunkCX || (pz >> CHUNK_SHIFT) != chunkCZ) {
            chunkCX = px >> CHUNK_SHIFT;  chunkCZ = pz >> CHUNK_SHIFT;
            rebuildChunks(chunkCX, chunkCZ);
        }
        updateSlimes();
        camFX = -sinLerp(yaw);  camFZ = -cosLerp(yaw);
        renderScene(px, terrainY(px, pz) + floattof32(0.6), pz, yaw, ANG(8), -1);
        musicChoose(MUS_RANCHO);
        audioFrame();
        glFlush(2);
        swiWaitForVBlank();
        uiPresent();                       /* la pantalla de abajo, ya preparada */
    }
}

/* ------------------------------------------------------------------ */
/* El cuarto de la casa (pantalla de arriba) y su menu                 */
/* ------------------------------------------------------------------ */

#define ROOM_CLOSE    0
#define ROOM_TITLE    1
#define SLEEP_HOUR    6                     /* siempre amaneces a las 6:00 */

static void roomQuad(v16 x0, v16 y0, v16 z0, v16 x1, v16 y1, v16 z1, v16 x2, v16 y2, v16 z2, v16 x3, v16 y3, v16 z3)
{
    glVertex3v16(x0, y0, z0); glVertex3v16(x1, y1, z1); glVertex3v16(x2, y2, z2); glVertex3v16(x3, y3, z3);
}

static void drawRoomScene(int f)
{
    const v16 W = floattov16(4.0), H = floattov16(3.4), ZB = floattov16(-3.0), ZF = floattov16(4.4);
    int savedLight = lightK, i;

    fogK = 0;
    slimeLowDetail = 0;
    lightK = 20 + (skyT * 8) / 32;            /* mas oscuro de noche, calido de dia */
    twoSidedDepth++;                          /* v78: el cuarto se ve desde adentro: sin culling */
    glPolyFmt(POLY_OPACO);
    glLoadIdentity();
    glRotateXi(ANG(9));
    glTranslatef32(0, -floattof32(1.7), -floattof32(3.4));

    glBegin(GL_QUADS);
    setColor(22, 15, 9);  roomQuad(-W, 0, ZB, W, 0, ZB, W, 0, ZF, -W, 0, ZF);                 /* piso */
    setColor(27, 24, 19); roomQuad(-W, 0, ZB, W, 0, ZB, W, H, ZB, -W, H, ZB);                 /* pared del fondo */
    setColor(24, 21, 16); roomQuad(-W, 0, ZB, -W, 0, ZF, -W, H, ZF, -W, H, ZB);               /* izquierda */
    setColor(24, 21, 16); roomQuad(W, 0, ZB, W, 0, ZF, W, H, ZF, W, H, ZB);                   /* derecha */
    setColor(17, 13, 9);  roomQuad(-W, H, ZB, W, H, ZB, W, H, ZF, -W, H, ZF);                 /* techo */
    glEnd();

    /* ventana en el fondo: deja ver el cielo (y estrellas de noche) */
    glPushMatrix();
    glTranslatef32(0, floattof32(1.2), ZB + floattof32(0.06));
    drawBox(floattov16(1.25), floattov16(1.45), floattov16(0.05), 14, 9, 4);                    /* marco */
    glTranslatef32(0, floattof32(0.1), floattof32(0.07));
    {
        int sr = skyR, sg = skyG, sb = skyB;
        glBegin(GL_QUADS);
        glColor(RGB15(clampi(sr - 3, 0, 31), clampi(sg - 3, 0, 31), clampi(sb - 2, 0, 31)));
        glVertex3v16(floattov16(-1.1), 0, 0);       glVertex3v16(floattov16(1.1), 0, 0);
        glColor(RGB15(clampi(sr, 0, 31), clampi(sg, 0, 31), clampi(sb, 0, 31)));
        glVertex3v16(floattov16(1.1), floattov16(1.15), 0);  glVertex3v16(floattov16(-1.1), floattov16(1.15), 0);
        if (skyT < 12) {                                                                         /* estrellas y luna */
            glColor(RGB15(31, 31, 28));
            for (i = 0; i < 7; i++) {
                v16 sx = (v16)(floattov16(-0.9) + i * floattov16(0.3) + ((i * 37) % 5) * 60);
                v16 sy = (v16)(floattov16(0.3) + ((i * 53) % 7) * floattov16(0.1));
                v16 d = floattov16(0.035);
                glVertex3v16(sx - d, sy - d, floattov16(0.01)); glVertex3v16(sx + d, sy - d, floattov16(0.01));
                glVertex3v16(sx + d, sy + d, floattov16(0.01)); glVertex3v16(sx - d, sy + d, floattov16(0.01));
            }
        } else if (skyT > 24) {                                                                  /* sol */
            glColor(RGB15(31, 30, 18));
            glVertex3v16(floattov16(0.4), floattov16(0.7), floattov16(0.01));  glVertex3v16(floattov16(0.8), floattov16(0.7), floattov16(0.01));
            glVertex3v16(floattov16(0.8), floattov16(1.05), floattov16(0.01)); glVertex3v16(floattov16(0.4), floattov16(1.05), floattov16(0.01));
        }
        glEnd();
    }
    glPopMatrix(1);

    glPushMatrix();                                                                              /* cruz de la ventana */
    glTranslatef32(0, floattof32(1.3), ZB + floattof32(0.2));
    drawBox(floattov16(0.04), floattov16(1.25), floattov16(0.03), 14, 9, 4);
    glTranslatef32(0, floattof32(0.62), 0);
    drawBox(floattov16(1.15), floattov16(0.04), floattov16(0.03), 14, 9, 4);
    glPopMatrix(1);

    /* cama */
    glPushMatrix();
    glTranslatef32(-floattof32(2.3), 0, -floattof32(1.5));
    drawBox(floattov16(1.0), floattov16(0.45), floattov16(1.5), 18, 11, 6);                      /* base */
    glTranslatef32(0, floattof32(0.45), 0);
    drawBox(floattov16(0.92), floattov16(0.22), floattov16(1.42), 10, 17, 29);                   /* colchon */
    glPushMatrix();
    glTranslatef32(0, floattof32(0.22), -floattof32(1.0));
    drawBox(floattov16(0.6), floattov16(0.15), floattov16(0.3), 29, 29, 28);                     /* almohada */
    glPopMatrix(1);
    glPushMatrix();                                                                              /* peluche de slime */
    glTranslatef32(floattof32(0.2), floattof32(0.22), floattof32(0.5));
    glScalef32(floattof32(0.5), floattof32(0.5) + (sinLerp((f * 300) & 0x7FFF) >> 6), floattof32(0.5));
    drawSlimeBody(slimeCol[0][0], slimeCol[0][1], slimeCol[0][2]);
    glPopMatrix(1);
    glPopMatrix(1);

    /* alfombra */
    glPushMatrix();
    glTranslatef32(floattof32(0.3), 0, floattof32(1.2));
    drawBox(floattov16(1.5), floattov16(0.03), floattov16(1.0), 26, 8, 9);
    glPopMatrix(1);

    /* mesita con una lampara que no se apaga */
    glPushMatrix();
    glTranslatef32(floattof32(2.7), 0, -floattof32(2.2));
    drawBox(floattov16(0.7), floattov16(0.8), floattov16(0.6), 20, 14, 8);
    glTranslatef32(0, floattof32(0.8), 0);
    drawBox(floattov16(0.06), floattov16(0.5), floattov16(0.06), 12, 12, 14);
    glTranslatef32(0, floattof32(0.5), 0);
    lightK = 32;
    drawBox(floattov16(0.22), floattov16(0.26), floattov16(0.22), 31, 28, 14);
    glPopMatrix(1);

    lightK = savedLight;
    twoSidedDepth--;
    glPolyFmt(POLY_OPACO);
}

/* Abre el cuarto. Devuelve ROOM_CLOSE (salir de la casa) o ROOM_TITLE (volver al menu principal) */
/* Pasa la noche: crecen las cosechas, los slimes tienen hambre y los precios se recuperan */
static void sleepThroughNight(void)
{
    int k, d = (int)((long long)SLEEP_HOUR * 60 * DAY_FRAMES / 1440) - dayClock;
    if (d <= 0) d += DAY_FRAMES;                               /* si ya eran las 6:00, pasa un dia entero */
    /* v60: sin simular cuadro por cuadro (el dia ahora es mas largo): todo lo que crece queda listo */
    for (k = 0; k < MAX_PLANTS; k++) {
        Plant *p = &plants[k];
        if (!p->active || (p->stage != 1 && !(p->plot < 0 && p->stage == 0))) {
            if (p->active && p->plot < 0 && p->stage == 2 && FOOD_IS_FRUIT(p->food)) p->count = FRUIT_MAX(p);
            continue;
        }
        p->stage = 2;
        p->count = (p->plot >= 0) ? gardenCap(p->plot) : FOOD_IS_FRUIT(p->food) ? FRUIT_MAX(p) : 1;
        p->timer = (p->plot >= 0) ? 0 : BERRY_REGROW;
    }
    for (k = 0; k < MAX_SLIMES; k++)
        if (slimes[k].active && slimes[k].type == T_AGUA) { if (aguaWet(&slimes[k])) slimes[k].fade = AGUA_PLORT_T - 90; }   /* v76: amanece con su plort listo */
        else if (slimes[k].active) slimes[k].hunger = mini(HUNGER_MAX, slimes[k].hunger + d / HUNGER_TICK);
    if (dayClock + d >= DAY_FRAMES) newMarketDay();            /* paso la medianoche durmiendo */
    ranchRefill(0);                                            /* v60: despiertas a las 6:00 con todo lleno */
}

/* v54: caerse al mar slime: se te va la mochila (y lo pegado a la boquilla), pasa la noche
 * como si durmieras y despiertas a las 6:00 afuera de tu casa (regla de Emi) */
static void faint(f32 *px, f32 *pz, f32 *py, f32 *pvy, int *yaw, const char *why);
static void seaFall(f32 *px, f32 *pz, f32 *py, f32 *pvy, int *yaw)
{
    faint(px, pz, py, pvy, yaw, "Te hundiste en el mar slime...");
}
/* v57: desmayarse (mar slime o sin vida): igual que caerse al mar */
static void faint(f32 *px, f32 *pz, f32 *py, f32 *pvy, int *yaw, const char *why)
{
    int k;
    for (k = 0; k <= 24; k++) { setBrightness(3, -(k * 16 / 24)); swiWaitForVBlank(); }
    for (k = 0; k < NUM_SLOTS; k++) { slots[k].count = 0;  slots[k].hsum = 0; }
    if (heldLargo >= 0) { slimes[heldLargo].active = 0;  heldLargo = -1; }
    sleepThroughNight();
    dayClock = (int)((long long)SLEEP_HOUR * 60 * DAY_FRAMES / 1440);
    energy = ENERGY_MAX;  tired = 0;  energyCool = 0;
    updateDayNight();
    *px = HOUSE_X;  *pz = HOUSE_Z - I2F(9);  *py = terrainY(*px, *pz);  *pvy = 0;  *yaw = 0;
    hp = HP_MAX;  hurtFlash = 0;  knockX = knockZ = 0;
    noteText = why;  noteTimer = 300;
    hudDirty = 1;
    setBrightness(3, 0);
}

/* Pantalla de abajo del cuarto */
#define ROOM_OPTS 6                                 /* v65: + Slimepedia (v66: Correo) */
static void roomPrint(const char *const *opt, int sel, const char *msg)
{
    static const int houseC[4] = { UC_BORDER, UC_PANEL, UC_COIN, UC_COIN };
    static const int clockC[4] = { UC_WHITE, UC_COIN, UC_WHITE, UC_WHITE };
    static const int boltC[4] = { UC_BOLT, UC_BOLT, UC_BOLT, UC_BOLT };
    int i;
    uiDyn(0, sel, CARD_Y0(8 + sel * 2), CARD_Y1(8 + sel * 2));
    uiDyn(1, energy * 140 / ENERGY_MAX, 24, 32);                            /* la barra de energia */
    uiBegin(1, 5);
    uiBackground();
    uiPanel(3, 3, 253, 37);
    uiIcon(8, 8, IC_HOUSE, houseC);
    uiText(2, 1, TX_ACCENT, "TU CASA");
    uiIcon(8, 16, IC_CLOCK, clockC);
    uiText(2, 2, TX_NORMAL, "%02d:%02d", clockMinutes() / 60, clockMinutes() % 60);
    uiCoin(72, 16);
    uiText(10, 2, TX_NORMAL, "$%d", money);
    uiIcon(8, 24, IC_BOLT, boltC);
    uiBar(18, 24, 162, 32, energy, ENERGY_MAX, UC_BAR);
    uiText(21, 3, TX_DIM, "%d%%", energy * 100 / ENERGY_MAX);
    uiPanel(3, 53, 253, 159);
    uiTab(2, 6, 10);
    uiText(2, 6, TX_ONTAB, "QUE HACES?");
    for (i = 0; i < ROOM_OPTS; i++) {
        int row = 8 + i * 2, s = (i == sel);
        uiCard(row, 9, 247, s);
        if (i == 3) uiText(3, row, s ? TX_ONSEL : TX_NORMAL, "%s: %s", opt[i], uiThemes[uiTheme].name);
        else        uiText(3, row, s ? TX_ONSEL : TX_NORMAL, "%s", opt[i]);
    }
    uiPanel(3, 163, 253, 189);
    if (!fsReady) uiText(2, 21, TX_WARN, "%s", fsErr == 1 ? "Falta -lfat: no se guarda" : "SD sin responder: no se guarda");
    else uiText(2, 21, TX_DIM, "A: elegir   B: salir");
    if (msg[0]) uiText(2, 22, TX_ACCENT, "%.28s", msg);
    uiEnd();
}

/* v66: CORREO de la casa. Aqui llegaran cartas de los rancheros lejanos (historia y la red de intercambio).
 * Por ahora el buzon esta vacio. Para agregar cartas: una lista como la de la Slimepedia (nombre, texto)
 * y los bits de "llego" y "leida" en el guardado. */
static const char *const IC_MAIL[8] = { "11111111", "13222231", "12322321", "12233221", "12222221", "12222221", "11111111", "........" };
static void mailMenuDef(ListMenu *m)
{
    memset(m, 0, sizeof *m);
    m->id = 11;
    m->title = "CORREO";
    m->hint = "B: volver";
    m->tab = "BUZON";
    m->count = 1;
    m->sel = 0;
    m->name[0] = "Sin cartas";  m->state[0] = LM_EMPTY;  m->icon[0] = IC_MAIL;
    m->button = "VOLVER";
    m->desc = "Aqui llegaran cartas de";
    m->desc2 = "rancheros lejanos. Pronto!";
}
static void mailRoom(int *f)
{
    int tf = 0, dirty = 1, done = 0;
    SFX_BLIP();
    while (!done) {
        u32 held, down;
        scanKeys();
        held = keysHeld();
        down = keysDown();
        (*f)++;
        if (down & (KEY_B | KEY_SELECT | KEY_A)) done = 1;
        if (held & KEY_TOUCH) tf++; else tf = 0;
        if (tf == 2) {
            touchPosition t;
            ListMenu m;
            touchRead(&t);
            mailMenuDef(&m);
            if (lmHit(&m, t.py) == LM_BUTTON) done = 1;
        }
        drawRoomScene(*f);
        audioFrame();
        if (dirty) { ListMenu m;  mailMenuDef(&m);  lmDraw(&m);  uiEnd();  dirty = 0; }
        glFlush(2);
        swiWaitForVBlank();
        uiPresent();
    }
    SFX_BLIP();
}

static int roomMenu(void)
{
    static const char *opt[ROOM_OPTS] = { "Dormir (hasta las 06:00)", "Guardar partida", "Correo", "Estilo", "Volver al menu principal", "Salir de la casa" };
    int sel = 0, f = 0, dirty = 1, touchFrames = 0, msgT = 0, confirm = 0;
    int phase = 0, fade = 0;                  /* phase: 0 normal, 1 oscureciendo, 2 aclarando */
    const char *msg = "";
    u32 held, down;
    int savedClear = 0;
    (void)savedClear;

    while (1) {
        int act = -1;
        scanKeys();
        held = keysHeld();
        down = keysDown();
        f++;

        if (phase == 0) {
            if (down & KEY_DOWN) { sel = (sel + 1) % ROOM_OPTS; dirty = 1; confirm = 0; SFX_BLIP(); }
            if (down & KEY_UP)   { sel = (sel + ROOM_OPTS - 1) % ROOM_OPTS; dirty = 1; confirm = 0; SFX_BLIP(); }
            if (down & KEY_A) act = sel;
            if (down & (KEY_B | KEY_SELECT)) act = 5;
            if (held & KEY_TOUCH) touchFrames++; else touchFrames = 0;
            if (touchFrames == 2) {
                touchPosition t;
                touchRead(&t);
                if (t.py >= 60 && t.py < 60 + 16 * ROOM_OPTS) {
                    int idx = (t.py - 60) / 16;
                    if (idx != sel) { sel = idx; confirm = 0; dirty = 1; }
                    act = idx;
                }
            }
            if (act == 0) {                   /* dormir: se apaga la pantalla, amanece a las 6:00 */
                phase = 1;  fade = 0;  confirm = 0;
            } else if (act == 1) {
                if (!fsReady)       msg = (fsErr == 1) ? "Falta -lfat en el Makefile" : "La SD no responde (DLDI?)";
                else if (saveGame()) msg = "Partida guardada";
                else                msg = "Error al guardar";
                msgT = 150;  dirty = 1;  confirm = 0;
            } else if (act == 2) {                  /* v66: el correo (el cuarto sigue de fondo) */
                mailRoom(&f);
                uiForget();  dirty = 1;  confirm = 0;
            } else if (act == 3) {                  /* cambia el estilo de los menus (y lo recuerda) */
                uiSetTheme((uiTheme + 1) % UI_THEMES);
                uiSaveTheme();
                msg = "Estilo cambiado";  msgT = 90;  dirty = 1;  confirm = 0;
            } else if (act == 4) {
                if (confirm) { setBrightness(3, 0); return ROOM_TITLE; }
                confirm = 1;  msg = "Se pierde lo no guardado. Otra vez: sale";
                msgT = 200;  dirty = 1;
            } else if (act == 5) {
                setBrightness(3, 0);
                return ROOM_CLOSE;
            }
        } else if (phase == 1) {
            fade++;
            setBrightness(3, -(fade * 16 / 24));
            if (fade >= 24) {
                sleepThroughNight();
                dayClock = (int)((long long)SLEEP_HOUR * 60 * DAY_FRAMES / 1440);
                energy = ENERGY_MAX;  tired = 0;  energyCool = 0;
                hp = HP_MAX;                                          /* v57 */
                updateDayNight();
                msg = "Dormiste. Son las 06:00";  msgT = 200;  dirty = 1;
                phase = 2;  fade = 0;
            }
        } else {
            fade++;
            setBrightness(3, -16 + (fade * 16 / 24));
            if (fade >= 24) { setBrightness(3, 0); phase = 0; }
        }
        if (msgT > 0 && --msgT == 0) { msg = "";  dirty = 1; }

        drawRoomScene(f);
        audioFrame();
        if (dirty) {                          /* pantalla de abajo: se prepara ahora y se copia en el VBlank */
            roomPrint(opt, sel, msg);
            dirty = 0;
        }
        glFlush(2);
        swiWaitForVBlank();
        uiPresent();
    }
}

static void initEngine(void)
{
    srand(20261127);

    lcdMainOnTop();
    videoSetMode(MODE_0_3D);
    uiInit();                          /* pantalla inferior: texto y decorado */
    topInit();                         /* v67: texto de la pantalla de arriba (pausa) */

    glInit();
    initSky();
    initGroundTex();
    initPairs();                       /* tabla de los 21 largos */
    sfxInit();
    glEnable(GL_ANTIALIAS | GL_TEXTURE_2D | (OUTLINE_ON ? GL_OUTLINE : 0));
    glClearColor(14, 24, 31, 31);
    glClearPolyID(PID_NONE);                                /* v82: el fondo no hace contorno con el suelo */
    {                                                        /* v82: colores de los contornos (grupo = ID / 8) */
        static const u8 ec[8][3] = { { 6, 4, 3 }, { 18, 4, 10 }, { 3, 7, 18 }, { 17, 9, 1 }, { 13, 1, 1 }, { 11, 15, 1 }, { 10, 5, 15 }, { 12, 18, 16 } };
        int i;
        for (i = 0; i < 8; i++) glSetOutlineColor(i, RGB15(ec[i][0], ec[i][1], ec[i][2]));
    }
    glClearDepth(0x7FFF);
    glViewport(0, 0, 255, 191);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(65, 256.0 / 192.0, 0.4, 120);
    glMatrixMode(GL_MODELVIEW);

    initTerrain();
    initStorage();
    uiLoadTheme();
    audioInit();
    refreshSaveInfo();
}

/* v69: "comprar" en el menu del taller y en el de una parcela (con el boton tactil o con A) */
static void tallerPress(void)
{
    int res = pupBuy(pupOrder[tallerSel]);
    static const char *const msg[4] = { "Mejora lista!", "No te alcanza el dinero", "Ya esta al maximo", "Te faltan recursos" };
    noteText = msg[res];
    noteTimer = res ? 120 : 180;
    if (res == 0) SFX_BUY(); else SFX_ERROR();
    hudDirty = 1;
}
static void plotMenuPress(void)
{
    int isUp = (plotType[menuPlot] != PLOT_EMPTY);
    int act = isUp ? menuAct[menuSel] : 0;
    int res;
    if (isUp && act == ACT_DEMOLISH && !menuConfirm) {      /* demoler pide confirmar */
        menuConfirm = 1;
        noteText = plotType[menuPlot] == PLOT_SILO ? "Se pierde lo del silo. Otra vez" : "Otra vez para demoler";
        noteTimer = 150;
        hudDirty = 1;
        res = -1;
    } else {
        res = isUp ? tryUpgrade(menuPlot, act) : tryBuy(menuPlot, menuSel);
    }
    if (res == 0) SFX_BUY();
    else if (res > 0) SFX_ERROR();
    if (res == 0) {
        noteText = !isUp ? "Construccion lista!" : act == ACT_DEMOLISH ? "Parcela demolida" :
                   act == ACT_DELCROP ? "Cultivo quitado" : "Mejora lista!";
        noteTimer = 180;
        if (!isUp || act == ACT_DEMOLISH) menuPlot = -1;
        else if (act == ACT_DELCROP) menuConfirm = 0;
    } else if (res == 1) {
        noteText = "No te alcanza el dinero";
        noteTimer = 120;
    } else if (res == 2) {
        noteText = (isUp && act == ACT_DELCROP) ? "No hay nada sembrado" : "No se puede";
        noteTimer = 120;
    }
    hudDirty = 1;
}
/* v69: los menus de compra con botones, como la Slimepedia: Arriba/Abajo elige, A compra, B sale.
 * Devuelve 1 si un menu de compra esta abierto (entonces los botones no mueven ni la camara ni al jugador). */
static int buyMenuKeys(u32 down)
{
    ListMenu lm;
    int n, *sel;
    if (menuPlot < 0 && !tallerOpen) return 0;
    if (tallerOpen) { tallerMenuDef(&lm);  sel = &tallerSel; } else { plotMenuDef(&lm);  sel = &menuSel; }
    n = lm.count;
    if (down & KEY_B) {
        if (tallerOpen) tallerOpen = 0; else menuPlot = -1;
        hudDirty = 1;  SFX_BLIP();
        return 1;
    }
    if (n > 0 && (down & (KEY_DOWN | KEY_UP))) {
        *sel = (*sel + ((down & KEY_DOWN) ? 1 : n - 1)) % n;
        menuConfirm = 0;  hudDirty = 1;  SFX_BLIP();
    } else if (down & KEY_A) {
        if (tallerOpen) tallerPress(); else plotMenuPress();
    }
    return 1;
}

/* Una partida. Devuelve cuando pides "Volver al menu principal" en la casa. */
/* v81: revisa si ya hiciste lo que pide el paso del tutorial (se mira como esta el juego, no los botones) */
static int tutCheck(f32 px, f32 pz)
{
    int i;
    switch (tutStep) {
    case TUT_MOVE: {
        f32 dx = px - tutX0, dz = pz - tutZ0;
        return mulf32(dx, dx) + mulf32(dz, dz) > I2F(16);
    }
    case TUT_VAC:
        for (i = 0; i < NUM_SLOTS; i++) if (slots[i].count > 0 && IS_SLIME(slots[i].item)) return 1;
        return heldLargo >= 0;
    case TUT_PUT: case TUT_FEED:
        for (i = 0; i < MAX_SLIMES; i++) {
            Slime *s = &slimes[i];
            if (!s->active || corralOnlyAt(s->x, s->z) < 0) continue;
            if (tutStep == TUT_PUT || s->digest > 0 || s->owed > 0) return 1;
        }
        if (tutStep == TUT_FEED)                          /* ya solto el plort (o lo aspiraste antes de tiempo) */
            for (i = 0; i < NUM_SLOTS; i++) if (slots[i].count > 0 && IS_PLORT(slots[i].item)) return 1;
        return 0;
    case TUT_PLORT:
        for (i = 0; i < NUM_SLOTS; i++) if (slots[i].count > 0 && IS_PLORT(slots[i].item)) return 1;
        return tutSold;
    case TUT_MAP:
        return mapOpen || tutSold;
    case TUT_SELL:
        return tutSold;
    case TUT_TALLER:
        return tallerOpen;
    }
    return 0;
}
static void tutUpdate(f32 px, f32 pz)
{
    if (tutStep >= TUT_N && tutEndT == 0) {               /* terminado */
        if (tutShown) tutClear();
        return;
    }
    if (tutEndT > 0) {
        if (--tutEndT == 0) tutDirty = 1;
    } else if (tutOkT > 0) {
        if (--tutOkT == 0) {                              /* siguiente paso */
            tutStep++;
            tutX0 = px;  tutZ0 = pz;
            if (tutStep >= TUT_N) { tutEndT = TUT_END_FRAMES;  if (tutOn) SFX_BUY(); }
            tutDirty = 1;
        }
    } else if (tutStep == TUT_SELL && tutSold) {          /* vender: lo cuenta aunque no se vea */
        tutOkT = TUT_OK_FRAMES;  tutDirty = 1;  if (tutOn) SFX_BUY();
    } else if (tutStep != TUT_SELL && ((tick & 7) == 3 || tutStep == TUT_MAP || tutStep == TUT_TALLER) && tutCheck(px, pz)) {
        tutOkT = TUT_OK_FRAMES;  tutDirty = 1;  if (tutOn) SFX_BUY();
    }
    if (tutDirty) tutText2();
}

/* v82: estrellitas cuando un slime entra a un corral (la primera pasada solo aprende donde esta cada uno) */
static u8 corralWasIn[MAX_SLIMES];
static int corralFxPrimed = 0;
static void corralFx(void)
{
    int i;
    for (i = 0; i < MAX_SLIMES; i++) {
        Slime *s = &slimes[i];
        int in = s->active && i != heldLargo && corralOnlyAt(s->x, s->z) >= 0;
        if (in && !corralWasIn[i] && corralFxPrimed) {
            fxBurst(s->x, terrainY(s->x, s->z) + s->y + floattof32(0.6), s->z, 7, 31, 27, 6, 1, floattof32(0.075));
            if (abs(s->x - gpx) < I2F(20) && abs(s->z - gpz) < I2F(20))
                sfxAt(s->x, s->z, DutyCycle_25, 1200, 1800, 6, 50);
        }
        corralWasIn[i] = (u8)in;
    }
    corralFxPrimed = 1;
}

static int runGame(f32 px, f32 pz, int yaw)
{
    f32 py = terrainY(px, pz), pvy = 0;    /* altura absoluta de los pies y velocidad vertical */
    int grounded = 1;
    int pitch = ANG(10);                   /* pitch positivo = mirar hacia abajo */
    int spawnTimer = 120;
    int fireTimer = 0;
    int touchFrames = 0, touchFire = 0;
    int region = 1, lastRegion = -1;

    gpx = px;
    gpz = pz;
    zone = -1;
    nearHouse = 0;
    setBrightness(3, 0);
    memset(players, 0, sizeof(players));

    gpx = px;
    gpz = pz;
    cpuStartTiming(2);                     /* v80: reloj para el medidor de fps (timers 2 y 3) */
    fpsT0 = cpuGetTiming();
    lastFrameT = 0;                        /* v80: el primer cuadro da 1 paso */
    pace30 = 0;  paceSlow = paceWin = paceFast = 0;   /* v84 */
    tutX0 = px;  tutZ0 = pz;  tutDirty = 1;  /* v81 */
    memset(fxs, 0, sizeof fxs);  fxN = 0;  popT = 0;  popRow = -1;   /* v82 */
    corralFxPrimed = 0;

    while (1) {
        u32 held, down;
        int u, r, vac, turn;
        touchPosition touch;
        u32 frameT0 = cpuGetTiming(), drawT0, drawT1;
        int step, nSteps;

        /* v80: VELOCIDAD FIJA (pedido de Emi). Si el cuadro anterior tardo 2 pasadas de la pantalla
         * (30 fps), el juego da 2 pasos antes de dibujar: todo se mueve a su velocidad normal aunque
         * se vea a 30 fps, en vez de ir en camara lenta. Como mucho 2 pasos (con 3 o mas, si el paso
         * es lo que tarda, se haria cada vez mas lento). */
        /* v84: ya no se decide cuadro por cuadro (un pico suelto daba 2 pasos, el cuadro siguiente pesaba
         * el doble y se encadenaba: los brincos de 60 a 47). Ahora: modo 60 = 1 paso, modo 30 = 2 pasos. */
        nSteps = pace30 ? 2 : 1;
        lastFrameT = frameT0;
        fpsStepsSeen |= nSteps;

      for (step = 0; step < nSteps; step++) {
        scanKeys();
        held = keysHeld();
        down = keysDown();
        tick++;
        if ((held & KEY_L) && (down & KEY_SELECT)) {             /* v80: L + SELECT: medidor de fps */
            showFps ^= 1;  fpsTop();  down &= ~KEY_SELECT;
        }
        if (pediaOpen) {                                         /* v65: leyendo la Slimepedia te quedas quieto */
            pediaKeys(down & ~KEY_SELECT);
            held &= ~(KEY_Y | KEY_A | KEY_X | KEY_B | KEY_L | KEY_R | KEY_START | KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT);
        } else if (buyMenuKeys(down)) {                          /* v69: menus de compra con botones (la camara se queda quieta) */
            held &= ~(KEY_Y | KEY_A | KEY_X | KEY_B | KEY_L | KEY_R | KEY_START | KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT);
        }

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

        if (menuPlot >= 0 || tallerOpen) { u = 0; r = 0; vac = 0; }       /* con el menu abierto te quedas quieto */

        if (tester && money < TESTER_MONEY) { money = TESTER_MONEY;  hudDirty = 1; }   /* v51: modo tester */
        if (tester) {                                                         /* v56: y recursos para probar las mejoras */
            int k;
            pediaSeen[0] = 0xFFFFFFFFu;  pediaSeen[1] = (1u << (PEDIA_N - 32)) - 1;   /* v66: la Slimepedia completa */
            for (k = 0; k < NUM_RES; k++) if (resStore[k] < 99) { resStore[k] = 99;  hudDirty = 1; }
        }
        updateEnergy((menuPlot < 0 && !tallerOpen) && (held & KEY_START) != 0, (u != 0 || r != 0));
        {
            int wasGrounded = grounded;
            movePlayer(&px, &pz, &py, &pvy, &grounded, u, r, yaw, (menuPlot < 0 && !tallerOpen) && (held & KEY_L) != 0);
            if (wasGrounded && !grounded && pvy > 0) SFX_JUMP();          /* salto (no al caer de un borde) */
        }
        if (knockX || knockZ) {                                  /* v57: el empujon de una mordida */
            px += knockX;  pz += knockZ;
            clampWorld(&px, &pz);
            pushOutObstacles(&px, &pz, PLAYER_R, 0, OB_PLAYER);
            knockX = knockX * 3 / 4;  knockZ = knockZ * 3 / 4;
            if (abs(knockX) < 40 && abs(knockZ) < 40) knockX = knockZ = 0;
        }
        if (waterAt(px, pz) == W_SEA && py < WATER_Y - floattof32(0.45) &&
            terrainY(px, pz) < WATER_Y - SEA_DEEP) {             /* v78: solo te hundes donde ya es hondo */
            seaFall(&px, &pz, &py, &pvy, &yaw);
            hudDirty = 1;
        }
        if (hp <= 0) {                                           /* v57: sin vida te desmayas */
            faint(&px, &pz, &py, &pvy, &yaw, "Te desmayaste... perdiste la mochila");
            hudDirty = 1;
        }
        if (hurtFlash > 0) hurtFlash--;
        if (hurtCalm > 0) hurtCalm--;
        else if (hp < HP_MAX && (tick & 15) == 0) { hp++;  if ((hp & 3) == 0) hudDirty = 1; }   /* se recupera sola, despacio */
        if (gordoTeleport(&px, &pz, &py, &pvy)) { grounded = 1;  lastRegion = -1; }   /* v63 */
        gordoHint(px, pz);
        capsUpdate(px, pz);                                       /* v64 */
        if ((tick & 15) == 7) pediaScan(px, pz);                  /* v65 */
        lavaTouch(px, py, pz);
        gpx = px;
        gpz = pz;
        players[localPlayer].active = 1;  players[localPlayer].x = px;  players[localPlayer].y = py;
        players[localPlayer].z = pz;  players[localPlayer].yaw = yaw;  players[localPlayer].pitch = pitch;
        camFX = -sinLerp(yaw);
        camFZ = -cosLerp(yaw);

        /* ---- mapa: descubre lo de alrededor; si esta abierto, mueve la flechita ---- */
        {
            static int lastMapKey = -1;
            int key;
            mapYaw = yaw;
            if (mapUpdate(px, pz) && mapOpen) hudDirty = 1;
            key = (MAP_SX(px) << 16) | (MAP_SY(pz) << 4) | (((yaw + 0x800) >> 12) & 7);
            if (mapOpen && key != lastMapKey) hudDirty = 1;
            lastMapKey = key;
        }

        tutUpdate(px, pz);                                       /* v81: tutorial */
        fxUpdate();  popUpdate();                                /* v82: chispitas y "+$" */
        fxAmbient(px, py, pz);                                   /* v86: estelas, salpicadas, luciernagas... */
        if ((tick & 3) == 1) { if (tutStep <= TUT_FEED) corralFx(); else corralFxPrimed = 0; }   /* v84: estrellitas solo al meter el 1er slime (tutorial) */

        /* ---- cargar y descargar el mundo alrededor ---- */
        {
            int cx = px >> CHUNK_SHIFT;
            int cz = pz >> CHUNK_SHIFT;
            if (cx != chunkCX || cz != chunkCZ) {
                chunkCX = cx;
                chunkCZ = cz;
                rebuildChunks(cx, cz);
                paceSkip = 1;                  /* v86: este cuadro pesa el doble a proposito: no cuenta para bajar a 30 */
            }
        }

        region = inRanchM(px, pz, 0) ? 1 : 0;
        {
            int zn = zoneAt(F2I(px), F2I(pz));
            static int lastCaveIn = -1;
            if (zn != zone) { zone = zn; hudDirty = 1; }
            if (caveIn != lastCaveIn) { lastCaveIn = caveIn;  hudDirty = 1; }   /* v57 */
        }
        if (region != lastRegion) { lastRegion = region; hudDirty = 1; }

        /* ---- boton de parcela: SELECT abre y cierra el menu ---- */
        {
            int nmc = (menuPlot >= 0) ? -1 : machNear(px, pz);   /* v53: frente a una maquina, esa manda */
            int np = (menuPlot >= 0) ? menuPlot : (nmc >= 0 ? -1 : plotButtonNear(px, pz));
            if (nmc != nearMach) { nearMach = nmc; hudDirty = 1; }
            if (np != nearPlot) { nearPlot = np; hudDirty = 1; }
            {
                f32 hdx = px - HOUSE_X, hdz = pz - HOUSE_Z;
                int nh = (menuPlot < 0 && mulf32(hdx, hdx) + mulf32(hdz, hdz) < I2F((int)((HOUSE_R >> 12) + 3) * ((HOUSE_R >> 12) + 3)));
                if (nh != nearHouse) { nearHouse = nh; hudDirty = 1; }
            }
            {
                int ns = (menuPlot >= 0) ? -1 : siloNear(px, pz);
                if (ns != nearSilo) { nearSilo = ns; hudDirty = 1; }
            }
            {
                f32 mdx = px - MKT_X, mdz = pz - MKT_Z;
                int nm = (menuPlot < 0 && abs(mdx) < I2F(7) && abs(mdz) < I2F(7));
                if (nm != nearMarket) { nearMarket = nm; hudDirty = 1; }
                if (!nm && marketOpen) { marketOpen = 0; hudDirty = 1; }   /* al irte se cierran los precios */
            }
            {
                f32 tdx = px - (TALLER_X - floattof32(0.3)), tdz = pz - TALLER_Z;   /* v56: frente al taller */
                int nt = (menuPlot < 0 && abs(tdx) < floattof32(3.2) && tdz > -floattof32(4.5) && tdz < floattof32(1.5));
                if (nt != nearTaller) { nearTaller = nt; hudDirty = 1; }
                if (!nt && tallerOpen) { tallerOpen = 0; hudDirty = 1; }
            }
            {
                f32 sdx = px - CAN_SIGN_X, sdz = pz - CAN_SIGN_Z;
                f32 mdx = px - MIR_SIGN_X, mdz = pz - MIR_SIGN_Z;
                int ns = 0;
                if (menuPlot < 0 && !(expOpen & EXP_CANADA) && abs(sdx) < floattof32(3.5) && abs(sdz) < floattof32(3.5)) ns = 1;
                if (menuPlot < 0 && !(expOpen & EXP_MIRADOR) && abs(mdx) < floattof32(3.5) && abs(mdz) < floattof32(3.5)) ns = 2;   /* v72 */
                if (ns != nearSign) { nearSign = ns; signConfirm = 0; hudDirty = 1; }
            }
            {                                                         /* v72: arriba de El Mirador se ve todo el mapa */
                static int onLook = 0;
                int ol = (expOpen & EXP_MIRADOR) && lookoutAt(px, pz);
                if (ol && !onLook && mapRevealAll()) {
                    int zz;
                    pediaUnlock(PE_MIRADOR, 0);
                    for (zz = 0; zz < NUM_ZONES; zz++) if ((mapZones >> zz) & 1) pediaUnlock(pediaZoneEntry[zz], 0);   /* sin avisar una por una */
                    noteText = "Desde aqui ves todo el mapa!";  noteTimer = 300;  SFX_BUY();
                    hudDirty = 1;
                }
                onLook = ol;
            }
            if ((down & KEY_SELECT) && pediaOpen) {                   /* v65: cerrar la Slimepedia */
                pediaClose();
            } else if ((down & KEY_SELECT) && tallerOpen) {           /* v56: cerrar el taller */
                tallerOpen = 0;
                hudDirty = 1;
            } else if ((down & KEY_SELECT) && menuPlot < 0 && nearSilo >= 0) {
                siloSel = (siloSel + 1) % SILO_KINDS;
                hudDirty = 1;
            } else if (down & KEY_SELECT) {
                if (menuPlot >= 0) {
                    menuPlot = -1;
                    hudDirty = 1;
                } else if (marketOpen) {
                    marketOpen = 0;
                    hudDirty = 1;
                } else if (nearTaller) {                          /* v56: el menu de mejoras */
                    mapOpen = 0;  marketOpen = 0;
                    tallerOpen = 1;
                    noteTimer = 0;
                    SFX_BLIP();
                    hudDirty = 1;
                } else if (nearMach >= 0) {                       /* v53: el boton de la maquina */
                    machButton(nearMach);
                } else if (nearPlot >= 0) {
                    mapOpen = 0;
                    menuPlot = nearPlot;
                    menuSel = 0;
                    menuConfirm = 0;
                    if (plotType[nearPlot] != PLOT_EMPTY) buildMenu(nearPlot);
                    noteTimer = 0;
                    hudDirty = 1;
                } else if (nearSign) {                            /* comprar La Canada o El Mirador (pide confirmar) */
                    static char msg[32];
                    int pr = expPrice[nearSign];
                    if (!signConfirm) {
                        signConfirm = 1;
                        snprintf(msg, sizeof msg, "SELECT otra vez: pagar $%d", pr);
                        noteText = msg;  noteTimer = 240;  SFX_BLIP();
                    } else if (money >= pr) {
                        money -= pr;
                        expOpen |= expBit[nearSign];
                        pediaUnlock(nearSign == 2 ? PE_MIRADOR : PE_CANADA, 1);
                        noteText = expOpenMsg[nearSign];  noteTimer = 240;  SFX_BUY();
                        nearSign = 0;  signConfirm = 0;
                    } else {
                        signConfirm = 0;
                        snprintf(msg, sizeof msg, "Te faltan $%d", pr - money);
                        noteText = msg;  noteTimer = 180;  SFX_ERROR();
                    }
                    hudDirty = 1;
                } else if (nearMarket) {
                    marketOpen = 1;
                    mapOpen = 0;
                    SFX_BLIP();
                    hudDirty = 1;
                } else if (nearHouse) {
                    mapOpen = 0;
                    sndStopAll();
                    tutHide();  topPresent();                     /* v81: el cuadrito no se ve en el cuarto */
                    if (roomMenu() == ROOM_TITLE) return 0;      /* el cuarto: dormir, guardar o volver al menu */
                    tutDirty = 1;
                    hudDirty = 1;
                    lastRegion = -1;
                    touchFrames = 0;
                } else pediaOpenNow();                            /* v65: lejos de todo: la Slimepedia */
            }
        }

        /* ---- pantalla tactil: menu, elegir slot o disparar ---- */
        if (fireTimer > 0) fireTimer--;
        if (held & KEY_TOUCH) touchFrames++; else touchFrames = 0;
        if (touchFrames <= 1) touchFire = 0;              /* v58: un toque nuevo todavia no dispara */

        /* se ignora el primer cuadro del toque: suele traer una lectura imprecisa */
        if (touchFrames >= 2) {
            touchRead(&touch);
            if (touch.px != 0 || touch.py != 0) {
                if (pediaOpen) {                                      /* v65 */
                    pediaTouch(touch.px, touch.py, touchFrames == 2);
                } else if (!mapOpen && menuPlot < 0 && !tallerOpen && nearSilo < 0 && !marketOpen &&
                           touch.px >= PAUSE_X0 - 2 && touch.px < PAUSE_X1 + 2 && touch.py >= PAUSE_Y0 - 3 && touch.py < PAUSE_Y1 + 3) {   /* v67: pausa */
                    if (touchFrames == 2) {
                        if (pauseMenu(px, py, pz, yaw, pitch, region)) { setBrightness(3, 0);  tutHide();  topPresent();  return 0; }
                        touchFrames = 3;  lastRegion = -1;                 /* si sigues tocando, no se vuelve a abrir */
                    }
                } else if (tallerOpen) {                              /* v56: el menu del taller */
                    ListMenu lm;
                    int idx;
                    tallerMenuDef(&lm);
                    idx = lmHit(&lm, touch.py);
                    if (idx >= 0) {
                        if (idx != tallerSel) { tallerSel = idx; hudDirty = 1; SFX_BLIP(); }
                    } else if (idx == LM_BUTTON && touchFrames == 2) tallerPress();
                } else if (menuPlot >= 0) {
                    ListMenu lm;
                    int idx;
                    plotMenuDef(&lm);
                    idx = lmHit(&lm, touch.py);                      /* la plantilla sabe donde esta cada cosa */
                    if (idx >= 0) {
                        if (idx != menuSel) { menuSel = idx; menuConfirm = 0; hudDirty = 1; SFX_BLIP(); }
                    } else if (idx == LM_BUTTON && touchFrames == 2) plotMenuPress();
                } else if (mapOpen) {                                 /* con el mapa abierto solo sirve CERRAR */
                    if (touchFrames == 2 && touch.px >= MAPCLOSE_X0 && touch.px < MAPCLOSE_X1 &&
                        touch.py >= MAPCLOSE_Y0 && touch.py < MAPCLOSE_Y1) {
                        mapOpen = 0;  hudDirty = 1;  SFX_BLIP();
                    } else if (touchFrames == 2 && touch.px >= MAPCLOSE_X0 && touch.px < MAPCLOSE_X1 &&
                               touch.py >= MAPPEDIA_Y0 && touch.py < MAPPEDIA_Y1) {
                        pediaOpenNow();                               /* v65: al cerrarla vuelves al mapa */
                    }
                } else if (nearSilo < 0 && !marketOpen && touch.px >= MAPBTN_X0 && touch.px < MAPBTN_X1 &&
                           touch.py >= MAPBTN_Y0 && touch.py < MAPBTN_Y1) {
                    if (touchFrames == 2) { mapOpen = 1;  hudDirty = 1;  SFX_BLIP(); }
                } else {
                    int idx = slotAtY(touch.py);
                    if (idx >= 0) {
                        if (idx != selSlot) { selSlot = idx; hudDirty = 1; SFX_BLIP(); }
                    } else {
                        if (touchFrames == 2) touchFire = 1;          /* v58: solo dispara un toque que EMPEZO fuera de botones y menus */
                        if (touchFire && fireTimer == 0 && fireItem(px, py, pz, yaw, pitch)) { fireTimer = FIRE_COOLDOWN; SFX_FIRE(); }
                    }
                }
            }
        }

        /* ---- slimes, comida, plantas y aspiradora ---- */
        {
            int wasHeld = heldLargo, wasAbs = nozAbsorb;
            vacuum(px, py, pz, yaw, pitch, turn, vac);
            if (heldLargo >= 0 && wasHeld < 0) SFX_STICK();
            else if (nozAbsorb == ABSORB_FRAMES && wasAbs != ABSORB_FRAMES) SFX_ABSORB();
        }
        sndVacuum(vac && heldLargo < 0);
        updateSlimes();
        updateHadas();
        updateEating();
        updateAmalgams();                                        /* v57 */
        updateDayNight();
        updateItems();
        updateGordos();                                          /* v63 */
        updateWaterShots();                                      /* v57 */
        updateSilos();
        updateCorralUpgrades();
        updateCoops();
        {
            int wasAbs = nozAbsorb;
            siloExtract(vac && heldLargo < 0);
            machExtract(vac && heldLargo < 0);
            if (nozAbsorb == ABSORB_FRAMES && wasAbs != ABSORB_FRAMES) SFX_ABSORB();
        }
        updatePlants();
        updateNatural();                                         /* v68 */
        updateMarket();
        tallerIntake();                                          /* v56 */
        if (saleFlash == 20) SFX_SELL();
        despawnFar();

        if (nozAbsorb > 0) nozAbsorb--;
        if (nozFire > 0) nozFire--;
        updateShotFx();
        musicChoose(region ? MUS_RANCHO : (skyT >= 16 ? MUS_DIA : MUS_NOCHE));
        ambPick(px, pz);                                         /* v78 */
        audioFrame();

        /* slimes silvestres: aparecen lejos y desaparecen al alejarte */
        if (--spawnTimer <= 0) {
            spawnTimer = 90;
            if (countAlive() < MAX_SLIMES) spawnWild();
            if (countAlive() < MAX_SLIMES) spawnAgua();      /* v76 */
            spawnWildHen();
        }

        /* ---- precios y mensajes ---- */

        if (saleMsgTimer > 0 && --saleMsgTimer == 0) hudDirty = 1;
        if (noteTimer > 0 && --noteTimer == 0) hudDirty = 1;
        if (tick % 30 == 0) {                      /* contador de slimes con hambre: solo si cambia */
            static int lastHungry = -1;
            static int lastRanch = -1;
            int hc = countHungry(), nr = countRanch();
            if (hc != lastHungry) { lastHungry = hc; hudDirty = 1; }
            if (nr != lastRanch) { lastRanch = nr; hudDirty = 1; }
        }
      }                                                          /* v80: fin de los pasos */

        drawT0 = cpuGetTiming();                                 /* v80: medidor */
        if (shakeT > 0) {                                        /* v86: temblor de camara */
            int j = shakeT * 18;
            shakeT--;
            renderScene(px, py, pz, (yaw + ((tick & 1) ? j : -j)) & 0x7FFF, (pitch + ((tick & 2) ? j : -j)) & 0x7FFF, vac);
        } else
        renderScene(px, py, pz, yaw, pitch, vac);
        tutOverlay();                      /* v81 */
        drawT1 = cpuGetTiming();

        /* pantalla inferior: se prepara en la memoria ahora y se copia al empezar el VBlank (sin parpadeo) */
        fpsFrame(cpuGetTiming() - frameT0, drawT1 - drawT0);     /* v80 */
        if (hudDirty) {
            drawHud(region);
            hudDirty = 0;
        }

        pacingUpdate(cpuGetTiming() - frameT0, drawT1 - drawT0, nSteps);   /* v84: decidir 60 o 30 */
        glFlush(2);                        /* 2 = buffer W: mejor precision con distancias largas */
        swiWaitForVBlank();
        if (pace30 && cpuGetTiming() - frameT0 < VBL_TICKS * 3 / 2) swiWaitForVBlank();   /* v84: a 30 fps parejo: 2 pasadas por cuadro */
        uiPresent();
        topPresent();                      /* v80: el medidor de fps (si no cambio, no copia nada) */
    }

    return 0;
}

int main(void)
{
    initEngine();
    newGameWorld();
    while (1) {
        if (titleMenu() == TITLE_CONT) {
            applySaveBlob(&saveBlob);
            runGame(HOUSE_X, HOUSE_Z - I2F(9), 0);          /* empiezas frente a la casa, mirando al rancho */
        } else {
            newGameWorld();
            runGame(START_X, START_Z, 0);                   /* v82: en el patio, viendo hacia el rancho */
        }
        newGameWorld();                                    /* el fondo del menu: un rancho nuevo */
        refreshSaveInfo();
    }
    return 0;
}
