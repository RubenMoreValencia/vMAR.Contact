# vMAR.Contact

**Biblioteca de leyes de contacto para el ecosistema vMAR**  
**Hito:** CONTACT-H01 · MP-F7 / SPEC-09  
**Versión:** `0.1.0`, versión inicial de CONTACT-H01 con aceptación local aprobada; carpeta preparada para publicación por el autor. Aún no publicada ni etiquetada en GitHub.  
**Idioma:** Español · [English](README.en.md)

`vMAR.Contact` implementa proximidad analítica para formas primitivas, leyes locales de contacto y resultados físicos. El primer hito incluye esfera–esfera y esfera–plano; una fuerza normal compliant con fricción cinética regularizada; y un impulso de impacto con restitución y fricción de Coulomb.

## Posición en el ecosistema

```mermaid
flowchart TD
    GEO["GeoAlgSpa: geometría general"] --> C["Contact: proximidad primitiva, ley e impulso"]
    DYN["DinDifMBody: velocidad y masa efectiva"] --> C
    CIN["CinEstArt: cinemática de punto, si aplica"] --> DYN
    HYB["Hybrid: orden de eventos, si aplica"] -. "orquesta" .-> C
    C --> RESULT["fuerza/impulso y balance"]
```

Contact calcula distancias firmadas de esfera–esfera y esfera–plano; GeoAlgSpa aporta operaciones generales para otras formas, CinEstArt y DinDifMBody aportan cinemática/dinámica, y Hybrid puede organizar eventos. **Contact no integra el sistema, no detecta colisiones sobre mallas y no reemplaza la dinámica ni un planificador.** El contrato completo de responsabilidades y la revisión de versiones están en [arquitectura del ecosistema](docs/ARQUITECTURA_ECOSISTEMA.md).

## Capacidades de CONTACT-H01

- Ley Kelvin–Voigt normal unilateral: `F_n = max(0, k*max(0,-g) - c*v_n)`.
- Distancia firmada, normal y puntos de superficie para esfera–esfera y esfera–plano.
- Fricción tangencial cinética regularizada y su potencia disipativa.
- Impacto puntual Newton–Coulomb con restitución, impulso normal y proyección tangencial sobre el disco de fricción.
- Residuo de la ley normal, exceso de cono y energías antes/después.
- Validación finita, errores deterministas y preservación atómica de resultados.

El modelo impulsivo declara un operador de masa inversa diagonal en la base local: `diag(w_n,w_t,w_t)`, `w_n,w_t > 0`. No infiere matrices efectivas a partir de cuerpos.

## API y ejemplo de referencia

El encabezado es [`contact.h`](include/vmar_contact/contact.h), el contrato detallado está en [`API_ABI.md`](docs/API_ABI.md) y los supuestos y exclusiones están en [`SPEC_MP_F7_CONTACT.md`](docs/SPEC_MP_F7_CONTACT.md). Un consumidor CMake instalado está en `examples/installed_consumer`.

RStudio ejecuta una referencia analítica independiente, sin cargar el motor C:

```r
setwd("/ruta/a/vMAR.Contact")
source("reference/run_in_RStudio_CONTACT_H01.R", encoding = "UTF-8")
```

## Dependencias

CONTACT-H01 no enlaza Opt, GeoAlgSpa, DinDifMBody, CinEstArt ni Hybrid. Consume separación/velocidades/masas efectivas por campos C. Este límite mantiene independientes los pins: GeoAlgSpa 1.1.0 conserva NumAlg 1.2.0, mientras el snapshot no publicado de Opt H01 fija NumAlg 1.3.0. Además, Opt H01 resuelve objetivos diferenciables con cotas de caja, no la complementariedad o el cono de Coulomb. Cada proveedor se integra cuando exista una tarea concreta que necesite su API.

La matriz completa distingue las versiones publicadas de los proveedores de sus snapshots adjuntos no publicados y documenta la aceptación local en [`dependencies.lock`](docs/dependencies.lock) y [`ARQUITECTURA_ECOSISTEMA.md`](docs/ARQUITECTURA_ECOSISTEMA.md).

## Validación y alcance

CONTACT-H01 pasó los 65 checks contractuales C23 en el espacio de trabajo. En macOS pasaron CMake/CTest Release, ASan/UBSan, instalación, consumidor externo y revisión de símbolos/carga; el oráculo independiente en RStudio también pasó. Los resultados y sus límites están registrados en [`RESULTADOS_CONTACT_H01_MACOS.md`](docs/RESULTADOS_CONTACT_H01_MACOS.md) y el estado verificable en [`ESTADO_ACEPTACION.md`](docs/ESTADO_ACEPTACION.md). La secuencia reproducible está en [Aceptación macOS](docs/ACEPTACION_MACOS.md).

H01 no incluye detector de colisiones, conjunto/multicontacto, LCP/MLCP, cono de segundo orden global, proyección de posición, DAE, integración, eventos ni planificación. Sus supuestos completos están en [SPEC-09/H01](docs/SPEC_MP_F7_CONTACT.md).
