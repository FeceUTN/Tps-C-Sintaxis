Parte teorica:

1. El proceso de compilacion esta formado por dos partes:
  a. El analisis: Que a partir del programa fuente crea una representacion intermedia.Esta formado por:   

      Analisis lexico: Detecta elementos basicos del programa fuente, por ejemplo identificadores, palabras reservadas, constantes, etc. 
                      Se ocupa de los lenguajes regulares que forman parte del lenguaje. Entran caracteres y salen tokens.

      Analisis sintactico: Trabajan con los tokens del analisis lexico. Conoce la sintaxis del lenguaje de programacion y podra determinar si las construcciones son correctas,
                          pero no podra saber si el programa en totalidad es sintacticamente correcto. El encargado de realizar esto es el parser, y a medida que sean reconocidas las estructuras semanticas, 
                          el parser llama a las rutinas semanticas que realizaran el analisis semantico.

      Analisis semantico: Hace la verificacion de tipos, para que cada operador trabaje sobre operandos permitidos segun la especificacion del lenguaje de programacion. 
                          Las rutinas semanticas chequean la semantica estatica de cada construccion y si es correcta se encargan de la traduccion.

  b.La sintesis: Que a partir de esa representacion intermedio contruye el programa objeto

Las fases que interactuan con la tabla de simbolos son:
                          El analisis léxico: El Scanner puede consultarla para distinguir si un identificador es una palabra reservada o para almacenar identificadores nuevos. 
                          El analisis semántico: Se utiliza para verificar las reglas sensibles al contexto que la gramática no puede controlar, 
                                                  como asegurar que una variable haya sido declarada antes de su uso.

2. El concepto de namespace en c funciona por bloques, lo que permite usar el mismo nombre para distintas variables que estan en bloques diferentes, la tabla de simbolos es la encargada de organizarlo,
ya que el scanner no entiende del contexto y las rutinas semanticas deben revisar la tabla y decidir de que variable se trata segun donde se encuentra. Ej:

```c
int main(){
  int a;
    { 
      char a[20];    
    }
    { 
      struct { int x; } a; 
    }
}
```

3. Un Makefile es un archivo de texto que describe cómo construir (compilar, linkear, limpiar, etc.) un proyecto a partir de sus fuentes, usando la herramienta make.
Estructura básica de un Makefile:

```
objetivo: dependencias
<TAB>comando 1
<TAB>comando 2
```
Donde:
- objetivo (target): lo que quiero construir (un ejecutable, un .o, o una “tarea” como clean).
- dependencias: archivos de los que depende el objetivo (códigos fuente, headers, otros .o).
- comandos: lo que make va a ejecutar si las dependencias son más nuevas que el objetivo.
Parámetros/elementos típicos de un Makefile en C:
- Targets: por ejemplo all, main, clean, lib, etc.
- Dependencias: nombres de archivos (main.o, funciones.o, funciones.h, etc.).
- Variables:
  - CC: compilador, ej. gcc
  - CFLAGS: flags de compilación, ej. -Wall -Wextra -g
  - otras que se necesiten (OBJ, SRC, LDFLAGS, etc.).
- Macros automáticas (internas de make):
  - $@: nombre del target actual.
  - $^: lista de dependencias.
  - $<: primera dependencia.  
- Reglas implícitas / patrones: por ejemplo:

```
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
```

Ejemplo: uso de make para un programa C con varios módulos y una biblioteca propia
Supongamos un programa en C que está compuesto por varios módulos, por ejemplo main.c, modulo1.c y modulo2.c. Cada módulo tiene su archivo de cabecera asociado, como modulo1.h y modulo2.h. Todo esto se compila en un ejecutable llamado app. Además, el programa utiliza una biblioteca estática propia llamada libutil.a, cuya implementación está en util.c y cuyo header es util.h.

```Makefile
# Compilador y flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c11

# Archivos fuente
SRC_MAIN = main.c
SRC_MODS = modulo1.c modulo2.c
SRC_LIB  = util.c

# Archivos objeto
OBJ_MAIN = $(SRC_MAIN:.c=.o)
OBJ_MODS = $(SRC_MODS:.c=.o)
OBJ_LIB  = $(SRC_LIB:.c=.o)

# Ejecutable final
TARGET = app

# Biblioteca estática propia
STATIC_LIB = libutil.a

# Target por defecto: compila todo
all: $(TARGET)

# Cómo construir el ejecutable a partir de objetos y biblioteca
$(TARGET): $(OBJ_MAIN) $(OBJ_MODS) $(STATIC_LIB)
	$(CC) $(CFLAGS) $(OBJ_MAIN) $(OBJ_MODS) -L. -lutil -o $(TARGET)

# Cómo construir la biblioteca estática a partir de sus objetos
$(STATIC_LIB): $(OBJ_LIB)
	ar rcs $(STATIC_LIB) $(OBJ_LIB)

# Regla genérica: compilar cualquier .c a .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Tarea de limpieza
clean:
	rm -f *.o $(TARGET) $(STATIC_LIB)

```

4. Make no compila por sí mismo: sigue instrucciones escritas en el Makefile y ejecuta los comandos necesarios hasta llegar al ejecutable.
Primero, make lee el Makefile y construye el grafo de dependencias: ve qué targets existen (por ejemplo, app, main.o, modulo1.o) y de qué archivos dependen (por ejemplo, main.c, modulo1.c, headers .h, bibliotecas, etc.).
Después, make compara las fechas de modificación de cada archivo. Si una dependencia (por ejemplo un .c o un .h) es más nueva que su target (por ejemplo un .o o el ejecutable), considera que ese target está desactualizado y decide reconstruirlo. Hace este chequeo recursivo: cambiar un .h puede obligar a recompilar varios .c y por lo tanto varios .o.
Luego, cuando detecta que un archivo objeto .o está desactualizado, ejecuta el comando de compilación que figura en el Makefile, usualmente una regla de patrón como:

```bash
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
```

Esto dispara una llamada al compilador del estilo:

```bash
gcc -c archivo.c -o archivo.o
```

En este paso se confeccionan los programas objeto: el compilador toma el código fuente en C (tras pasar por el preprocesador) y genera un archivo objeto .o con código máquina y una tabla de símbolos parcial para ese módulo.
Si hay bibliotecas estáticas definidas en el Makefile, make ejecuta también los comandos para agrupar varios objetos en un archivo .a, por ejemplo:

```bash
ar rcs libmilib.a modulo1.o modulo2.o
```

Finalmente, cuando todos los objetos y bibliotecas necesarias están al día, make ejecuta la regla que construye el ejecutable. Esa regla suele llamar al compilador en modo linkeo, por ejemplo:

```bash
gcc main.o modulo1.o modulo2.o -L. -lmilib -o app
```

En este último paso actúa el linker. El linker toma todos los archivos objeto y las bibliotecas indicadas, resuelve las referencias externas (por ejemplo, una función declarada en un módulo y definida en otro), une las distintas secciones de código y datos, construye la tabla de símbolos global del programa final y genera el archivo ejecutable que el sistema operativo puede cargar y ejecutar.

