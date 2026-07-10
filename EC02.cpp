
#include <cstdlib>
#include <cmath>
#include <iostream>
#include <GL/glut.h>

// Valor de PI propio para no depender de M_PI (no siempre definido segun el compilador)
const float PI = 3.14159265f;

// Vista activa por defecto: isometrica
int vista = 4;

// ============================================================================
// TRANSFORMACIONES INTERACTIVAS (rotacion y escala del modelo completo)
// ============================================================================
float rotacionX = 0.0f;   // Angulo de rotacion actual sobre el eje X (grados)
float rotacionY = 0.0f;   // Angulo de rotacion actual sobre el eje Y (grados)
float escalaModelo = 1.0f; // Factor de escala actual del modelo

const float ESCALA_MINIMA = 0.4f;
const float ESCALA_MAXIMA = 2.5f;
const float PASO_ROTACION = 5.0f;   // Grados que gira el modelo por pulsacion
const float PASO_ESCALA   = 0.05f;  // Incremento de escala por pulsacion

// Punto pivote (centro aproximado del modelo) alrededor del cual se rota y escala.
// Coincide con el punto que observan las camaras (ver gluLookAt en vistaX()),
// de modo que rotar/escalar no desplaza visualmente el modelo del centro de la escena.
const float pivoteX = 22.0f;
const float pivoteY = 18.0f;
const float pivoteZ = 22.0f;

// ============================================================================
// MEDIDAS GENERALES DEL MODELO
// ============================================================================

// Bloque rampa grande
const float anchoRampa = 11.5f;
const float alturaMayorRampa = 37.0f;
const float alturaMenorRampa = 15.0f;
const float profundidadRampa = 30.0f;

// Bloque rampa hueco
const float anchoRampaHueco= 17.0f;
const float alturaMenorRampaHueco = 30.4f;
const float alturaMayorRampaHueco = 37.0f;
const float profundidadRampaHueco = 9.0f;

// Bloque rectangular grande
const float anchoBloqueGrande = 8.0f;
const float altoBloqueGrande = 37.0f;
const float profundidadBloqueGrande = 15.0f;

// Bloque rectangular pequeno
const float anchoBloquePequeno = 8.0f;
const float altoBloquePequeno = 20.0f;
const float profundidadBloquePequeno = 15.0f;

// Separacion entre los bloques
const float anchoSeparacion = 8.0f;

// ============================================================================
// PROTOTIPOS DE CAMARA
// ============================================================================

void vistaFrontal()
{
    gluLookAt(
        20,18,120,
        22,18,22,
        0,1,0
    );
}

void vistaLateral()
{
    gluLookAt(
        120,18,22,
        22,18,22,
        0,1,0
    );
}

void vistaSuperior()
{
    gluLookAt(
        22,120,22,
        22,0,22,
        0,0,-1
    );
}

void vistaIsometrica()
{
    gluLookAt(
        90,80,100,
        22,18,22,
        0,1,0
    );
}

void init() {
    glClearColor(0.95,0.95,0.95,1); // Fondo claro

    glEnable(GL_DEPTH_TEST);

    glEnable(GL_POINT_SMOOTH);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(45.0, 1.0, 1.0, 500.0);
}

void dibujarEjes() {

    glBegin(GL_LINES);

    // Eje X
    glColor3f(1,0,0); // Color rojo
    glVertex3f(0,0,0);
    glVertex3f(60,0,0);

    // Eje Y
    glColor3f(0,1,0); // Color verde
    glVertex3f(0,0,0);
    glVertex3f(0,60,0);

    // Eje Z
    glColor3f(0,0,1); // Color azul
    glVertex3f(0,0,0);
    glVertex3f(0,0,60);

    glEnd();
}

void dibujarPrisma(float ancho, float alto, float profundidad) {
    glBegin(GL_QUADS);

    // Cara frontal
    glColor3f(0.25f, 0.60f, 0.90f);
    glVertex3f(0,0,0);
    glVertex3f(ancho,0,0);
    glVertex3f(ancho,alto,0);
    glVertex3f(0,alto,0);

    // Cara trasera
    glColor3f(0.18f, 0.45f, 0.75f);
    glVertex3f(0,0,profundidad);
    glVertex3f(ancho,0,profundidad);
    glVertex3f(ancho,alto,profundidad);
    glVertex3f(0,alto,profundidad);

    // Cara superior
    glColor3f(0.35f,0.70f,1.0f);
    glVertex3f(0,alto,0);
    glVertex3f(ancho,alto,0);
    glVertex3f(ancho,alto,profundidad);
    glVertex3f(0,alto,profundidad);

    // Cara inferior
    glColor3f(0.12f,0.35f,0.60f);
    glVertex3f(0,0,0);
    glVertex3f(ancho,0,0);
    glVertex3f(ancho,0,profundidad);
    glVertex3f(0,0,profundidad);

    // Cara izquierda
    glColor3f(0.18f,0.45f,0.75f);
    glVertex3f(0,0,0);
    glVertex3f(0,alto,0);
    glVertex3f(0,alto,profundidad);
    glVertex3f(0,0,profundidad);

    // Cara derecha
    glColor3f(0.15f,0.40f,0.68f);
    glVertex3f(ancho,0,0);
    glVertex3f(ancho,alto,0);
    glVertex3f(ancho,alto,profundidad);
    glVertex3f(ancho,0,profundidad);

    glEnd();

    glColor3f(1,1,1);
}

