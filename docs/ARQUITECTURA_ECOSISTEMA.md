# Arquitectura y dependencias de vMAR.Contact

## Responsabilidad y flujo de datos

```mermaid
flowchart TD
    GEO["vMAR.GeoAlgSpa: geometría general"] --> CONTACT["vMAR.Contact: proximidad primitiva, ley e impulso"]
    DYN["vMAR.DinDifMBody: velocidades y masas efectivas"] --> CONTACT
    KIN["vMAR.CinEstArt: cinemática del punto, si aplica"] --> DYN
    HYB["vMAR.Hybrid: orden de eventos, si aplica"] -. "orquesta" .-> CONTACT
    CONTACT --> OUT["fuerzas o impulsos y balances"]
```

Contact calcula gaps firmados para esfera–esfera y esfera–plano. Para formas más complejas consume separación y base local por contrato; GeoAlgSpa conserva las operaciones geométricas generales. CinEstArt y DinDifMBody producen cinemática y dinámica; Contact impone su ley física; Hybrid gestiona el orden de eventos cuando una aplicación lo requiere. vMAR sigue siendo el integrador. No hay detector de colisiones de mallas ni simulador global dentro de Contact.

## Lectura de proveedores a partir de las fuentes adjuntas

| Proveedor | Revisión y estado observado en fuentes | Papel previsto | Uso en CONTACT-H01 |
|---|---|---|---|
| vMAR.NumAlg | 1.3.0, HEAD `3f358526315363b17569ae3a00ba37a810f92695`; aceptación macOS documentada; no se encontró etiqueta local en el ZIP. El ZIP muestra scripts de validación modificados. | Álgebra general | No dependencia directa: H01 opera sobre coordenadas escalares del contacto. |
| vMAR.GeoAlgSpa | 1.0.0 publicada, commit de referencia `1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804`. ZIP incluye 1.1.0, HEAD `9878495abdc870ff5e5b2cc1cba884a967524706`, sin tag y con scripts de validación modificados; 1.1.0 reporta aceptación macOS. Su lock conserva NumAlg 1.2.0, commit `695af3e311f42e9b931d9541d01bc447bd61f5cf`. | Geometría general, marcos y transformaciones | Proveedor opcional para geometrías distintas a las primitivas de H01; no enlazado. |
| vMAR.Opt | 0.1.0 candidata, HEAD `54ebbf9abd595889d16fd2b2c8ea7742b92748c6`, sin tag y checkout limpio en ZIP; estado informa OPT-H01 aceptado localmente, sin release. Lock fija NumAlg 1.3.0 candidato, commit `3f358526315363b17569ae3a00ba37a810f92695`. | Optimización general acotada | No enlazada: la API OPT-H01 no resuelve complementariedad ni cono de fricción. |
| vMAR.Hybrid | 0.1.0 candidata, HEAD `b3ee0bc555e9d5304fe50f42b21b1d0a74d2ce23`, sin tag; estado informa H01 aceptado localmente. | Eventos, guardas y reinicios | Orquestación opcional por el consumidor; no requisito de la ley puntual. |
| vMAR.CinEstArt | 1.2.0 candidata, HEAD `98b84b5c3b05b31444662ef6b37b267395c1b116`; el ZIP contiene scripts modificados. README declara gates C23/Python/R pasados para CIN-H02. | Cinemática del punto | Proveedor anterior opcional; no enlazado por H01. |
| vMAR.DinDifMBody | 1.1.0 candidata, HEAD `4dbb4ee3deb527c42aaaa7531df1def4d53693d3`; ZIP contiene scripts modificados. C23/R PASS comunicado; Python y consolidación final pendientes. | Campo físico, velocidad y masas efectivas | Datos de entrada; H01 no integra ni reconstruye la dinámica. |

Los hashes HEAD de ZIP son revisiones del snapshot adjunto, no prueba de publicación ni de estado actual en el Mac o en GitHub. Los commits de referencia publicados y la aceptación local son campos distintos. Contact no convierte revisiones candidatas en releases.

## Decisión de dependencias

D05 propone GeoAlgSpa y Opt como proveedores de Contact; DEH §11 mantiene esa relación y admite composición con CinEstArt, DinDifMBody y Hybrid. Contact implementa dos distancias firmadas de forma analítica y no enlaza bibliotecas en H01. Para geometrías generales consume datos por contrato, sin imponer a la vez el lock GeoAlgSpa/NumAlg 1.2.0 y el lock Opt/NumAlg 1.3.0; tampoco fuerza a Opt a resolver una clase de problema que su contrato actual no cubre. La matriz ejecutable se revisará cuando una tarea requiera un adaptador concreto.
