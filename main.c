/*
 * SLIME RANCH DS - prototipo 3D en PRIMERA PERSONA (etapas 1 a 4, version 3)
 *
 *  Etapa 1: terreno, camara, movimiento, salto
 *  Etapa 2: slimes que saltan, rebotan y se empujan entre ellos
 *  Etapa 3: aspiradora (cono de succion)
 *  Etapa 4: mochila tactil de 4 slots + disparar lo almacenado
 *
 * Controles:
 *   D-pad    mover (arriba/abajo = adelante/atras, izq/der = lado)
 *   Y / A    girar izquierda / derecha
 *   X / B    mirar arriba / abajo
 *   L        saltar
 *   R        aspirar (mantener)
 *   Pantalla tactil:
 *       tocar un slot            = elegirlo
 *       tocar fuera de los slots = disparar el slot elegido (mantener = rafaga)
 *   START    pasar al siguiente slot (alternativa a tocar)
 *
 * Pantalla superior: juego en 3D. Pantalla inferior: mochila.
 *
 * Requiere devkitPro + libnds (paquete nds-dev).
 */

#include <nds.h>
#include <stdio.h>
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
#define SH(c, p)      ((c) * (p) / 100)     /* oscurecer componente */

#define MAX_SLIMES    24
#define MAX_ALIVE     11                    /* limite de apariciones naturales */
#define NUM_TREES     18
#define NUM_SLOTS     4
#define STACK_MAX     20
#define NUM_TYPES     3

#define WORLD_LIM     I2F(22)
#define PLAYER_SPEED  floattof32(0.12)
#define PLAYER_R      floattof32(0.35)
#define SLIME_R       floattof32(0.45)
#define SLIME_H       floattof32(0.7)       /* alto para choques entre slimes */
#define TREE_R        floattof32(0.7)
#define EYE_H         floattof32(1.25)      /* altura de los ojos */

#define GRAVITY       floattof32(-0.02)
#define JUMP_VY       floattof32(0.23)      /* impulso del salto del jugador */
#define HOP_VY        floattof32(0.20)
#define HOP_SPEED     floattof32(0.07)

#define VAC_RANGE     I2F(5)
#define VAC_CONE      floattof32(0.6)       /* coseno del semi-angulo (~53 grados) */
#define VAC_PULL      floattof32(0.14)
#define VAC_CAPTURE   floattof32(1.5)       /* a esta distancia se captura */
#define BUMP_SPEED    floattof32(0.17)      /* rebote contra ti con la mochila llena */
#define BUMP_VY       floattof32(0.16)
#define BUMP_IGNORE   28                    /* cuadros que el slime ignora la aspiradora */

#define FIRE_SPEED    floattof32(0.38)      /* velocidad del disparo */
#define FIRE_LIFT     floattof32(0.04)      /* empujoncito extra hacia arriba */
#define FIRE_COOLDOWN 12                    /* cuadros entre disparos */

#define BOUNCE_MIN    floattof32(0.07)      /* por debajo de esto ya no rebota */
#define BOUNCE_DAMP   floattof32(0.5)       /* fraccion de velocidad vertical que conserva */
#define BOUNCE_HDAMP  floattof32(0.75)      /* fraccion de velocidad horizontal que conserva */
#define NUDGE_SPEED   floattof32(0.08)      /* empujon a un slime quieto */
#define NUDGE_VY      floattof32(0.12)

#define CAM_TURN      260
#define CAM_PITCH     140                   /* mirar arriba/abajo (antes 90) */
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
    f32 x, y, z;
    f32 vx, vy, vz;
    int heading;
    int timer;
    int sucked;
    int wob;
    int thrown;      /* disparado o rebotado: rebota al caer */
    int ignoreVac;   /* cuadros que ignora la aspiradora */
} Slime;

typedef struct {
    int type;
    int count;
} Slot;

