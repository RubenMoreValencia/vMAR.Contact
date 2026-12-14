# API / ABI de vMAR.Contact · CONTACT-H01

## Interfaz

El encabezado público es `include/vmar_contact/contact.h`; el target importado CMake es `vmar::contact`. H01 exporta `vmar_contact_sphere_sphere_geometry`, `vmar_contact_sphere_plane_geometry`, `vmar_contact_penalty_evaluate`, `vmar_contact_impact_resolve` y `vmar_contact_status_string`. El ABI implementado para la versión 0.1.0 usa C23, epoch 0, structs por valor de datos y punteros de entrada/salida.

## Representación y unidades

IEEE-754 binary64 (`double`), vectores tangenciales de dos componentes en arreglo contiguo. Nombres de campo explicitan unidades SI. `gap_m` positivo significa superficies separadas; `normal_velocity_m_per_s` positivo significa separación. Las dos velocidades tangenciales se dan en una base ortonormal definida por el consumidor.

Las esferas requieren radios no negativos y centros distintos. El plano requiere normal finita no nula; se normaliza en la operación. La penalización requiere `k>=0`, `c>=0`, `mu>=0`, `vs>0`, `gap_tolerance>=0`. El impacto requiere `wn>0`, `wt>0`, `0<=e<=1`, `mu>=0`, `gap_tolerance>=0`; `gap < -gap_tolerance` se rechaza con `ERR_PENETRATION`.

## Atomicidad, alias y memoria

No hay asignación dinámica, contexto mutable, caché ni workspace. Los structs de entrada y salida no deben solaparse. Las salidas se escriben únicamente en éxito; `ERR_RANGE`, `ERR_NONFINITE`, `ERR_ARGUMENT`, `ERR_ALIAS` y `ERR_PENETRATION` preservan el resultado entero.

## Errores

| Estado | Significado |
|---|---|
| `VMAR_CONTACT_OK` | cálculo completado |
| `VMAR_CONTACT_ERR_ARGUMENT` | puntero nulo o parámetro fuera del dominio físico |
| `VMAR_CONTACT_ERR_NONFINITE` | una entrada no es finita |
| `VMAR_CONTACT_ERR_RANGE` | al menos una salida no cabe en binary64 |
| `VMAR_CONTACT_ERR_ALIAS` | solapamiento de struct de entrada/salida |
| `VMAR_CONTACT_ERR_PENETRATION` | el solver de impacto recibió penetración mayor a tolerancia |
| `VMAR_CONTACT_ERR_GEOMETRY` | normal de plano nula o centros de esferas coincidentes |

## Estabilidad y compatibilidad

La implementación verifica intermedios en precisión extendida cuando la plataforma la ofrece y valida conversión a binary64. No usa `-ffast-math` ni contracción implícita de operaciones. CMake registra `VERSION=0.1.0`, `SOVERSION=0`, correspondiente a la versión inicial de CONTACT-H01. El número identifica el código y el paquete preparado para su primera publicación; por sí solo no acredita que GitHub ya contenga una release o etiqueta. Al ser una versión 0.x, la API puede evolucionar antes de 1.0.0; la compatibilidad se rige por el contrato publicado de cada versión y por el epoch ABI. La ampliación del contrato SPEC-09 deberá declarar explícitamente cualquier cambio incompatible.
