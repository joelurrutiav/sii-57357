#pragma once
#include <vector>
#include <string>
#include <pthread.h>
#include "Plano.h"
#include "Esfera.h"
#include "Raqueta.h"
#include "Socket.h"

class CMundo  
{
public:
	void Init();
	CMundo();
	virtual ~CMundo();	
	
	void InitGL();	
	void OnKeyboardDown(unsigned char key, int x, int y);
	void OnTimer(int value);
	void OnDraw();	
	void GestionaConexiones();
	void RecibeComandosJugador(int indice);

	Esfera esfera;
	std::vector<Plano> paredes;
	Plano fondo_izq;
	Plano fondo_dcho;
	Raqueta jugador1;
	Raqueta jugador2;

	int puntos1;
	int puntos2;
	int fd_fifo;
	Socket servidor;
	std::vector<Socket> conexiones;
	std::vector<std::string> nombres;
	pthread_t thid1;
	pthread_mutex_t mutex_conexiones;
};
