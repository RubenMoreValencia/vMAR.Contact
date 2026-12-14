# Estado de aceptación · CONTACT-H01

**Versión:** `0.1.0`, versión inicial de CONTACT-H01 con aceptación local aprobada y carpeta preparada para publicación por el autor. Al registrar este estado, aún no existe publicación ni etiqueta de GitHub para Contact. Esta documentación no afirma que haya una release remota.

**Hito:** MP-F7 / SPEC-09 · CONTACT-H01, subconjunto fundacional de contacto puntual.

| Gate | Estado actual | Evidencia |
|---|---|---|
| Fuentes rectoras y contratos de proveedores | Revisados desde adjuntos | Plan Maestro D05/D09; Directiva DEH §11; contratos API de GeoAlgSpa y Opt; estado de Hybrid, CinEstArt y DinDifMBody. |
| Compilación C23 estricta en el espacio de trabajo | PASS | GCC disponible; 65 checks de `tests/test_contact.c`. |
| ASan/UBSan en el espacio de trabajo Linux | PASS con `ASAN_OPTIONS=detect_leaks=0` | Ejecución instrumentada; 65 checks. LeakSanitizer no se ejecutó por la limitación `ptrace` del contenedor. Las pruebas separadas en AppleClang se registran en la fila de aceptación macOS. |
| Biblioteca C compartida y consumidor C directo | PASS preliminar | Enlace GCC y ejecución: `installed Contact consumer PASS; gap=0.5, Fn=12, jn=6, deltaE=-3.625`; no sustituye instalación CMake macOS. |
| CMake Release y CTest en macOS | PASS | AppleClang 17; `contact_contract` 1/1. Véase `RESULTADOS_CONTACT_H01_MACOS.md`. |
| ASan/UBSan en macOS | PASS | `contact_contract` 1/1 en configuración Debug con sanitizadores. |
| Instalación y consumidor externo | PASS | Paquete CMake instalado y consumidor C externo compilado/ejecutado: `installed Contact consumer PASS; gap=0.5, Fn=12, jn=6, deltaE=-3.625`. |
| Símbolos/carga macOS | PASS | Se enumeraron los cinco símbolos `vmar_contact_*`; `otool -L` muestra la dylib Contact y `libSystem`. |
| Oráculo R independiente | PASS | R 4.6.0: geometría, penalización/fricción, impacto, deslizamiento y contacto separado; salida final `CONTACT-H01 independent R oracle PASS`. |
| SHA-256 del paquete de versión 0.1.0 | Verificado en el paquete entregado | `SHA256SUMS` cubre los archivos de la carpeta fuente y se comprobó después de extraer el ZIP. Se regenerará si cambia cualquier archivo. |

La aceptación nativa y el oráculo independiente se ejecutaron en la máquina del investigador el 14-12-2026. LeakSanitizer no se ejecutó en el espacio de trabajo Linux por la limitación `ptrace`; las puertas macOS de este hito sí pasaron. CONTACT-H01 no equivale al cierre completo de MP-F7. La versión `0.1.0` está preparada para publicación, pero el acto de publicación y la creación de una etiqueta corresponden al autor y aún no se registran aquí.
