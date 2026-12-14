# Registro de cambios

## 0.1.0 · versión inicial de CONTACT-H01

- Implementa CONTACT-H01 para fuerza compliant puntual y resolución impulsiva Newton–Coulomb.
- Declara SI, convención de separación/velocidad, masa inversa diagonal, tolerancias y errores.
- Incluye API C23, CMake instalable, consumidor externo C, geometría esfera–esfera/esfera–plano, 65 checks contractuales y oráculo analítico independiente en R base.
- Dependencias de cálculo: libc/libm; providers geométrico y mecánico por datos de contrato. No se fuerza Opt, GeoAlgSpa ni cambios en NumAlg.
- Aceptación nativa macOS (Release, CTest, ASan/UBSan, instalación, consumidor y símbolos/carga) y oráculo independiente R aprobados; ver `docs/RESULTADOS_CONTACT_H01_MACOS.md`.
- Versión inicial preparada para publicación por el autor. La carpeta aún no está publicada ni etiquetada en GitHub; esta nota no afirma que exista una release remota.
