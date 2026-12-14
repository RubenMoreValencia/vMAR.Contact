# Oráculos independientes y contrato CONTACT-H01

`reference/run_in_RStudio_CONTACT_H01.R` recalcula los dos modelos con R base y fórmulas independientes. No carga, enlaza ni invoca el código C.

## Referencia de penalización regularizada

Con `gap=-0.01 m`, `vn=-0.2 m/s`, `vt=(1,0) m/s`, `k=1000 N/m`, `c=10 N·s/m`, `mu=0.5` y `vs=0.1 m/s`:

- penetración `0.01 m`;
- fuerza normal `12 N`;
- fuerza tangencial `(-6/sqrt(1.01),0) N`;
- energía elástica `0.05 J`;
- potencia tangencial no negativa.

## Referencia impulsiva

Con `wn=0.5 kg^-1`, `wt=1 kg^-1`, `vn=-2 m/s`, `vt=(1,0.5) m/s`, `e=0.5` y `mu=0.4`:

- `jn=6 kg·m/s`, `jt=(-1,-0.5) kg·m/s`;
- velocidad posterior `(vn,vt)=(1,0,0) m/s`;
- energías `T_before=4.625 J`, `T_after=1 J`, `deltaT=-3.625 J`;
- residuo normal y exceso del disco de fricción cercanos a cero.

Un segundo caso lleva el impulso tangencial al borde de Coulomb (`mu=0.25`, `vt=(10,0)`), resultando `jt=(-1.5,0)` y velocidad tangencial posterior `(8.5,0) m/s`.

Estas referencias verifican la implementación bajo los supuestos diagonales declarados; no constituyen un oráculo para múltiples contactos ni una certificación general de estabilidad física.
