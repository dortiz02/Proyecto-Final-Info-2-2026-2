# Sonic 1903: Operación Istmo de Panamá

**Universidad de Antioquia — Facultad de Ingeniería**  
**Departamento de Ingeniería Electrónica y de Telecomunicaciones**  
**Curso:** Informática II (Semestre 2026-2)  
**Estudiante:** David Salomon Ortiz Romero  
**Temática:** Fantasías animadas de la historia de Colombia — *Separación de Panamá (3 de noviembre de 1903)*  

---

## 1. Descripción del Proyecto

**Sonic 1903: Operación Istmo de Panamá** es un videojuego 2D y 2.5D desarrollado en **C++17** con interfaz gráfica y multimedia en **Qt 6.10.2**. La historia sitúa a Sonic el Erizo en la mañana del 3 de noviembre de 1903 cuando las líneas telegráficas entre la selva del Darién, el Corte de Culebra y el puerto de Colón han sido saboteadas mientras buques extranjeros bloquean la bahía.

El juego consta de un flujo completo de pantallas (`QStackedWidget`) con portada en pixel-art de 16 bits (**Menú Principal → Selección de Nivel → Selección de Dificultad → Partida**) y dos niveles con cámaras y mecánicas diferenciadas:

* **Nivel 1 — Selva del Darién y Corte de Culebra (Vista Lateral 2D Plataformera):**
  Recorrido de 3200 px con scroll horizontal de cámara, gravedad vertical, pozos de lodo viscoso, cargas suspendidas de grúas francesas que oscilan con Movimiento Armónico Simple (`ObstaculoPendulo`), recolección de los 5 fragmentos del telegrama oficial y llegada a la locomotora a vapor antes de que finalice la cuenta regresiva de 90 segundos.
* **Nivel 2 — Bloqueo Naval en el Muelle de Colón (Vista Cenital / Top-Down Fija 2.5D):**
  Desplazamiento en 4 direcciones sobre el muelle de madera de Colón bajo ráfagas periódicas de viento costero. Sonic debe activar las 3 torres de telégrafo impactándolas con su ataque giratorio (*Spin Dash*) mientras esquiva obuses de mortero disparados parabólicamente en 3D (`ProyectilMortero`) cuya altura $Z$ se proyecta como una sombra creciente sobre el muelle. Una vez reactivadas las 3 torres, debe impactar 3 veces la torreta blindada del acorazado (`AgenteArtillero`).

---

## 2. Cómo Ejecutar el Videojuego

### Opción A: Ejecución directa en Windows (Sin instalar Qt)

En la carpeta [`momento 3/`](./momento%203) se encuentra el paquete autónomo [`Ejecutable.zip`](./momento%203/Ejecutable.zip) generado en modo *Release* con `windeployqt` (incluye `sonic1903.exe`, todas las librerías `.dll` de Qt 6.10.2 / MinGW 64-bit y la carpeta `assets/` con los 20 sprites y los 4 archivos de audio `.wav`).

1. Descarga o ubica el archivo **`momento 3/Ejecutable.zip`**.
2. Haz clic derecho sobre `Ejecutable.zip` y selecciona **Extraer todo...** (importante extraer la carpeta completa antes de abrir el `.exe` para que Windows cargue las `.dll` y la carpeta `assets/`).
3. Entra a la carpeta extraída `Ejecutable/` y haz doble clic en **`sonic1903.exe`**.

### Opción B: Compilación y ejecución desde Qt Creator (Código Fuente)

1. Abre **Qt Creator** y selecciona **Open Project (`Ctrl + O`)**.
2. Selecciona el archivo [`momento 3/sonic1903.pro`](./momento%203/sonic1903.pro).
3. Configura el proyecto con el kit **Desktop Qt 6.10.2 MinGW 64-bit** (compatible con cualquier versión de Qt 6.x con los módulos `widgets` y `multimedia`).
4. Presiona **Run (`Ctrl + R`)** o el botón verde ▶.  
   *(El buscador interno de rutas relativas localiza automáticamente `assets/sprites/` y `assets/audio/` tanto desde directorios Shadow Build de Debug/Release como desde la raíz del proyecto).*

---

## 3. Controles del Juego

| Tecla / Acción | Función en Nivel 1 (Lateral 2D) | Función en Nivel 2 (Cenital 2.5D) |
| :--- | :--- | :--- |
| **`A` / `D`** o **Flechas `←` / `→`** | Correr hacia la izquierda / derecha | Moverse al Oeste / Este sobre el muelle |
| **`W` / `S`** o **Flechas `↑` / `↓`** | — | Moverse al Norte / Sur sobre el muelle |
| **`Espacio`** | Salto parabólico vertical | Impulso giratorio ***Spin Dash*** (activa torres y daña la torreta) |
| **`R`** | Reiniciar el nivel actual | Reiniciar el nivel actual |
| **`1` / `2`** | Cambiar rápido al Nivel 1 o Nivel 2 | Cambiar rápido al Nivel 1 o Nivel 2 |
| **`Esc`** | Volver al Menú Principal | Volver al Menú Principal |

---

## 4. Arquitectura de Desarrollo y Decisiones Técnicas

### 4.1. Estructura de Directorios del Repositorio

