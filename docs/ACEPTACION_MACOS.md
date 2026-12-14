# Aceptación local en macOS · CONTACT-H01

La secuencia nativa está agrupada en un único script: Release, CTest, ASan/UBSan, instalación, consumidor CMake externo y revisión de símbolos/carga. Se detiene ante el primer fallo y conserva los logs. No configura otras bibliotecas ni modifica sus carpetas. La evidencia debe escribirse en una ruta nueva.

## Terminal · macOS

Después de extraer el ZIP y confirmar `shasum -a 256 -c SHA256SUMS`:

```bash
ROOT="/Users/rubenmorevalencia/Desktop/vMAR_Proyecto"
CONTACT="$ROOT/vMAR.Contact"
EVIDENCIA="$ROOT/Validacion_vMAR_Contact_H01"

if [ -e "$EVIDENCIA" ]; then
  echo "Ya existe $EVIDENCIA; no se modificará."
  exit 2
fi
"$CONTACT/scripts/validate_macos.sh" "$CONTACT" "$EVIDENCIA"
```

**Resultado esperado:** `CONTACT-H01 contract PASS: 65 checks`, CTest Release y ASan/UBSan 1/1, `installed Contact consumer PASS` y al final `CONTACT-H01 native macOS gates PASS`. El ejecutable debe informar `gap=0.5`, `Fn=12`, `jn=6` y `deltaE=-3.625`. Si falla una puerta, detenerse allí y compartir la salida junto con el nombre del log señalado.

El proyecto no establece `MACOSX_DEPLOYMENT_TARGET`; se añadirá solo si las herramientas y el proyecto confirman la compatibilidad requerida.

## RStudio · oráculo independiente

Solo después de pasar las puertas nativas, en RStudio selecciona la raíz de `vMAR.Contact` y ejecuta:

```r
source("reference/run_in_RStudio_CONTACT_H01.R", encoding = "UTF-8")
```

**Resultado esperado:** `CONTACT-H01 independent R oracle PASS`. Usa R base; no carga la biblioteca C.

## Cierre

Las salidas entregadas para CONTACT-H01 quedaron registradas en [`RESULTADOS_CONTACT_H01_MACOS.md`](RESULTADOS_CONTACT_H01_MACOS.md) y en [`ESTADO_ACEPTACION.md`](ESTADO_ACEPTACION.md). Al cambiar cualquier documento, vuelve a verificar `shasum -a 256 -c SHA256SUMS` en la carpeta actualizada. No se declara ningún gate aprobado sin salida ejecutada en el equipo y revisión correspondientes.
