# Especificación de vMAR.Contact · MP-F7 / SPEC-09 · CONTACT-H01

## 1. Propiedad funcional

Contact calcula la proximidad analítica de dos formas primitivas (esfera–esfera o esfera–plano) y evalúa sus leyes. Para geometrías más complejas recibe del consumidor separación, base local, velocidades y masas efectivas. El consumidor conserva la propiedad del modelo global, de la detección de candidatos y de la organización de varios contactos.

El Plan Maestro sitúa `Contact` en MP-F7 y le atribuye geometría de proximidad y leyes de contacto, con eventos a cargo de Hybrid. La Directiva DEH, §11, enumera contacto, fricción, impulsos, restricciones, complementariedad y balance; señala GeoAlgSpa y Opt como relaciones propuestas, y CinEstArt, DinDifMBody y Hybrid como composición. Las fuentes adjuntas no incluyen una especificación técnica completa de SPEC-09; H01 congela por ello un subconjunto físico explícito, contrastable y sin solver general.

## 2. Operaciones H01

### 2.1 Proximidad de formas primitivas

Para dos esferas de centros `c_A,c_B` y radios no negativos `r_A,r_B`, calcula `n=(c_B-c_A)/||c_B-c_A||`, `g=||c_B-c_A||-r_A-r_B` y los puntos de superficie `p_A=c_A+r_A*n`, `p_B=c_B-r_B*n`. Centros coincidentes se rechazan porque no determinan una normal única.

Para una esfera con centro `c`, radio `r` y un plano orientado por punto `p_0` y normal `n`, normaliza `n`, calcula `s=(c-p_0)·n`, `g=s-r`, `p_A=c-s*n` y `p_B=c-r*n`. La dirección del plano define el semiespacio permitido; el resultado conserva la normal orientada aun si existe penetración.

### 2.2 Ley continua regularizada

Para un único contacto puntual con separación firmada `g`, velocidad normal relativa `v_n` (positiva al separarse), velocidad tangencial `v_t ∈ R²`, rigidez `k`, amortiguamiento `c`, fricción `mu` y velocidad de regularización `v_s > 0`:

- Activación: `g <= g_tol`.
- Penetración: `delta = max(0, -g)`.
- Fuerza normal: `F_n = max(0, k*delta - c*v_n)`.
- Fricción tangencial: `F_t = -mu*F_n*v_t/sqrt(||v_t||² + v_s²)`.
- Energía elástica: `E = 0.5*k*delta²`.
- Potencia tangencial disipada: `D = -F_t·v_t >= 0`.

La ley no ejerce tracción normal y no modela fricción estática exacta. `v_s` regulariza la ley cinética cerca de velocidad tangencial cero.

### 2.3 Impulso de impacto puntual

El consumidor entrega velocidades y masas efectivas inversas en la base local del contacto. El operador de masa inversa se supone diagonal: `W = diag(w_n, w_t, w_t)`, con `w_n,w_t > 0`. Para `g <= g_tol` y `v_n < 0`:

- `j_n = -(1+e)*v_n/w_n`, con restitución `e ∈ [0,1]`.
- Impulso tangencial libre: `j_t^free = -v_t/w_t`.
- `j_t` es la proyección radial de `j_t^free` sobre el disco `||j_t|| <= mu*j_n`.
- `v_n^+ = v_n + w_n*j_n`; `v_t^+ = v_t + w_t*j_t`.
- Energía cinética: `T = 0.5*(v_n²/w_n + ||v_t||²/w_t)`.

Para separación `g > g_tol` no se aplica impulso. Si `g < -g_tol`, se devuelve `ERR_PENETRATION`: esta operación no proyecta posiciones. Contacto cerrado con velocidad normal separadora no recibe impulso normal.

La ley normal satisface `j_n >= 0`, `r_n = v_n^+ + e*v_n >= 0` y `j_n*r_n = 0` bajo las hipótesis declaradas. La fricción satisface `||j_t|| <= mu*j_n` y selecciona el impulso de máxima disipación para el operador diagonal declarado. No certifica unicidad de un problema multicontacto.

## 3. Requisitos y contratos verificables

| ID | Requisito | Criterio de prueba |
|---|---|---|
| CON-H01-01 | Geometría de proximidad de formas analíticas básicas | gaps firmados, normales y puntos de superficie para esfera–esfera y esfera–plano |
| CON-H01-02 | Separación, velocidad y dimensiones de tangente explícitas | dos componentes tangenciales independientes; unidades SI en nombres y documentos |
| CON-H01-03 | Ley continua unilateral con penalización Kelvin–Voigt | referencia analítica para compresión, separación e inactividad |
| CON-H01-04 | Fricción continua regularizada | acotamiento por `mu*F_n`, disipación no negativa y caso `v_t=0` |
| CON-H01-05 | Impacto de Newton con masa inversa diagonal | casos restitución cero, intermedia y uno |
| CON-H01-06 | Fricción impulsiva de Coulomb | casos de adherencia y deslizamiento en el disco |
| CON-H01-07 | Balance y complementariedad reportados | energía antes/después, residual normal y exceso de cono |
| CON-H01-08 | Errores y resultados atómicos | valores no finitos, parámetro inválido, rango, alias, geometría degenerada y penetración |
| CON-H01-09 | Instalación CMake consumible | consumidor externo contra paquete instalado |
| CON-H01-10 | Independencia del integrador y motores | sin integración, mallas, detector global, planificación ni cambio de proveedor |

## 4. Entradas, unidades y tolerancias

Todas las magnitudes usan SI: separación en m; velocidad en m/s; rigidez en N/m; amortiguamiento en N·s/m; fuerza en N; impulso en kg·m/s; energía en J; potencia en W. Fricción y restitución son adimensionales. La tolerancia de separación se declara en metros y debe ser finita y no negativa.

El eje normal se orienta de la superficie A hacia B según convención del consumidor; `v_n > 0` significa separación. Las componentes tangenciales se miden en una base ortonormal diestra, entregada por la composición geométrica. Para las leyes, gap y base pueden proceder de la geometría primitiva H01 o de un proveedor externo. `w_n` y `w_t` son entradas del modelo y deben corresponder a la misma escala/unidades.

## 5. Errores y estabilidad numérica

La API valida punteros, solapamiento entrada/salida, finitud, parámetros físicos y rango representable en binary64. Todas las salidas se preparan temporalmente y se copian solo con `VMAR_CONTACT_OK`. No hay asignación dinámica, estado global, workspace externo ni VLA. Intermedios extendidos se verifican antes de convertir a `double`; una salida no representable devuelve `ERR_RANGE`.

El contrato no fuerza tolerancias universales para el sistema físico. Los tests comparan identidades analíticas con tolerancias explícitas y verifican desigualdades físicas en los casos construidos.

## 6. Exclusiones y trabajo posterior

H01 no incluye mallas, detector de colisión global ni múltiples contactos; contacto rígido simultáneo; solver LCP/MLCP o cono global; articulaciones/Jacobianos; proyectores posicionales; DAE; eventos híbridos; integración temporal; contacto continuo exacto; ni optimización general. El integrador pertenece a vMAR, guardas/eventos a Hybrid, dinámica/masas efectivas a DinDifMBody, cinemática a CinEstArt y geometría general a GeoAlgSpa. Opt se incorporará solo ante un problema de optimización compatible y una necesidad documentada.
