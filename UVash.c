#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

// Funcion de error
void imprimir_error() {
    char mensaje_error[30] = "An error has occurred\n";
    fprintf(stderr, "%s", mensaje_error);
}

// Funcion para comandos integrados
int ejecutar_builtins(char **argumentos, int num_argumentos, char *linea_completa) {
    if (strcmp(argumentos[0], "exit") == 0) {
        if (num_argumentos > 1) {
            imprimir_error(); 
        } else {
            free(linea_completa);
            exit(0);
        }
        return 1; 
    }

    if (strcmp(argumentos[0], "cd") == 0) {
        if (num_argumentos != 2) {
            imprimir_error();
        } else {
            if (chdir(argumentos[1]) != 0) {
                imprimir_error(); 
            }
        }
        return 1; 
    }

    return 0; // No es un built-in
}

// Funcion para comandos externos
pid_t lanzar_comando_externo(char **argumentos, char *archivo_redireccion) {
    pid_t pid = fork();

    if (pid == 0) {
        if (archivo_redireccion != NULL) {
            int fd = open(archivo_redireccion, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd == -1) {
                imprimir_error(); 
                exit(1);
            }
            dup2(fd, STDOUT_FILENO);    
            dup2(fd, STDERR_FILENO);
            close(fd); 
        }

        execvp(argumentos[0], argumentos);  
        
        imprimir_error(); 
        exit(1); 
    } else if (pid < 0) {
        imprimir_error(); 
    }
    
    return pid;
}

int main(int argc, char *argv[]) {
    FILE *archivo_entrada = stdin; 
    int es_interactivo = 1;

    // Modo Interactivo o Modo Batch
    if (argc == 2) {
        archivo_entrada = fopen(argv[1], "r");
        if (archivo_entrada == NULL) {
            imprimir_error();
            exit(1);
        }
        es_interactivo = 0;
    } else if (argc > 2) {
        imprimir_error();
        exit(1);
    }

    char *linea = NULL;
    size_t longitud = 0;

    while (1) {
        if (es_interactivo) {
            printf("UVash> ");
            fflush(stdout); 
        }

        if (getline(&linea, &longitud, archivo_entrada) == -1) {
            free(linea); 
            exit(0);    
        }

        // Eliminamos el salto de línea final
        linea[strcspn(linea, "\n")] = 0; 

        char *copia_linea = linea; 
        char *comando_actual;
        
        pid_t pids[100];
        int num_procesos_hijos = 0;
        
        while ((comando_actual = strsep(&copia_linea, "&")) != NULL) {
            
            char *parte_comando = strsep(&comando_actual, ">");
            char *parte_redireccion = comando_actual; 
            char *archivo_redireccion = NULL; 

            if (parte_redireccion != NULL) {
                if (strchr(parte_redireccion, '>') != NULL) { 
                    imprimir_error();
                    continue; 
                }

                char *token_redireccion;
                int contador_redireccion = 0;
                while ((token_redireccion = strsep(&parte_redireccion, " \t")) != NULL) {
                    if (strlen(token_redireccion) > 0) {
                        if (contador_redireccion == 0) archivo_redireccion = token_redireccion;
                        contador_redireccion++;
                    }
                }

                if (contador_redireccion != 1) {
                    imprimir_error();
                    continue;
                }
            }

            char *argumentos[100];
            int num_argumentos = 0;
            char *token_comando;

            while ((token_comando = strsep(&parte_comando, " \t")) != NULL) {
                if (strlen(token_comando) > 0) { 
                    argumentos[num_argumentos++] = token_comando;
                }
            }
            argumentos[num_argumentos] = NULL;

            if (num_argumentos == 0) {
                if (archivo_redireccion != NULL || copia_linea != NULL) {
                    imprimir_error(); 
                }
                continue; 
            }

            if (ejecutar_builtins(argumentos, num_argumentos, linea)) {
                continue;
            }

            pid_t pid = lanzar_comando_externo(argumentos, archivo_redireccion);
            if (pid > 0) {
                pids[num_procesos_hijos++] = pid; 
            }
            
        }

        for (int i = 0; i < num_procesos_hijos; i++) {
            waitpid(pids[i], NULL, 0); 
        }
    }

    return 0; 
}
