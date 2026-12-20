// Mundo.cpp: implementation of the CMundo class.
//
//////////////////////////////////////////////////////////////////////
#include <fstream>
#include "MundoServidor.h"
#include "glut.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <signal.h>

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMundo::CMundo()
{
	Init();
}

CMundo::~CMundo()
{
    if (fd_fifo != -1) close(fd_fifo);
    pthread_mutex_lock(&mutex_conexiones);
    for (size_t i = 0; i < conexiones.size(); i++) {
        conexiones[i].Close();
    }
    pthread_mutex_unlock(&mutex_conexiones);
    servidor.Close();
    pthread_mutex_destroy(&mutex_conexiones);
}


void CMundo::InitGL()
{
	//Habilitamos las luces, la renderizacion y el color de los materiales
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHTING);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);
	
	glMatrixMode(GL_PROJECTION);
	gluPerspective( 40.0, 1600/800.0f, 0.1, 150);
}

void print(char *mensaje, int x, int y, float r, float g, float b)
{
	glDisable (GL_LIGHTING);

	glMatrixMode(GL_TEXTURE);
	glPushMatrix();
	glLoadIdentity();

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT) );

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_BLEND);
	glColor3f(r,g,b);
	glRasterPos3f(x, glutGet(GLUT_WINDOW_HEIGHT)-18-y, 0);
	int len = strlen (mensaje );
	for (int i = 0; i < len; i++) {
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, mensaje[i]);
	}
		
	glMatrixMode(GL_TEXTURE);
	glPopMatrix();

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();

	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();

	glEnable( GL_DEPTH_TEST );
}
void CMundo::OnDraw()
{
	//Borrado de la pantalla	
   	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//Para definir el punto de vista
	glMatrixMode(GL_MODELVIEW);	
	glLoadIdentity();
	
	gluLookAt(0.0, 0, 17,  // posicion del ojo
		0.0, 0.0, 0.0,      // hacia que punto mira  (0,0,0) 
		0.0, 1.0, 0.0);      // definimos hacia arriba (eje Y)    

	/////////////////
	///////////
	//		AQUI EMPIEZA MI DIBUJO
	char cad[100];
	sprintf(cad,"Jugador1: %d",puntos1);
	print(cad,10,0,1,1,1);
	sprintf(cad,"Jugador2: %d",puntos2);
	print(cad,650,0,1,1,1);
	int i;
	for(i=0;i<paredes.size();i++)
		paredes[i].Dibuja();

	fondo_izq.Dibuja();
	fondo_dcho.Dibuja();
	jugador1.Dibuja();
	jugador2.Dibuja();
	esfera.Dibuja();

	/////////////////
	///////////
	//		AQUI TERMINA MI DIBUJO
	////////////////////////////

	//Al final, cambiar el buffer
	glutSwapBuffers();
}

void CMundo::OnTimer(int value)
{
    pthread_mutex_lock(&mutex_conexiones);
    bool sin_clientes = conexiones.empty();
    pthread_mutex_unlock(&mutex_conexiones);
    if (sin_clientes) return; 
    
    jugador1.Mueve(0.016f);
    jugador2.Mueve(0.016f);
    esfera.Mueve(0.016f);

    int i;
    for (i = 0; i < paredes.size(); i++)
    {
        paredes[i].Rebota(esfera);
        paredes[i].Rebota(jugador1);
        paredes[i].Rebota(jugador2);
    }

    jugador1.Rebota(esfera);
    jugador2.Rebota(esfera);

    bool fin = false;

    if (fondo_izq.Rebota(esfera))
    {
        esfera.centro.x = 0;
        esfera.centro.y = rand() / (float)RAND_MAX;
        esfera.velocidad.x = 2 + 2 * rand() / (float)RAND_MAX;
        esfera.velocidad.y = 2 + 2 * rand() / (float)RAND_MAX;
        puntos2++;
        char msg[256];
        sprintf(msg, "Jugador 2 marca 1 punto, lleva un total de %d puntos.\n", puntos2);
        if (fd_fifo != -1) write(fd_fifo, msg, strlen(msg));
        if (puntos2 >= 3) fin = true;
    }

    if (fondo_dcho.Rebota(esfera))
    {
        esfera.centro.x = 0;
        esfera.centro.y = rand() / (float)RAND_MAX;
        esfera.velocidad.x = -2 - 2 * rand() / (float)RAND_MAX;
        esfera.velocidad.y = -2 - 2 * rand() / (float)RAND_MAX;
        puntos1++;
        char msg[256];
        sprintf(msg, "Jugador 1 marca 1 punto, lleva un total de %d puntos.\n", puntos1);
        if (fd_fifo != -1) write(fd_fifo, msg, strlen(msg));
        if (puntos1 >= 3) fin = true;
    }

    // Retransmitir estado actualizado a todos los clientes conectados
    char cad[200] = {0};
    sprintf(cad, "%f %f %f %f %f %f %f %f %f %f %d %d",
            esfera.centro.x, esfera.centro.y,
            jugador1.x1, jugador1.y1, jugador1.x2, jugador1.y2,
            jugador2.x1, jugador2.y1, jugador2.x2, jugador2.y2,
            puntos1, puntos2);

    pthread_mutex_lock(&mutex_conexiones);
    for (size_t i = 0; i < conexiones.size(); i++) {
        conexiones[i].Send(cad, sizeof(cad));
    }
    pthread_mutex_unlock(&mutex_conexiones);

    if (fin) exit(0);
}