void dibujarRampa(float ancho, float altoAtras, float altoFrente, float profundidad)
{
    glBegin(GL_QUADS);

    // Lado izquierdo
    glColor3f(0.85f,0.40f,0.08f);
    glVertex3f(0,0,0);
    glVertex3f(0,altoAtras,0);
    glVertex3f(0,altoFrente,profundidad);
    glVertex3f(0,0,profundidad);

    // Lado derecho
    glColor3f(0.95f,0.50f,0.12f);
    glVertex3f(ancho,0,0);
    glVertex3f(ancho,0,profundidad);
    glVertex3f(ancho,altoFrente,profundidad);
    glVertex3f(ancho,altoAtras,0);

    // Cara trasera
    glColor3f(0.75f,0.30f,0.05f);
    glVertex3f(0,0,0);
    glVertex3f(ancho,0,0);
    glVertex3f(ancho,altoAtras,0);
    glVertex3f(0,altoAtras,0);

    // Cara frontal
    glColor3f(0.88f,0.45f,0.10f);
    glVertex3f(0,0,profundidad);
    glVertex3f(0,altoFrente,profundidad);
    glVertex3f(ancho,altoFrente,profundidad);
    glVertex3f(ancho,0,profundidad);

    // Cara superior inclinada
    glColor3f(1.0f,0.65f,0.25f);
    glVertex3f(0,altoAtras,0);
    glVertex3f(ancho,altoAtras,0);
    glVertex3f(ancho,altoFrente,profundidad);
    glVertex3f(0,altoFrente,profundidad);

    // Base
    glColor3f(0.80f,0.35f,0.05f);
    glVertex3f(0,0,0);
    glVertex3f(ancho,0,0);
    glVertex3f(ancho,0,profundidad);
    glVertex3f(0,0,profundidad);

    glEnd();

    glColor3f(1,1,1);
}

void dibujarBasePoligonal(float centroX, float centroZ, float altura, float radio, int lados)
{
    glColor3f(0.55f, 0.55f, 0.58f);

    glBegin(GL_POLYGON);
    for (int i = 0; i < lados; i++)
    {
        float angulo = i * (2.0f * PI / lados);
        float x = centroX + radio * cosf(angulo);
        float z = centroZ + radio * sinf(angulo);
        glVertex3f(x, altura, z);
    }
    glEnd();

    glColor3f(1,1,1);
}


void dibujarPuntosDecorativos(float centroX, float centroZ, float altura, float radio, int cantidad)
{
    glPointSize(6.0f);
    glColor3f(1.0f, 0.85f, 0.30f);

    glBegin(GL_POINTS);
    for (int i = 0; i < cantidad; i++)
    {
        float angulo = i * (2.0f * PI / cantidad);
        float x = centroX + radio * cosf(angulo);
        float z = centroZ + radio * sinf(angulo);
        glVertex3f(x, altura, z);
    }
    glEnd();

    glColor3f(1,1,1);
    glPointSize(1.0f);
}

