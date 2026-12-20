# Sistemas Informáticos Industriales

![UPM](https://img.shields.io/badge/UPM-ETSIDI-red)
![Curso](https://img.shields.io/badge/Curso-2026--2027-blue)
![Lenguaje](https://img.shields.io/badge/C-Programming-00599C?logo=c)
![Linux](https://img.shields.io/badge/Linux-Ubuntu-E95420?logo=ubuntu)
![Git](https://img.shields.io/badge/Git-Version%20Control-F05032?logo=git)

Material docente de la asignatura **Sistemas Informáticos Industriales** de la **Escuela Técnica Superior de Ingeniería y Diseño Industrial (ETSIDI)** de la **Universidad Politécnica de Madrid (UPM)**.

---

## 📖 Descripción

El objetivo de la asignatura es introducir en el desarrollo de aplicaciones para sistemas informáticos industriales, haciendo especial énfasis en el uso del lenguaje C y del sistema operativo Linux.

PRÁCTICA 1: Se implementa la física de rebote para la esfera y el control de movimiento vertical de ambas raquetas.

PRÁCTICA 2: Se implementa el logger, la comunicación mediante tubería FIFO y el límite de 3 puntos.

PRÁCTICA 3: Se implementa el proceso bot y la comunicación bidireccional mediante proyección de ficheros en memoria (mmap) para el control automático de la raqueta 1.

PRÁCTICA 4: Se separa el juego en arquitectura cliente servidor comunicados mediante dos tuberías FIFO (coordenadas y teclas) y un hilo concurrente (pthread) en el servidor, manteniendo el logger conectado al servidor y el bot al cliente.

PRÁCTICA 5: Se sustituyeron las tuberías FIFO entre cliente y servidor por comunicación mediante sockets TCP (clase Socket), primero en versión básica de un cliente y posteriormente en versión concurrente multicliente con hilo aceptador (GestionaConexiones) e hilos receptores por índice de jugador, manteniendo el logger y el bot operativos."

---

## 📚 Wiki

La documentación detallada de cada una de las prácticas se encuentra en la Wiki del repositorio.

➡️ **Acceso a la Wiki:**  
https://github.com/raquelcedazo/sistemas-informaticos-industriales/wiki

---

## 🎓 Profesorado

Asignatura impartida por el **Departamento de Ingeniería Eléctrica, Electrónica, Automática y Física Aplicada** de la **Universidad Politécnica de Madrid**:

- **Raquel Cedazo** *(coordinadora de las prácticas)*
- **David Álvarez**
- **Imanol Izcara**

---

## 🤝 Contribuciones

Este repositorio tiene finalidad exclusivamente docente.

Si detectas algún error o tienes alguna sugerencia de mejora, puedes comunicarlo al profesorado de la asignatura.
