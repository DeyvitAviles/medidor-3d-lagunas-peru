# Medidor 3D de agua en lagunas del Perú

Trabajo del curso **Análisis y Diseño de Algoritmos**, Universidad Nacional del Altiplano (Puno, 2026).
Mide cuánta agua tiene una laguna y qué riesgo corre usando tres algoritmos probabilísticos:

| Algoritmo | Uso en el proyecto |
|---|---|
| **Numérico** (`int_prob`) | Volumen = área × profundidad promedio en puntos al azar |
| **Monte Carlo** | Volumen 3D por acierto o fallo, y 10,000 futuros simulados del nivel del lago Titicaca |
| **Las Vegas** | Ordenar los sondeos de profundidad con quicksort de pivote aleatorio |

## Contenido

- `index.html`: portada con enlaces a la exposición y al simulador.
- `simulador/index.html`: simulador 3D (Three.js). Mapa del Perú, puntos al azar que caen sobre la laguna, volumen ± error y semáforo de riesgo.
- `diapositivas/index.html`: exposición en HTML con animaciones; la diapositiva 12 incluye el simulador (`diapositivas/sim.html`).
- `cpp/lagunas.cpp`: los tres algoritmos en C++ con los datos oficiales.

## Cómo usarlo

- En línea (GitHub Pages): `https://deyvitaviles.github.io/medidor-3d-lagunas-peru/` muestra una portada con enlaces a la exposición y al simulador.

- Abrir `simulador/index.html` o `diapositivas/index.html` en el navegador (necesita internet para cargar Three.js y las fuentes). En las diapositivas: flechas del teclado o deslizar; botón de pantalla completa.
- C++:
  ```bash
  g++ -O2 -std=c++17 cpp/lagunas.cpp -o lagunas
  ./lagunas
  ```

## Datos y fuentes

| Laguna | Área | Prof. máx. | Volumen | Fuente |
|---|---|---|---|---|
| Titicaca (Puno) | 8,340 km² | 277 m | 958 km³ | Lima-Quispe et al. (2025), HESS 29, 655 |
| Lagunillas (Puno) | 65.71 km² | 53.4 m | 990 hm³ | IMARPE–PELT (2015) |
| Parón (Áncash) | 1.66 km² | 55 m | 52.9 hm³ | ANA (2020) |
| Palcacocha (Áncash) | 0.51 km² | 71 m | 17.4 hm³ | ANA (2020) |
| Chinancocha / Llanganuco (Áncash) | 0.58 km² | 29 m | 11.7 hm³ | ANA (2020) |

Modelo del Titicaca: lluvia 744 mm/año (σ 144), ríos 958 mm/año (σ 392), evaporación 1,616 mm/año, salida por el Desaguadero 121 mm/año (Lima-Quispe et al., 2025). Umbral del Desaguadero 3,807.5 m, mínimo de 1943 y máximo de 1986 (Frontiers in Water, 2026). Nivel de mayo de 2026: 0.88 m bajo el promedio histórico (Senamhi).

**Supuestos** (marcados también en la app): correlación lluvia–ríos 0.7, años independientes, evaporación fija; la escala de salida del Desaguadero se calibra para que el nivel medio simulado sea 3,809.7 m. Fuera del Titicaca la orilla es aproximada con el largo y ancho medidos. No se calcula probabilidad de aluvión en Palcacocha porque los estudios indican que no hay datos para hacerlo.

## Referencias

- Autoridad Nacional del Agua (2020). *Lagunas: reservas de agua dulce en Áncash.* https://repositorio.ana.gob.pe/handle/20.500.12543/4718
- Chura Cruz, R. et al. (2015). *Monitoreo ecológico y limnológico de la laguna Lagunillas, Lampa – Puno.* IMARPE–PELT. https://app.ingemmet.gob.pe/biblioteca/pdf/IT-IMARPE-56.pdf
- Lima-Quispe, N. et al. (2025). Modeling Lake Titicaca's water balance. *Hydrology and Earth System Sciences*, 29, 655. https://hess.copernicus.org/articles/29/655/2025/
- Senamhi (2026). Boletín hidrológico mensual, mayo 2026. https://www.senamhi.gob.pe/load/file/02609SENA-179.pdf
- Frontiers in Water (2026). doi:10.3389/frwa.2026.1781345
- Stuart-Smith, R. et al. (2021). *Nature Geoscience*. doi:10.1038/s41561-021-00686-4
- Somos-Valenzuela, M. et al. (2016). *HESS*, 20, 2519.

Contorno del Titicaca: Natural Earth. Límites departamentales: juaneladio/peru-geojson.

**Autor:** Huamantuma Aviles David · Docente: Allca Mamani Ubaldo
