# 🐚 UVash - Unix Shell Implementation

## Descripción general
**UVash** es un intérprete de comandos interactivo desarrollado en C. Este proyecto emula el comportamiento de shells tradicionales de Unix (como `bash` o `sh`), proporcionando una interfaz para la ejecución de comandos del sistema, gestión de procesos y redirección de entrada/salida.

Este proyecto ha sido desarrollado como parte de la asignatura de **Estructura de Sistemas Operativos (ESO)**, con el objetivo de aplicar directamente conceptos de arquitectura de sistemas y llamadas al sistema del estándar POSIX.

## Funcionalidades Principales

* **Modos de Ejecución:**
  * **Interactivo:** Ciclo de lectura y ejecución continua mediante el prompt `UVash> `.
  * **Batch:** Lectura y ejecución automatizada de comandos a partir de un archivo de texto.
* **Comandos Integrados (Built-ins):** Implementación propia de los comandos `cd` (cambio de directorio mediante `chdir()`) y `exit`.
* **Ejecución de Procesos:** Creación y gestión de procesos hijos mediante la familia de funciones `fork()` y `execvp()` para invocar programas binarios definidos en la variable de entorno `PATH`.
* **Redirección de Salida (`>`):** Capacidad para redirigir la salida estándar (`stdout`) y la salida de errores (`stderr`) hacia archivos locales utilizando `dup2()`.
* **Ejecución en Paralelo (`&`):** Soporte para lanzar múltiples comandos simultáneamente. La shell es capaz de crear un proceso hijo por cada comando y sincronizar su finalización mediante `waitpid()`.

## Arquitectura y Tecnologías
* **Lenguaje:** C
* **APIs del Sistema:** Estándar POSIX
* **Gestión de Memoria:** Manejo dinámico de cadenas de texto y parseo de argumentos mediante punteros (`strsep`, `getline`).
* **Manejo de Errores:** Sistema unificado de captura de errores para garantizar que la shell siga operando frente a comandos inválidos o fallos de ejecución.

## Compilación y Uso

El proyecto incluye directivas estrictas de compilación para asegurar la calidad del código.

**1. Compilar el código fuente:**
\`\`\`bash
gcc -o UVash UVash.c -Wall -Werror
\`\`\`

**2. Modo Interactivo:**
\`\`\`bash
./UVash
UVash> ls -la /tmp
\`\`\`

**3. Modo Batch:**
\`\`\`bash
./UVash script.txt
\`\`\`

## Autor
* **[robjime](https://github.com/robjime)** ```