static Slime slimes[MAX_SLIMES];
static Slot  slots[NUM_SLOTS];
static f32   treeX[NUM_TREES], treeZ[NUM_TREES];
static int   tick = 0;
static int   hudDirty = 1;
static int   selSlot = 0;

static const char *slimeName[NUM_TYPES] = { "Rosa", "Azul", "Naranja" };
static const int slimeCol[NUM_TYPES][3] = {
    { 31, 12, 20 },
    {  9, 17, 31 },
    { 31, 21,  5 }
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
/* Utilidades                                                          */
/* ------------------------------------------------------------------ */

static void pushOutTrees(f32 *x, f32 *z, f32 radius)
{
    int i;
    for (i = 0; i < NUM_TREES; i++) {
        f32 dx = *x - treeX[i];
        f32 dz = *z - treeZ[i];
        f32 d2 = mulf32(dx, dx) + mulf32(dz, dz);
        f32 minD = TREE_R + radius;
        if (d2 > 0 && d2 < mulf32(minD, minD)) {
            f32 d = sqrtf32(d2);
            if (d > 0) {
                *x = treeX[i] + mulf32(divf32(dx, d), minD);
                *z = treeZ[i] + mulf32(divf32(dz, d), minD);
            }
        }
    }
}

static void clampWorld(f32 *x, f32 *z)
{
    if (*x >  WORLD_LIM) *x =  WORLD_LIM;
    if (*x < -WORLD_LIM) *x = -WORLD_LIM;
    if (*z >  WORLD_LIM) *z =  WORLD_LIM;
    if (*z < -WORLD_LIM) *z = -WORLD_LIM;
}

static void initTrees(void)
{
    int i = 0;
    while (i < NUM_TREES) {
        int x = (rand() % 41) - 20;
        int z = (rand() % 41) - 20;
        if (x * x + z * z < 36) continue;   /* despejar la zona de inicio */
        treeX[i] = I2F(x);
        treeZ[i] = I2F(z);
        i++;
    }
}

/* Salto del jugador: py = altura sobre el suelo, pvy = velocidad vertical */
static void stepJump(f32 *py, f32 *pvy, int wantJump)
{
    if (wantJump && *py == 0 && *pvy == 0) *pvy = JUMP_VY;
    if (*py > 0 || *pvy != 0) {
        *pvy += GRAVITY;
        *py  += *pvy;
        if (*py <= 0) { *py = 0; *pvy = 0; }
    }
}

/* ------------------------------------------------------------------ */
/* Mochila                                                             */
/* ------------------------------------------------------------------ */

/* Slot donde cabe un slime de este tipo, o -1 si la mochila no tiene lugar */
static int findSlot(int type)
{
    int i;
    for (i = 0; i < NUM_SLOTS; i++)
        if (slots[i].count > 0 && slots[i].type == type && slots[i].count < STACK_MAX)
            return i;
    for (i = 0; i < NUM_SLOTS; i++)
        if (slots[i].count == 0)
            return i;
    return -1;
}

/* Que slot esta bajo un toque en la coordenada y (o -1 si ninguno) */
static int slotAtY(int y)
{
    if (y < TOUCH_Y0 || y >= TOUCH_Y0 + TOUCH_H * NUM_SLOTS) return -1;
    return (y - TOUCH_Y0) / TOUCH_H;
}

static void drawHud(void)
{
    int i, row;
    consoleClear();
    iprintf("\x1b[1;4HSLIME RANCH DS");
    iprintf("\x1b[2;4H(prototipo etapas 1-4)");
    iprintf("\x1b[4;2HMochila (toca un slot):");
    for (i = 0; i < NUM_SLOTS; i++) {
        row = 6 + i * 2;
        if (slots[i].count > 0)
            iprintf("\x1b[%d;1H%c[%d] %-8s %2d/%d", row, (i == selSlot) ? '>' : ' ',
                    i + 1, slimeName[slots[i].type], slots[i].count, STACK_MAX);
        else
            iprintf("\x1b[%d;1H%c[%d] ----", row, (i == selSlot) ? '>' : ' ', i + 1);
    }
    iprintf("\x1b[14;1H%s", BOX_LINE);
    iprintf("\x1b[15;1H%s", BOX_TEXT);
    iprintf("\x1b[16;1H%s", BOX_LINE);
    iprintf("\x1b[18;2HD-pad: mover   L: saltar");
    iprintf("\x1b[19;2HY/A: girar   X/B: mirar");
    iprintf("\x1b[20;2HR: aspirar");
    iprintf("\x1b[21;2HSTART: siguiente slot");
}

/* ------------------------------------------------------------------ */
/* Slimes                                                              */
/* ------------------------------------------------------------------ */

static void spawnSlime(Slime *s, f32 avoidX, f32 avoidZ)
{
    int tries;
    s->active = 1;
    s->type = rand() % NUM_TYPES;
    for (tries = 0; tries < 10; tries++) {
        f32 dx, dz;
        s->x = I2F((rand() % 41) - 20) + (rand() & 0xFFF);
        s->z = I2F((rand() % 41) - 20) + (rand() & 0xFFF);
        dx = s->x - avoidX;
        dz = s->z - avoidZ;
        if (mulf32(dx, dx) + mulf32(dz, dz) > I2F(36)) break;
    }
    s->y = 0;
    s->vx = s->vy = s->vz = 0;
    s->heading = rand() & 0x7FFF;
    s->timer = 30 + rand() % 90;
    s->sucked = 0;
    s->wob = rand() & 0x7FFF;
    s->thrown = 0;
    s->ignoreVac = 0;
}

/* Los slimes que se tocan se separan; si uno viene volando, empuja al otro */
static void collideSlimes(void)
{
    int i, j;
    const f32 minD = SLIME_R * 2;

    for (i = 0; i < MAX_SLIMES - 1; i++) {
        Slime *a = &slimes[i];
        if (!a->active || a->sucked) continue;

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

        if (s->y > 0 || s->vy != 0) {
            /* en el aire */
            s->vy += GRAVITY;
            s->y  += s->vy;
            s->x  += s->vx;
            s->z  += s->vz;
            if (s->y <= 0) {
                s->y = 0;
                if (s->thrown && s->vy < -BOUNCE_MIN) {
                    /* rebote: conserva parte de la velocidad */
                    s->vy = mulf32(-s->vy, BOUNCE_DAMP);
                    s->vx = mulf32(s->vx, BOUNCE_HDAMP);
                    s->vz = mulf32(s->vz, BOUNCE_HDAMP);
                } else {
                    s->vy = 0;
                    s->vx = s->vz = 0;
                    s->thrown = 0;
                    s->timer = 40 + rand() % 120;
                }
            }
        } else if (!s->sucked) {
            /* en el suelo: esperar y saltar */
            if (--s->timer <= 0) {
                s->heading = (s->heading + (rand() % 16384) - 8192) & 0x7FFF;
                s->vx = mulf32(sinLerp(s->heading), HOP_SPEED);
                s->vz = mulf32(cosLerp(s->heading), HOP_SPEED);
                s->vy = HOP_VY;
            }
        }
    }

    collideSlimes();

    for (i = 0; i < MAX_SLIMES; i++) {
        Slime *s = &slimes[i];
        if (!s->active) continue;

        /* limites y arboles */
        if (s->x >  WORLD_LIM || s->x < -WORLD_LIM ||
            s->z >  WORLD_LIM || s->z < -WORLD_LIM) {
            clampWorld(&s->x, &s->z);
            s->heading = (s->heading + ANG(180)) & 0x7FFF;
        }
        pushOutTrees(&s->x, &s->z, SLIME_R);
    }
}

/* ------------------------------------------------------------------ */
/* Aspiradora y disparo                                                */
/* ------------------------------------------------------------------ */

static void vacuum(f32 px, f32 pz, int face)
{
    int i;
    f32 fx = -sinLerp(face);
    f32 fz = -cosLerp(face);

    for (i = 0; i < MAX_SLIMES; i++) {
        Slime *s = &slimes[i];
        f32 dx, dz, d2, d;
        int slot;

        if (!s->active || s->ignoreVac > 0) continue;

        dx = s->x - px;
        dz = s->z - pz;
        d2 = mulf32(dx, dx) + mulf32(dz, dz);
        if (d2 > mulf32(VAC_RANGE, VAC_RANGE) || d2 <= 0) continue;

        d = sqrtf32(d2);
        if (d >= VAC_CAPTURE &&
            mulf32(dx, fx) + mulf32(dz, fz) <= mulf32(d, VAC_CONE))
            continue;                    /* fuera del cono */

        if (d < VAC_CAPTURE) {
            slot = findSlot(s->type);    /* -1 = mochila llena para este tipo */
            if (slot >= 0) {
                /* cabe: se guarda en la mochila */
                if (slots[slot].count == 0) slots[slot].type = s->type;
                slots[slot].count++;
                s->active = 0;
                hudDirty = 1;
            } else if (d > 0) {
                /* no cabe: choca contigo y sale rebotando */
                s->vx = mulf32(divf32(dx, d), BUMP_SPEED);
                s->vz = mulf32(divf32(dz, d), BUMP_SPEED);
                s->vy = BUMP_VY;
                s->thrown = 1;
                s->sucked = 0;
                s->ignoreVac = BUMP_IGNORE;
            }
            continue;
        }

        /* jalar hacia el jugador */
        s->x -= mulf32(divf32(dx, d), VAC_PULL);
        s->z -= mulf32(divf32(dz, d), VAC_PULL);
        s->y += (floattof32(0.7) - s->y) >> 3;
        s->vx = s->vy = s->vz = 0;
        s->thrown = 0;
        s->sucked = 1;
    }
}

/*
 * Dispara un slime del slot elegido hacia donde apuntas (yaw = giro,
 * pitch = inclinacion; pitch positivo = mirando hacia abajo).
 * py = altura del jugador sobre el suelo. Devuelve 1 si disparo.
 */
static int fireSlime(f32 px, f32 py, f32 pz, int yaw, int pitch)
{
    int i;
    Slot *sl = &slots[selSlot];
    f32 horiz = mulf32(FIRE_SPEED, cosLerp(pitch));

    if (sl->count <= 0) return 0;

    for (i = 0; i < MAX_SLIMES; i++) {
        Slime *s = &slimes[i];
        if (s->active) continue;

        s->active  = 1;
        s->type    = sl->type;
        s->heading = yaw & 0x7FFF;
        s->x  = px - mulf32(sinLerp(yaw), floattof32(0.6));
        s->z  = pz - mulf32(cosLerp(yaw), floattof32(0.6));
        s->y  = py + floattof32(1.0);
        s->vx = mulf32(-sinLerp(yaw), horiz);
        s->vz = mulf32(-cosLerp(yaw), horiz);
        s->vy = mulf32(-sinLerp(pitch), FIRE_SPEED) + FIRE_LIFT;
        s->timer  = 60;
        s->sucked = 0;
        s->wob    = rand() & 0x7FFF;
        s->thrown = 1;
        s->ignoreVac = 0;

        sl->count--;
        hudDirty = 1;
        return 1;
    }
    return 0;                            /* no hay espacio para otro slime */
}

/* ------------------------------------------------------------------ */
/* Dibujo                                                              */
/* ------------------------------------------------------------------ */

static void drawBox(v16 hx, v16 h, v16 hz, int r, int g, int b)
{
    glBegin(GL_QUADS);
    glColor(RGB15(r, g, b));                              /* arriba */
    glVertex3v16(-hx, h, -hz); glVertex3v16(hx, h, -hz);
    glVertex3v16(hx, h, hz);   glVertex3v16(-hx, h, hz);

    glColor(RGB15(SH(r, 85), SH(g, 85), SH(b, 85)));      /* frente y atras */
    glVertex3v16(-hx, 0, hz);  glVertex3v16(hx, 0, hz);
    glVertex3v16(hx, h, hz);   glVertex3v16(-hx, h, hz);
    glVertex3v16(-hx, 0, -hz); glVertex3v16(hx, 0, -hz);
    glVertex3v16(hx, h, -hz);  glVertex3v16(-hx, h, -hz);

    glColor(RGB15(SH(r, 68), SH(g, 68), SH(b, 68)));      /* lados */
    glVertex3v16(hx, 0, -hz);  glVertex3v16(hx, 0, hz);
    glVertex3v16(hx, h, hz);   glVertex3v16(hx, h, -hz);
    glVertex3v16(-hx, 0, -hz); glVertex3v16(-hx, 0, hz);
    glVertex3v16(-hx, h, hz);  glVertex3v16(-hx, h, -hz);
    glEnd();
}

static void drawPyramid(v16 hw, v16 y0, v16 y1, int r, int g, int b)
{
    glBegin(GL_TRIANGLES);
    glColor(RGB15(r, g, b));
    glVertex3v16(-hw, y0, hw);  glVertex3v16(hw, y0, hw);   glVertex3v16(0, y1, 0);
    glVertex3v16(-hw, y0, -hw); glVertex3v16(hw, y0, -hw);  glVertex3v16(0, y1, 0);
    glColor(RGB15(SH(r, 75), SH(g, 75), SH(b, 75)));
    glVertex3v16(hw, y0, -hw);  glVertex3v16(hw, y0, hw);   glVertex3v16(0, y1, 0);
    glVertex3v16(-hw, y0, -hw); glVertex3v16(-hw, y0, hw);  glVertex3v16(0, y1, 0);
    glEnd();
}

static void drawTree(f32 x, f32 z)
{
    glPushMatrix();
    glTranslatef32(x, 0, z);
    drawBox(floattov16(0.22), floattov16(1.1), floattov16(0.22), 17, 10, 4);
    drawPyramid(floattov16(1.0),  floattov16(0.9), floattov16(2.4), 6, 20, 6);
    drawPyramid(floattov16(0.75), floattov16(1.9), floattov16(3.1), 8, 24, 8);
    glPopMatrix(1);
}

static void drawShadow(f32 x, f32 z, v16 s)
{
    glPushMatrix();
    glTranslatef32(x, floattof32(0.06), z);
    glColor(RGB15(4, 11, 4));
    glBegin(GL_QUADS);
    glVertex3v16(-s, 0, -s); glVertex3v16(s, 0, -s);
    glVertex3v16(s, 0, s);   glVertex3v16(-s, 0, s);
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
    glColor(RGB15(SH(r, 80), SH(g, 80), SH(b, 80)));
    for (i = 0; i < 6; i++) {
        j = (i + 1) % 6;
        glVertex3v16(HX[i], 0, HZ[i]);
        glVertex3v16(HX[j], 0, HZ[j]);
        glVertex3v16((HX[j] * 3) / 4, y1, (HZ[j] * 3) / 4);
        glVertex3v16((HX[i] * 3) / 4, y1, (HZ[i] * 3) / 4);
    }
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor(RGB15(r, g, b));
    for (i = 0; i < 6; i++) {
        j = (i + 1) % 6;
        glVertex3v16((HX[i] * 3) / 4, y1, (HZ[i] * 3) / 4);
        glVertex3v16((HX[j] * 3) / 4, y1, (HZ[j] * 3) / 4);
        glVertex3v16(0, yt, 0);
    }
    glEnd();

    glBegin(GL_QUADS);
    glColor(RGB15(2, 2, 3));
    drawEye(floattov16(-0.28));
    drawEye(floattov16(0.28));
    glEnd();
}

static void drawSlime(const Slime *s)
{
    f32 base = floattof32(0.75);
    f32 sx, sy;
    v16 sh;
    f32 shr;

    if (s->sucked) {
        sy = mulf32(base, 5300);
        sx = mulf32(base, 3600);
    } else if (s->y > 0) {
        f32 a = abs(s->vy);
        sy = mulf32(base, 4096 + a);
        sx = mulf32(base, 4096 - (a >> 1));
    } else {
        int w = sinLerp((tick * 500 + s->wob) & 0x7FFF);
        sy = mulf32(base, 4096 + (w >> 4));
        sx = mulf32(base, 4096 - (w >> 5));
    }

    shr = floattof32(0.8) - (s->y >> 2);
    if (shr < 800) shr = 800;
    sh = (v16)shr;
    drawShadow(s->x, s->z, sh);

    glPushMatrix();
    glTranslatef32(s->x, s->y, s->z);
    glRotateYi(s->heading & 0x7FFF);
    glScalef32(sx, sy, sx);
    drawSlimeBody(slimeCol[s->type][0], slimeCol[s->type][1], slimeCol[s->type][2]);
    glPopMatrix(1);
}

static void drawGround(void)
{
    int gx, gz;
    for (gz = -6; gz < 6; gz++) {
        for (gx = -6; gx < 6; gx++) {
            const v16 s = floattov16(2.0);
            glPushMatrix();
            glTranslatef32(I2F(gx * 4 + 2), 0, I2F(gz * 4 + 2));
            if ((gx + gz) & 1) glColor(RGB15(8, 20, 8));
            else               glColor(RGB15(10, 24, 10));
            glBegin(GL_QUADS);
            glVertex3v16(-s, 0, -s); glVertex3v16(s, 0, -s);
            glVertex3v16(s, 0, s);   glVertex3v16(-s, 0, s);
            glEnd();
            glPopMatrix(1);
        }
    }
}

/* Aspiradora que se ve en la esquina inferior derecha (en espacio de camara) */
static void drawViewmodel(int vac)
{
    int bob = vac ? (sinLerp((tick * 2600) & 0x7FFF) >> 6) : 0;

    glPushMatrix();
    glTranslatef32(floattof32(0.42), floattof32(-0.45) + bob, floattof32(-1.0));
    glRotateYi(ANG(6));

    /* cuerpo */
    drawBox(floattov16(0.07), floattov16(0.08), floattov16(0.45), 10, 11, 13);

    /* boquilla: se ilumina al aspirar */
    glPushMatrix();
    glTranslatef32(0, floattof32(-0.01), floattof32(-0.45));
    if (vac) drawBox(floattov16(0.10), floattov16(0.10), floattov16(0.06), 10, 26, 31);
    else     drawBox(floattov16(0.10), floattov16(0.10), floattov16(0.06), 6, 10, 18);
    glPopMatrix(1);

    glPopMatrix(1);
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
/* Movimiento relativo a la camara                                     */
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
    f32 px = 0, pz = 0;
    f32 py = 0, pvy = 0;                   /* altura y velocidad vertical (salto) */
    int yaw = 0, pitch = ANG(10);          /* pitch positivo = mirar hacia abajo */
    int spawnTimer = 240;
    int fireTimer = 0;
    int touchFrames = 0;
    int i;

    srand(20261126);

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
    gluPerspective(65, 256.0 / 192.0, 0.3, 60);
    glMatrixMode(GL_MODELVIEW);

    initTrees();
    for (i = 0; i < NUM_SLOTS; i++) { slots[i].type = 0; slots[i].count = 0; }
    for (i = 0; i < MAX_SLIMES; i++) slimes[i].active = 0;
    for (i = 0; i < 10; i++) spawnSlime(&slimes[i], px, pz);

    while (1) {
        u32 held, down;
        int u, r, vac;
        touchPosition touch;

        scanKeys();
        held = keysHeld();
        down = keysDown();
        tick++;

        /* ---- camara ---- */
        if (held & KEY_Y) yaw += CAM_TURN;
        if (held & KEY_A) yaw -= CAM_TURN;
        yaw &= 0x7FFF;
        if (held & KEY_X) pitch -= CAM_PITCH;      /* mirar arriba */
        if (held & KEY_B) pitch += CAM_PITCH;      /* mirar abajo */
        if (pitch >  PITCH_LIM) pitch =  PITCH_LIM;
        if (pitch < -PITCH_LIM) pitch = -PITCH_LIM;

        /* ---- jugador ---- */
        u = ((held & KEY_UP) ? 1 : 0)    - ((held & KEY_DOWN) ? 1 : 0);
        r = ((held & KEY_RIGHT) ? 1 : 0) - ((held & KEY_LEFT) ? 1 : 0);
        vac = (held & KEY_R) != 0;

        if (u || r) {
            int mang = (yaw + moveOffset(u, r)) & 0x7FFF;
            px += mulf32(-sinLerp(mang), PLAYER_SPEED);
            pz += mulf32(-cosLerp(mang), PLAYER_SPEED);
        }
        clampWorld(&px, &pz);
        pushOutTrees(&px, &pz, PLAYER_R);
        stepJump(&py, &pvy, (held & KEY_L) != 0);

        /* ---- pantalla tactil: elegir slot o disparar ---- */
        if (fireTimer > 0) fireTimer--;
        if (held & KEY_TOUCH) touchFrames++; else touchFrames = 0;

        /* se ignora el primer cuadro del toque: suele traer una lectura imprecisa */
        if (touchFrames >= 2) {
            touchRead(&touch);
            if (touch.px != 0 || touch.py != 0) {
                int idx = slotAtY(touch.py);
                if (idx >= 0) {
                    if (idx != selSlot) { selSlot = idx; hudDirty = 1; }
                } else if (fireTimer == 0) {
                    if (fireSlime(px, py, pz, yaw, pitch)) fireTimer = FIRE_COOLDOWN;
                }
            }
        }
        if (down & KEY_START) {
            selSlot = (selSlot + 1) % NUM_SLOTS;
            hudDirty = 1;
        }

        /* ---- slimes y aspiradora ---- */
        for (i = 0; i < MAX_SLIMES; i++) slimes[i].sucked = 0;
        if (vac) vacuum(px, pz, yaw);
        updateSlimes();

        if (--spawnTimer <= 0) {
            spawnTimer = 240;
            if (countAlive() < MAX_ALIVE) {
                for (i = 0; i < MAX_SLIMES; i++) {
                    if (!slimes[i].active) {
                        spawnSlime(&slimes[i], px, pz);
                        break;
                    }
                }
            }
        }

        /* ---- pantalla inferior ---- */
        if (hudDirty) {
            drawHud();
            hudDirty = 0;
        }

        /* ---- render 3D (primera persona) ---- */
        glPolyFmt(POLY_ALPHA(31) | POLY_CULL_NONE | POLY_ID(1));
        glLoadIdentity();
        glRotateXi(pitch & 0x7FFF);
        glRotateYi((-yaw) & 0x7FFF);
        glTranslatef32(-px, -(EYE_H + py), -pz);

        drawGround();
        for (i = 0; i < NUM_TREES; i++) drawTree(treeX[i], treeZ[i]);
        for (i = 0; i < MAX_SLIMES; i++) if (slimes[i].active) drawSlime(&slimes[i]);

        /* aspiradora y mira: se dibujan pegadas a la camara */
        glLoadIdentity();
        drawViewmodel(vac);
        drawCrosshair();

        glFlush(0);
        swiWaitForVBlank();
    }

    return 0;
}
