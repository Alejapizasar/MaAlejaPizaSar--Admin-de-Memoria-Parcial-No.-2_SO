# 🗺️ Memory Maps

Simulador educativo de administración de memoria desarrollado como **Parcial II del curso de Sistemas Operativos**.

El proyecto tiene como objetivo explicar de forma visual dos de los mecanismos más importantes utilizados por un sistema operativo para gestionar la memoria, permitiendo al usuario interactuar con las estructuras internas y observar su funcionamiento paso a paso.

Incluye dos simuladores completamente independientes:

* **Memoria Dinámica**, utilizando los algoritmos **First Fit**, **Best Fit** y **Worst Fit**.
* **Paginación**, mediante una tabla de páginas de un nivel y traducción de direcciones virtuales a físicas.

La interfaz fue diseñada pensando en estudiantes que están aprendiendo Sistemas Operativos, utilizando bloques visuales, colores y explicaciones paso a paso en lugar de únicamente mostrar resultados numéricos.

---

# Características

* Simulación interactiva de memoria dinámica.
* Implementación de los algoritmos First Fit, Best Fit y Worst Fit.
* Simulación completa de paginación.
* Traducción paso a paso de direcciones virtuales a físicas.
* Visualización gráfica de bloques de memoria y marcos de página.
* Backend desarrollado en C++17.
* Frontend desarrollado con HTML5, CSS3 y JavaScript.
* Comunicación mediante API HTTP.
* Despliegue utilizando Docker.

---

# Tabla de contenido

* [Arquitectura](#arquitectura)
* [Tecnologías](#tecnologías)
* [Requisitos](#requisitos)
* [Algoritmos implementados](#algoritmos-implementados)
* [Estructura del proyecto](#estructura-del-proyecto)
* [Cómo ejecutar el proyecto](#cómo-ejecutar-el-proyecto)
* [API del backend](#api-del-backend)
* [Casos de prueba](#casos-de-prueba)
* [Licencia](#licencia)
* [Autoría](#autoría)

---

# Arquitectura

El proyecto integra **dos módulos independientes** (Memoria Dinámica y Paginación), ambos implementados dentro de una única aplicación backend con controladores y servicios separados.

El backend contiene toda la lógica de simulación desarrollada en **C++17**, mientras que el frontend implementa la interfaz gráfica utilizando **HTML5, CSS3 y JavaScript**, comunicándose mediante una API HTTP con CORS habilitado.

```
┌─────────────────────────┐        HTTP (CORS)        ┌───────────────────────────┐
│   Frontend (nginx)      │ ─────────────────────────▶│ Backend (C++ / Crow)      │
│ HTML + CSS + JavaScript │                          │ Puerto 18080              │
│ Puerto 8080             │                          │                           │
└─────────────────────────┘                          │ MemoryController          │
                                                     │ PagingController          │
                                                     │ MemoryManagerService      │
                                                     │ PagingService             │
                                                     └───────────────────────────┘
```

Los diagramas UML del proyecto se encuentran en la carpeta `docs/uml/`.

---

# Tecnologías

| Capa           | Tecnología                 |
| -------------- | -------------------------- |
| Backend        | C++17                      |
| Framework HTTP | Crow                       |
| Networking     | Asio Standalone            |
| Frontend       | HTML5, CSS3, JavaScript    |
| Servidor web   | nginx                      |
| Contenedores   | Docker                     |
| Pruebas        | Suite propia de aserciones |

---

# Requisitos

Para ejecutar el proyecto se requiere:

* Docker Desktop.
* Docker Compose.
* Navegador web moderno (Chrome, Edge o Firefox).

Para la compilación manual:

* g++ con soporte para C++17.

---

# Algoritmos implementados

## Memoria Dinámica

* First Fit.
* Best Fit.
* Worst Fit.

## Paginación

* Tabla de páginas de un nivel.
* Asignación de marcos libres.
* Traducción de direcciones virtuales a físicas.

---

# Estructura del proyecto

```text
PARCIAL_2_MEMORY_MAPS/
├── docker-compose.yml
├── Backend/
│   ├── Dockerfile
│   ├── include/
│   │   ├── allocators/
│   │   ├── controllers/
│   │   ├── models/
│   │   └── services/
│   ├── src/
│   ├── third_party/
│   ├── test_memory_cases.cpp
│   ├── test_paging_cases.cpp
│   └── test_utils.hpp
├── Frontend/
│   ├── Dockerfile
│   ├── index.html
│   ├── css/
│   └── js/
└── README.md
```

---

# Cómo ejecutar el proyecto

## Opción A: Docker (Recomendada)

```bash
docker compose up --build
```

Una vez iniciado:

Frontend:

```
http://localhost:8080
```

Backend:

```
http://localhost:18080
```

Para detener la ejecución:

```bash
docker compose down
```

---

## Opción B: Docker sin Compose

```bash
docker network create memsim_net

docker build -t memsim_backend ./Backend
docker run -d --name memsim_backend --network memsim_net -p 18080:18080 memsim_backend

docker build -t memsim_frontend ./Frontend
docker run -d --name memsim_frontend --network memsim_net -p 8080:80 memsim_frontend
```

---

## Opción C: Compilación manual

```bash
g++ -std=c++17 -O2 -I include -I . -I third_party/asio/include $(find src -name "*.cpp") -o server -pthread

./server
```

Posteriormente abrir el archivo `Frontend/index.html` en el navegador.

---

# API del backend

## Memoria Dinámica

| Método | Endpoint                   | Descripción               |
| ------ | -------------------------- | ------------------------- |
| POST   | `/api/memory/init`         | Inicializa la memoria.    |
| POST   | `/api/memory/process`      | Agrega un proceso.        |
| DELETE | `/api/memory/process/{id}` | Libera un proceso.        |
| GET    | `/api/memory/state`        | Obtiene el estado actual. |
| POST   | `/api/memory/reset`        | Reinicia la simulación.   |

## Paginación

| Método | Endpoint                | Descripción                    |
| ------ | ----------------------- | ------------------------------ |
| POST   | `/api/paging/init`      | Configura la memoria.          |
| POST   | `/api/paging/load`      | Carga una página.              |
| POST   | `/api/paging/unload`    | Descarga una página.           |
| POST   | `/api/paging/translate` | Traduce direcciones virtuales. |
| GET    | `/api/paging/state`     | Obtiene el estado actual.      |
| POST   | `/api/paging/reset`     | Reinicia la simulación.        |

---

# Casos de prueba

El proyecto incluye **21 casos de prueba automatizados**, distribuidos entre ambos simuladores:

* 10 casos para Memoria Dinámica.
* 11 casos para Paginación.

Las pruebas verifican:

* Casos normales.
* Casos límite.
* Entradas inválidas.
* Reglas de negocio.
* Traducción correcta de direcciones.
* Asignación y liberación de memoria.

---

# Licencia

Este proyecto fue desarrollado únicamente con fines académicos para el curso de Sistemas Operativos.

---

# Autoría

**María Alejandra Pizarro Sarria**

Tecnología en Desarrollo de Software

Universidad del Valle

Curso: Sistemas Operativos

2026