void dibujarModelo() {

    // BLOQUES RAMPA

    // Rampa izquierda
    glPushMatrix();
    glTranslatef(0,0,0);
    dibujarRampa(anchoRampa, alturaMenorRampa, alturaMayorRampa, profundidadRampa);
    glPopMatrix();

    // Rampa derecha
    glPushMatrix();
    glTranslatef(anchoRampa + anchoRampaHueco,0,0);
    dibujarRampa(anchoRampa, alturaMenorRampa, alturaMayorRampa, profundidadRampa);
    glPopMatrix();

    // Rampa hueco
    glPushMatrix();
    glTranslatef(anchoRampa,0,profundidadRampa - profundidadRampaHueco);
    dibujarRampa(anchoRampaHueco, alturaMenorRampaHueco, alturaMayorRampaHueco, profundidadRampaHueco);
    glPopMatrix();


    // BLOQUES RECTANGULARES

    // Bloque grande izquierdo
    glPushMatrix();
    glTranslatef(0,0,profundidadRampa);
    dibujarPrisma(anchoBloqueGrande,altoBloqueGrande,profundidadBloqueGrande);
    glPopMatrix();

    // Bloque pequeno izquierdo
    glPushMatrix();
    glTranslatef(anchoBloqueGrande,0,profundidadRampa);
    dibujarPrisma(anchoBloquePequeno,altoBloquePequeno,profundidadBloquePequeno);
    glPopMatrix();

    // Bloque grande derecho
    glPushMatrix();
    glTranslatef(anchoBloqueGrande + anchoBloquePequeno + anchoSeparacion,0,profundidadRampa);
    dibujarPrisma(anchoBloqueGrande,altoBloqueGrande,profundidadBloqueGrande);
    glPopMatrix();

    // Bloque pequeno derecho
    glPushMatrix();
    glTranslatef(anchoBloqueGrande + anchoBloquePequeno + anchoSeparacion + anchoBloquePequeno,0,profundidadRampa);
    dibujarPrisma(anchoBloquePequeno,altoBloquePequeno,profundidadBloquePequeno);
    glPopMatrix();


    // Base poligonal bajo todo el modelo
    dibujarBasePoligonal(pivoteX, pivoteZ, -0.2f, 34.0f, 8);


    // Anillo de puntos decorativos alrededor de la base
    dibujarPuntosDecorativos(pivoteX, pivoteZ, 0.2f, 30.0f, 24);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();


    switch(vista)
    {
        case 1:
            vistaFrontal();
            break;

        case 2:
            vistaLateral();
            break;

        case 3:
            vistaSuperior();
            break;

        case 4:
            vistaIsometrica();
            break;
    }

    // ------------------------------------------------------------------
    // TRANSFORMACIONES GEOMETRICAS INTERACTIVAS
    // Se rota y escala el modelo alrededor de su pivote (no del origen),
    // por eso se traslada al pivote, se rota/escala, y se regresa.
    // ------------------------------------------------------------------
    glTranslatef(pivoteX, pivoteY, pivoteZ);
    glRotatef(rotacionX, 1, 0, 0);
    glRotatef(rotacionY, 0, 1, 0);
    glScalef(escalaModelo, escalaModelo, escalaModelo);
    glTranslatef(-pivoteX, -pivoteY, -pivoteZ);

    dibujarEjes();
    dibujarModelo();

    glutSwapBuffers();
}

void reshape(int width, int height)
{
    if(height == 0)
        height = 1;

    glViewport(0,0,width,height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(45.0,(float)width/height,1,500);

    glMatrixMode(GL_MODELVIEW);
}

void limitarEscala()
{
    if (escalaModelo < ESCALA_MINIMA) escalaModelo = ESCALA_MINIMA;
    if (escalaModelo > ESCALA_MAXIMA) escalaModelo = ESCALA_MAXIMA;
}

/** Reinicia rotacion y escala a sus valores originales. */
void reiniciarTransformaciones()
{
    rotacionX = 0.0f;
    rotacionY = 0.0f;
    escalaModelo = 1.0f;
}

void teclado(unsigned char tecla, int x, int y)
{
    switch(tecla)
    {
        case '+':
        case 'a':
        case 'A':
            escalaModelo += PASO_ESCALA;
            break;

        case '-':
        case 's':
        case 'S':
            escalaModelo -= PASO_ESCALA;
            break;

        case 'r':
        case 'R':
            reiniciarTransformaciones();
            break;
    }

    limitarEscala();
    glutPostRedisplay();
}

void especiales(int tecla, int x, int y)
{
    switch(tecla)
    {
        case GLUT_KEY_UP:
            rotacionX -= PASO_ROTACION;
            break;

        case GLUT_KEY_DOWN:
            rotacionX += PASO_ROTACION;
            break;

        case GLUT_KEY_LEFT:
            rotacionY -= PASO_ROTACION;
            break;

        case GLUT_KEY_RIGHT:
            rotacionY += PASO_ROTACION;
            break;
    }

    glutPostRedisplay();
}

const int OPCION_REINICIAR = 99;

void menu(int opcion)
{
    if (opcion == OPCION_REINICIAR)
    {
        reiniciarTransformaciones();
    }
    else
    {
        vista = opcion;
    }

    glutPostRedisplay();
}

/** Crea el menu contextual (clic derecho) con submenu de camaras. */
void crearMenu()
{
    int menuVista;
    int menuPrincipal;

    menuVista = glutCreateMenu(menu);

    glutAddMenuEntry("Vista frontal",1);
    glutAddMenuEntry("Vista lateral derecho",2);
    glutAddMenuEntry("Vista superior",3);
    glutAddMenuEntry("Vista isometrica",4);

    menuPrincipal = glutCreateMenu(menu);

    glutAddSubMenu("Camaras", menuVista);
    glutAddMenuEntry("Reiniciar rotacion/escala", OPCION_REINICIAR);

    glutAttachMenu(GLUT_RIGHT_BUTTON);
}

int main(int argc,char** argv){

    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1000,1000);
    glutCreateWindow("EC01 OpenGL");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(teclado);
    glutSpecialFunc(especiales);
    crearMenu();

    std::cout << "Controles:\n"
              << "  Flechas: rotar el modelo\n"
              << "  +/- (o a/s): escalar el modelo\n"
              << "  r: reiniciar rotacion y escala\n"
              << "  Clic derecho: menu de camaras\n";

    glutMainLoop();

    return 0;
}