```text
Proyecto-Final-Info-2-2026-2/
├── README.md
├── momento 1/
│   └── Momento_I_Contextualizacion.pdf       # Contextualización histórica, niveles, físicas y estados
├── momento 2/
│   ├── Momento_II_Diseno_Logico.pdf          # Diseño lógico, ecuaciones físicas y arquitectura del agente IA
│   ├── diagrama_clases_momento2.drawio       # Diagrama UML preliminar de la capa lógica
│   └── sprites/                              # 8 sprites preliminares y 2 bocetos de vistas
└── momento 3/
    ├── sonic1903.pro                         # Archivo de configuración qmake (C++17, Qt Widgets & Multimedia)
    ├── Ejecutable.zip                        # Ejecutable standalone con DLLs (windeployqt) y assets
    ├── include/                              # Archivos de cabecera (.h) de las 11 clases del sistema
    ├── src/                                  # Implementación (.cpp) y punto de entrada main.cpp
    └── assets/
        ├── sprites/                          # 20 sprites en pixel-art de 16 bits (.png)
        └── audio/                            # 4 pistas y efectos de sonido libres de copyright (.wav)
```

### 4.2. Jerarquía de Clases y POO

El sistema se divide en **11 clases propias** desacoplando la simulación física de la interfaz gráfica:

1. **`EntidadFisica` (`include/entidadfisica.h`)**: Superclase base abstracta propia (no hereda de Qt). Define posición $(x, y)$, velocidad $(v_x, v_y)$, dimensiones, masa, detección de colisiones AABB (`colisionaCon`) y el método virtual puro `actualizarFisica(double dt) = 0`.
2. **`PersonajeSonic` (`: public EntidadFisica`)**: Implementa el movimiento lateral con gravedad y fricción variable en el Nivel 1, el desplazamiento cenital con rebote en muros y arrastre de viento en el Nivel 2, el ataque *Spin Dash* y los dos estados temporales de personalidad (8 s):
   * *Chili Dog (Estado Hiper-Veloz):* $+55\%$ de velocidad máxima, pero reduce la fricción de frenado ($\mu = 0.28$), causando derrape.
   * *Blindaje Ferroviario (Estado Acorazado):* Sube la masa a $2.4\text{ kg}$ otorgando resistencia al empuje del viento, pero reduce un $25\%$ el impulso vertical de salto.
3. **`ObstaculoPendulo` (`: public EntidadFisica`)**: Modela las cargas suspendidas de las grúas en el Nivel 1 mediante Movimiento Armónico Simple parametrizado por longitud de cuerda $L$, gravedad $g$, amplitud $\theta_{\max}$ y fase inicial $\phi_0$.
4. **`ItemRecolectable` (`: public EntidadFisica`)**: Representa anillos, fragmentos de telegrama, Chili Dogs y Blindajes con oscilación vertical suave.
5. **`TorreTelegrafo` (`: public EntidadFisica`)**: Torres de comunicación del muelle de Colón que detectan impactos a alta velocidad en modo *Spin Dash*.
6. **`ProyectilMortero` (`: public EntidadFisica`)**: Modela el tiro parabólico tridimensional $(x, y, z)$ de los obuses navales y calcula el radio de la sombra proyectada en función de la altura $z(t)$.
7. **`AgenteArtillero` (`: public EntidadFisica`)**: Agente autónomo que controla la torreta naval del Nivel 2 con cuatro etapas explícitas:
   * `percibir(const PersonajeSonic&)`: captura posición, velocidad y cuadrante del jugador.
   * `razonar(double tiempoVuelo)`: predice la coordenada futura combinando proyección cinemática lineal con los pesos probabilísticos aprendidos `pesosPrediccion[5]`.
   * `actuar(double tiempoVuelo)`: despeja velocidades balísticas $(v_{x0}, v_{y0}, v_{z0})$ e instancia dinámicamente un `new ProyectilMortero(...)`.
   * `aprender(int direccionRealEsquive)`: al impactar cada obús, registra hacia qué dirección cardinal esquivó Sonic en una ventana deslizante `std::deque<int>`, actualiza el conteo en `std::map<int, int>` y recalcula las probabilidades con suavizado de Laplace.
8. **`PlataformaTerreno`**: Modela bloques de terreno firme, escalones, pozos de lodo viscoso y la zona de meta de la locomotora.
9. **`ExcepcionJuego` (`: public std::runtime_error`)**: Clase de excepción propia con códigos tipados (`ERR_RECURSO`, `ERR_PARAMETRO_FISICO`, `ERR_ARCHIVO`) para validar precondiciones físicas ($m > 0$, $L > 0$, $g > 0$ y rango de niveles) mediante bloques `try / catch`.
10. **`MotorNivel`**: Controlador de la capa lógica. Administra la memoria dinámica (`new` / `delete` en `liberarMemoriaNivel()`), las ráfagas periódicas de viento costero y la configuración física de dificultad (*Cadete* vs. *Veterano del Istmo*).
11. **`VentanaPrincipal`, `LienzoJuego` y `GestorAudio`**: Capa GUI y Multimedia en Qt 6.10.2 (`QMainWindow`, `QStackedWidget`, `QPainter`, `QTimer` a 60 FPS y `QSoundEffect`).

### 4.3. Contenedores de la STL Utilizados

* **`std::vector<T*>`** en `MotorNivel`: Almacenamiento contiguo en memoria para recorrer secuencialmente plataformas, péndulos, ítems, torres y proyectiles en cada ciclo de $16\text{ ms}$ con máxima localidad de caché y acceso en $O(1)$.
* **`std::deque<int>`** en `AgenteArtillero`: Cola FIFO de ventana deslizante para el historial de esquives del jugador, permitiendo inserción al final (`push_back`) y eliminación de la muestra más antigua al inicio (`pop_front`) en tiempo constante $O(1)$.
* **`std::map<K, V>`** en `AgenteArtillero` y `LienzoJuego`: Tabla de frecuencias ordenada por dirección cardinal en $O(\log K)$ para el aprendizaje del agente, y caché en memoria de los 20 sprites (`std::map<std::string, QPixmap>`) para evitar lecturas de disco durante el renderizado.
