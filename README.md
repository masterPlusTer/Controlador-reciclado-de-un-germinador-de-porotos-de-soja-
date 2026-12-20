Panel recuperado XIAO-DYJ_003 · TM1628A

Recuperamos esta placa para reutilizarla como panel de la incubadora. Tiene tres dígitos de siete segmentos con puntos decimales, cuatro LED rojos y cuatro pulsadores. La placa lleva las inscripciones XIAO-DYJ_003 y 20171020 V1.0. Queda por documentar de qué aparato salió.

Identificamos el TM1628A de Titan Micro por la inscripción del chip de 28 patas. Seguimos las pistas del reverso y probamos el panel con Arduino, sin bibliotecas externas. El TM1628A refresca el display y escanea las teclas. El Arduino consulta los botones por DIO y decide qué hacer con cada pulsación.

Conexión probada con Arduino de 5 V

Mirando el frente, con el conector blanco abajo a la izquierda y los cables saliendo hacia la izquierda, contá desde el botón K3 hacia el borde inferior.

Cable

Señal

Arduino

Función

1

DIO

D2

Datos en ambos sentidos

2

CLK

D3

Reloj

3

STB

D4

Selección del controlador

4

VCC

5V

Alimentación

5

GND

GND

Masa

Mapa obtenido en las pruebas

Usamos el modo 0x03 y el monitor serie a 115200 baudios. Al activar el mismo bit en todos los grupos, los tres dígitos encendieron el mismo segmento. Los LED comparten esas máscaras en su propio grupo.

Bit

0

1

2

3

4

5

6

Segmento

G

C

D

B

F

A

E

Máscara

0x01

0x02

0x04

0x08

0x10

0x20

0x40

Para leer las teclas enviamos 0x42 y recibimos cinco bytes. Los índices empiezan en 0. Cada LED se identifica por el botón que tiene al lado.

Botón

Lectura en C++

Máscara del LED vecino

K1

teclas[2] & 0x01

0x10

K2

teclas[2] & 0x08

0x20

K3

teclas[1] & 0x01

0x04

K4

teclas[3] & 0x01

0x40

Pendiente de confirmar

Mostrar 123 para comprobar las direcciones propuestas de izquierda a derecha (4, 2, 0) y probar los cuatro LED por separado en la dirección 6.

Localizar los puntos decimales. Se vieron al arrancar con toda la memoria en 0xFF, pero no aparecieron en ninguno de los diez pasos individuales.
