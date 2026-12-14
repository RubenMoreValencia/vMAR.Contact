# Resultados de aceptación · CONTACT-H01

Fecha de ejecución: 14-12-2026. Evidencia proporcionada desde la máquina del investigador: macOS 15.7.9, AppleClang 17 y CMake 3.21.2. La referencia independiente se ejecutó en R 4.6.0.

## Puertas nativas

| Puerta | Resultado observado |
|---|---|
| CMake Release y compilación | `vmar_contact` y `contact_contract` compilados correctamente. |
| CTest Release | `contact_contract` 1/1 PASS. |
| Compilación y CTest con ASan/UBSan | Compilación correcta; `contact_contract` 1/1 PASS. |
| Instalación | Se instalaron `libvmar_contact.0.1.0.dylib`, el encabezado `vmar_contact/contact.h` y el paquete CMake `vMARContact`. |
| Consumidor CMake externo | `installed Contact consumer PASS; gap=0.5, Fn=12, jn=6, deltaE=-3.625`. |
| Símbolos y carga | Se exportan `vmar_contact_sphere_sphere_geometry`, `vmar_contact_sphere_plane_geometry`, `vmar_contact_penalty_evaluate`, `vmar_contact_impact_resolve` y `vmar_contact_status_string`. `otool -L` informa Contact y `libSystem`; H01 no carga NumAlg. |
| Puerta agregada | `CONTACT-H01 native macOS gates PASS`. |

## Oráculo independiente R

`reference/run_in_RStudio_CONTACT_H01.R` terminó con `CONTACT-H01 independent R oracle PASS`. Valores observados: gap esfera–esfera `0.5 m`; gap esfera–plano `-0.1 m`; fuerza normal `12 N`; fuerza tangencial regularizada `-5.97022314126 N`; energía elástica `0.05 J`; impulso normal `6 N·s`; impulso tangencial `[-1, -0.5] N·s`; variación de energía cinética `-3.625 J`. También pasaron los casos de deslizamiento en el límite de Coulomb y contacto separado con impulso nulo.

El oráculo implementa las fórmulas con R base y no carga ni invoca la biblioteca C. Su concordancia con el consumidor instalado es evidencia de contraste numérico independiente para los casos H01; no amplía el alcance físico declarado.

## Estado y límites

Las puertas nativas y el oráculo R de CONTACT-H01 están aprobados según las salidas observadas. En el entorno Linux de desarrollo, las 65 comprobaciones C23 y ASan/UBSan también pasaron; LeakSanitizer no se ejecutó por una limitación `ptrace`. Este hito no cubre publicación, etiqueta, ABI estable, detección general de colisiones, múltiples contactos, solver LCP/MLCP, DAE, integración ni cierre completo de MP-F7. La versión inicial `0.1.0` está preparada para publicación; al redactar este informe todavía no se había publicado ni etiquetado en GitHub.
