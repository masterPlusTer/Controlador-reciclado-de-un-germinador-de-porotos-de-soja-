
## El germinador de porotos de soja
<img width="165" height="165" alt="image" src="https://github.com/user-attachments/assets/22dd8f61-7af3-47b7-9937-1025f7d7f7cd" />

Estaba tirado en casa y me dio por abrirlo a ver si se podia recuperar algo.


## Panel recuperado XIAO-DYJ_003 · TM1628A

  
<img width="1080" height="1440" alt="image" src="https://github.com/user-attachments/assets/5c9f8a84-4a6c-460a-8952-17d82acb2a62" />
<img width="1080" height="1440" alt="image" src="https://github.com/user-attachments/assets/54675f1a-8454-4be8-b125-26d9f58b6590" />


He recuperado esta placa para reutilizarla como panel para una incubadora casera. Tiene tres dígitos de siete segmentos con puntos decimales, cuatro LED rojos y cuatro pulsadores. La placa lleva las inscripciones XIAO-DYJ_003 y 20171020 V1.0.

he identificado el TM1628A de Titan Micro por la inscripción del chip de 28 patas. 

<img width="1080" height="1440" alt="image" src="https://github.com/user-attachments/assets/2e142d01-ae48-4d3d-9712-c951edbdd728" />

Con ayuda de chatgpt seguimos las pistas del reverso y probamos el panel con Arduino, sin bibliotecas externas. El TM1628A refresca el display y escanea las teclas. El Arduino consulta los botones por DIO y decide qué hacer con cada pulsación.


## Conexión probada con Arduino de 5 V

<img width="1340" height="1210" alt="image" src="https://github.com/user-attachments/assets/e6e8a2d1-1628-48d3-9bf9-241f3db4641e" />

Mirando el frente, con el conector blanco abajo contar desde el botón K3 hacia afuera.

| Cable | Señal | Arduino | Función |
|---|---|---|---|
| 1 | DIO | D2 | Datos en ambos sentidos |
| 2 | CLK | D3 | Reloj |
| 3 | STB | D4 | Selección del controlador |
| 4 | VCC | 5V | Alimentación |
| 5 | GND | GND | Masa |

## Mapa obtenido en las pruebas

Usamos el modo `0x03` y el monitor serie a 115200 baudios. Al activar el mismo bit en todos los grupos, los tres dígitos encendieron el mismo segmento. Los LED comparten esas máscaras en su propio grupo.

| Bit | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|---|
| Segmento | G | C | D | B | F | A | E |
| Máscara | `0x01` | `0x02` | `0x04` | `0x08` | `0x10` | `0x20` | `0x40` |

Para leer las teclas enviamos `0x42` y recibimos cinco bytes. Los índices empiezan en 0. Cada LED se identifica por el botón que tiene al lado.

| Botón | Lectura en C++ | Máscara del LED vecino |
|---|---|---|
| K1 | `teclas[2] & 0x01` | `0x10` |
| K2 | `teclas[2] & 0x08` | `0x20` |
| K3 | `teclas[1] & 0x01` | `0x04` |
| K4 | `teclas[3] & 0x01` | `0x40` |

## Pendiente de confirmar

- Mostrar `123` para comprobar las direcciones propuestas de izquierda a derecha (`4, 2, 0`) y probar los cuatro LED por separado en la dirección `6`.
- Localizar los puntos decimales. Se vieron al arrancar con toda la memoria en `0xFF`, pero no aparecieron en ninguno de los diez pasos individuales.


## sobre el germinador


Este aparato ha sido muy popular hace algunos años, por lo cual no serìa raro encontrarlo por ahi en algùn local de venta de segunda mano o similar, y ahora ya sabemos que cuenta con un controlador con display y botones perfectamente funcional y facil de adaptar a cualquier proyecto de electronica. 



