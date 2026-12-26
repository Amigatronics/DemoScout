DemoScout 1.0
La demoscene en tu Amiga, a un clic


¿QUÉ ES?
DemoScout es un DESCARGADOR y un REPRODUCTOR de demos en un solo programa.

Busca demos de Amiga en Internet, las descarga, las descomprime y te las
pone. Sin descomprimir nada a mano ni configurar nada: eliges una demo, le
das a Play y la ves.

Puede ponerla de dos maneras, y tú eliges:

* NATIVO: la demo funciona directamente en tu Amiga, con su propio hardware
  y a pantalla completa, como la pensaron sus autores.
* EMULACIÓN: la demo funciona dentro de DemoScout, en un Amiga 500 o un
  Amiga 1200 emulado, en la ventana del reproductor o a pantalla completa.
  El Workbench sigue vivo, así que puedes disfrutar de las demos mientras
  trabajas.

Con Auto, DemoScout elige la manera para cada demo.

No es un lanzador de WHDLoad ni lo necesita. No lleva demos dentro: se
descargan de los enlaces públicos que recoge pouet.net y todas son de sus
autores.


QUÉ NECESITAS
- AmigaOS 3.0 o posterior y un procesador 68020 o superior
- Workbench en tarjeta gráfica (RTG), de 15 bits o más
- Conexión a Internet (cualquier pila TCP/IP)
- AmiSSL 6.1 o posterior (el instalador la puede descargar)

RECOMENDADO: un PiStorm. No es obligatorio, pero es la mejor manera de
disfrutar de DemoScout, porque la emulación pide un procesador muy rápido.
Incluso con una Raspberry Pi 3A+, en un A1200, las demos que hemos medido van
de media sobre el 97 %; solo se ralentizan las escenas más pesadas. Con Pi 4
o CM4 hay más margen.

Sin PiStorm también puedes buscar, descargar y ver demos en modo nativo. En
aceleradoras clásicas la emulación irá demasiado lenta.

Opcional:
- Un Kickstart 1.3, para las demos de Amiga 500
- AHI, para oír las demos emuladas por una tarjeta de sonido
- XPK, que necesitan algunas demos antiguas
El instalador también puede descargar AHI y XPK.


INSTALACIÓN
Doble clic en Install y sigue los pasos. Mira qué tiene tu Amiga y ofrece
descargar lo que falte.

KICKSTART: DemoScout no lleva ninguno, porque tienen derechos de autor. Para
las demos de Amiga 1200 usa el de tu propio Amiga. Para las de Amiga 500,
copia tu Kickstart 1.3 al cajón ROMs, con cualquier nombre. Sin él, esas
demos se emulan en un Amiga 1200: van más lentas y algunas se ven mal.


BUSCAR DEMOS
- Nuevas: lo último para Amiga, actualizado desde pouet.net
- Buscar: por título, grupo o party, y por años
- Guardadas: las que ya te has descargado, ordenadas por descarga, título,
  grupo o año
- Lista: tus propias listas
- Filtros: AGA, OCS/ECS, PPC, demos, intros y otros
- Captura, grupo, party, fecha, votos y créditos de cada demo
- Favoritas: pulsa la estrella
- Descargas ordenadas en cajones por grupo y demo
- Descomprime ZIP, LHA y DMS, y lee discos ADF


VER DEMOS
- Reproductor con pantallita LCD y scanlines opcionales
- Pantalla completa para las demos emuladas
- Mini reproductor: una tira pequeña con la imagen plegable, para tener una
  demo en una esquina
- Listas en orden o al azar, con límite de tiempo si quieres. DemoScout
  descarga lo que falte y las pone una detrás de otra
- Medidor de velocidad de la emulación
- Sonido por Paula o AHI en la emulación

Demos para AGA y OCS/ECS: pulsa la etiqueta de la máquina que quieras antes
de darle a Play.

DISCOS DE ARRANQUE: muchas demos son discos que arrancan solos. En emulación
se ven sin más. En nativo, DemoScout graba el disco en un disquete de verdad
en DF0: y reinicia el Amiga desde él. Siempre pregunta antes. Se borra todo
lo que haya en ese disquete, y lo que no hayas guardado se pierde al
reiniciar. También puedes guardar el ADF, por ejemplo para una Gotek.

Teclas:
Return o espacio: poner o parar
Cursor arriba/abajo: demo anterior o siguiente de la lista
F: pantalla completa (emulación)
N: siguiente demo
Esc: parar la demo o salir de la pantalla completa


CONVIENE SABER
- En nativo la demo se queda con todo el Amiga. Algunas antiguas no lo
  devuelven o se cuelgan. Guarda antes tu trabajo.
- El procesador emulado es un 68020 sin FPU. Las demos que piden 68040 o
  68060 solo van en nativo, en un Amiga que lo tenga.
- En emulación solo se usa el primer disco, así que las demos de varios
  discos pueden pararse cuando pidan el siguiente.
- Si usas el wifi del PiStorm, déjalo conectado mientras ves demos en
  emulación. En nuestras pruebas, sin conexión había un tirón corto cada
  minuto.
- Las demos PowerPC de verdad necesitan un PowerPC con WarpOS. PiStorm
  todavía no lo emula.


CÓMO INFORMAR DE UN FALLO
1. En Preferencias, pon "Registro de fallos" en Sí.
2. Pon en Emulación la demo que falla y déjala dos o tres minutos, o hasta
   que pase la parte que va mal. Luego párala.
3. Manda el archivo que lleva su nombre, del cajón Logs de DemoScout, a
   amigatronics@amigatronics.com y cuéntanos qué has visto.

El registro lleva la demo, tu procesador, el Kickstart, el tamaño de la
pantalla y la velocidad de la emulación. No apunta nada personal, y DemoScout
nunca envía nada solo. Si el fallo es en nativo, escríbenos con el nombre de
la demo y tu modelo de Amiga.


ACTUALIZACIONES, IDIOMAS Y SKINS
DemoScout avisa cuando hay una versión nueva y la puede instalar desde
Preferencias. Se conservan tus demos, listas y ajustes.

Idiomas: inglés, español, alemán, italiano, francés, catalán, gallego,
euskera y polaco. Son archivos de texto, igual que las skins, así que
puedes hacer los tuyos.


CRÉDITOS
DemoScout, de Isra Ortuño (Gogeta) - Amigatronics, escrito con la ayuda de
Claude (IA de Anthropic).

Betatesters: Tolki3n, Oscar Raventos

Datos, capturas y créditos de las demos: pouet.net
El emulador, DemoUAE, se basa en E-UAE, de Bernd Schmidt, Richard Drummond y
muchos más.
También lleva: stb_image de Sean Barrett, xDMS y las letras Exo 2 y Orbitron
(licencia SIL Open Font).

Y gracias a todos los demosceners. Sin vosotros no habría nada que ver.


LICENCIA
Software libre, con la Licencia Pública General de GNU, versión 2. Sin
garantía de ningún tipo. El código fuente completo de DemoScout y DemoUAE
está en https://github.com/Amigatronics/DemoScout


CONTACTO
amigatronics@amigatronics.com
https://amigatronics.com (español)
https://en.amigatronics.com (inglés)

Si te gusta DemoScout, puedes invitarnos a un café:
https://ko-fi.com/amigatronics