void CMundo::OnKeyboardDown(unsigned char key, int x, int y)
{
    // El servidor no lee teclado local, recibe comandos del cliente por FIFO en RecibeComandosJugador()
}

struct DatosHilo
{
    CMundo* mundo;
    int indice;
};

void* hilo_comandos(void* d)
{
    DatosHilo* datos = (DatosHilo*) d;
    CMundo* p = datos->mundo;
    int indice = datos->indice;
    delete datos;
    p->RecibeComandosJugador(indice);
    return NULL;
}

void* hilo_conexiones(void* d)
{
    CMundo* p = (CMundo*) d;
    p->GestionaConexiones();
    return NULL;
}

void CMundo::GestionaConexiones()
{
    while (1) {
        Socket s = servidor.Accept();

        char nombre[100] = {0};
        if (s.Receive(nombre, sizeof(nombre)) <= 0) {
            s.Close();
            continue;
        }

        pthread_mutex_lock(&mutex_conexiones);
        int indice = (int)conexiones.size();
        conexiones.push_back(s);
        nombres.push_back(std::string(nombre));
        pthread_mutex_unlock(&mutex_conexiones);

        printf("Cliente %d conectado: %s (controla Raqueta %d)\n",
               indice, nombre, (indice == 0) ? 1 : 2);
        fflush(stdout);

        DatosHilo* datos = new DatosHilo;
        datos->mundo = this;
        datos->indice = indice;

        pthread_t th_cliente;
        pthread_create(&th_cliente, NULL, hilo_comandos, datos);
        pthread_detach(th_cliente);
    }
}

void CMundo::RecibeComandosJugador(int indice)
{
    pthread_mutex_lock(&mutex_conexiones);
    Socket s = conexiones[indice];
    pthread_mutex_unlock(&mutex_conexiones);

    while (1) {
        usleep(10);
        char cad[100] = {0};
        int bytes = s.Receive(cad, sizeof(cad));
        if (bytes <= 0) {
            printf("Cliente %d (%s) desconectado.\n", indice, nombres[indice].c_str());
            break;
        }

        unsigned char key;
        sscanf(cad, "%c", &key);

        // Cada cliente controla únicamente la raqueta asignada a su índice
        if (indice == 0) {
            if (key == 's') jugador1.velocidad.y = -4;
            if (key == 'w') jugador1.velocidad.y = 4;
            if (key == 'x') jugador1.velocidad.y = 0;
        } else if (indice == 1) {
            if (key == 'l') jugador2.velocidad.y = -4;
            if (key == 'o') jugador2.velocidad.y = 4;
        }
    }
}

void CMundo::Init()
{
	Plano p;
	
	//pared inferior
	p.x1=-7;p.y1=-5;
	p.x2=7;p.y2=-5;
	paredes.push_back(p);

	//pared superior
	p.x1=-7;p.y1=5;
	p.x2=7;p.y2=5;
	paredes.push_back(p);

	fondo_izq.r=0;
	fondo_izq.x1=-7;fondo_izq.y1=-5;
	fondo_izq.x2=-7;fondo_izq.y2=5;

	fondo_dcho.r=0;
	fondo_dcho.x1=7;fondo_dcho.y1=-5;
	fondo_dcho.x2=7;fondo_dcho.y2=5;

	//a la izq
	jugador1.g=0;
	jugador1.x1=-6;jugador1.y1=-1;
	jugador1.x2=-6;jugador1.y2=1;

	//a la dcha
	jugador2.g=0;
	jugador2.x1=6;jugador2.y1=-1;
	jugador2.x2=6;jugador2.y2=1;
	
	// mov de la esfera
	esfera.velocidad.x = 3.0f;
	esfera.velocidad.y = 3.0f;
	
	puntos1 = 0;
	puntos2 = 0;

        signal(SIGPIPE, SIG_IGN);
        pthread_mutex_init(&mutex_conexiones, NULL);
        conexiones.reserve(10);
        nombres.reserve(10);

        // 1. Conectar con el logger (FIFO Práctica 2)
        fd_fifo = open("/tmp/tenis_fifo", O_WRONLY);
        
        // 2. Inicializar socket servidor
        char ip[] = "127.0.0.1";
        int puerto = 5000;
        if (servidor.InitServer(ip, puerto) == -1) {
            printf("Error al inicializar el servidor en %s:%d\n", ip, puerto);
            exit(1);
        }
        
        // 3. Lanzar hilo aceptador de múltiples clientes
        pthread_create(&thid1, NULL, hilo_conexiones, this);
}
