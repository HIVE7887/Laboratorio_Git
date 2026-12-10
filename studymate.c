/* StudyMate! - Aplicacion para conseguir apoyo academico confiable.
   Proyecto final de Introduccion al Desarrollo de Software, grupo I-1O.
   Equipo: Ricardo Yamil Morales Espejo (Menu Principal y Buscar Curso o Tutor),
   Angel Mateo Villanueva Curiel (Iniciar Sesion y Preguntas de Apoyo),
   Anakin Emmanuel Reyes Bravo (Seleccionar Materia, Mis Cursos y Promedio),
   Carlos Fernando Irigoyen Varo Cardenas (Imprimir Listado de Usuarios),
   Caleb Isai Vivo Gomez (validacion de pantallas y pruebas).
   Estructura definida en el avance de Clean Code del 22 de noviembre de 2026:
   ocho modulos, cuatro estructuras y principios de Clean Code (nombres
   significativos, funciones pequenas con una sola responsabilidad, sin
   variables globales, validacion de limites y constantes con nombre).
   El programa se compila sin warnings en C89 (modo de Dev-C++) y en C99,
   sin else if, sin returns anticipados y sin banderas. */

#include <stdio.h>
#include <string.h>

#define MAX_USUARIOS 50
#define MAX_CURSOS 50
#define MAX_PREGUNTAS 50
#define MAX_TUTORES 20
#define MAX_MATERIAS 9
#define MAX_VALORACIONES 10

struct Usuario {
	int id;
	char nombre[50];
	char tipo[20];
	char contrasena[30];
};

struct Curso {
	int id;
	char nombre[50];
	char materia[30];
};

struct Pregunta {
	int id;
	int idUsuario;
	char materia[30];
	char descripcion[200];
};

struct Tutor {
	int id;
	char nombre[50];
	char materia[30];
	float valoraciones[MAX_VALORACIONES];
	int totalValoraciones;
	float promedio;
};

/* Limpia lo que queda en el bufer de entrada (el '\n' que deja scanf). */
void limpiarBuffer(void)
{
	int c;
	while ((c = getchar()) != '\n' && c != EOF) {
	}
}

/* Lee un entero. Regresa 1 si se leyo bien, 0 si el usuario escribio
   algo que no es un numero. */
int leerEntero(const char *mensaje, int *valor)
{
	int leido;
	int ok;
	printf("%s", mensaje);
	leido = scanf("%d", valor);
	limpiarBuffer();
	if (leido != 1) {
		printf("Debe escribir un numero entero.\n");
		ok = 0;
	} else {
		ok = 1;
	}
	return ok;
}

/* Lee un numero con decimales. Regresa 1 si se leyo bien, 0 si no. */
int leerFlotante(const char *mensaje, float *valor)
{
	int leido;
	int ok;
	printf("%s", mensaje);
	leido = scanf("%f", valor);
	limpiarBuffer();
	if (leido != 1) {
		printf("Debe escribir un numero.\n");
		ok = 0;
	} else {
		ok = 1;
	}
	return ok;
}

/* Regresa 1 si el nombre no tiene digitos y contiene al menos una letra.
   Las letras con acento y los espacios si se permiten. */
int nombreValido(const char *nombre)
{
	int i;
	int digitos = 0;
	int tieneLetra = 0;
	unsigned char caracter;

	for (i = 0; nombre[i] != '\0'; i++) {
		caracter = (unsigned char)nombre[i];
		if (caracter >= '0' && caracter <= '9') {
			digitos++;
		} else {
			if ((caracter >= 'A' && caracter <= 'Z') ||
			    (caracter >= 'a' && caracter <= 'z') || caracter >= 128) {
				tieneLetra++;
			}
		}
	}
	if (digitos == 0 && tieneLetra > 0) {
		return 1;
	} else {
		return 0;
	}
}

/* Revisa si 'buscado' aparece dentro de 'texto', sin importar si es
   mayuscula o minuscula. Regresa 1 si aparece, 0 si no. */
int contiene(const char *texto, const char *buscado)
{
	int i;
	int j;
	int coincide;
	int encontrado = 0;
	int largoTexto;
	int largoBuscado;
	char letraTexto;
	char letraBuscado;

	largoTexto = strlen(texto);
	largoBuscado = strlen(buscado);
	if (largoBuscado == 0) {
		encontrado = 1;
	} else {
		if (largoBuscado > largoTexto) {
			encontrado = 0;
		} else {
			for (i = 0; i <= largoTexto - largoBuscado; i++) {
				coincide = 1;
				for (j = 0; j < largoBuscado; j++) {
					letraTexto = texto[i + j];
					letraBuscado = buscado[j];
					if (letraTexto >= 'A' && letraTexto <= 'Z') {
						letraTexto = letraTexto + ('a' - 'A');
					}
					if (letraBuscado >= 'A' && letraBuscado <= 'Z') {
						letraBuscado = letraBuscado + ('a' - 'A');
					}
					if (letraTexto != letraBuscado) {
						coincide = 0;
					}
				}
				if (coincide == 1) {
					encontrado = 1;
				}
			}
		}
	}
	return encontrado;
}

/* Busca un usuario por su nombre exacto. Regresa su posicion o -1 si no existe. */
int buscarUsuario(struct Usuario usuarios[], int total, const char *nombre)
{
	int i;
	int pos = -1;
	for (i = 0; i < total; i++) {
		if (strcmp(usuarios[i].nombre, nombre) == 0) {
			pos = i;
		}
	}
	return pos;
}

/* Busca un tutor por su id. Regresa su posicion o -1 si no existe. */
int buscarTutor(struct Tutor tutores[], int total, int id)
{
	int i;
	int pos = -1;
	for (i = 0; i < total; i++) {
		if (tutores[i].id == id) {
			pos = i;
		}
	}
	return pos;
}

/* ---------------- MODULO 3: SELECCIONAR MATERIA ---------------- */

/* Muestra las nueve materias en las que se puede pedir ayuda y guarda la
   elegida. Regresa el id de la materia elegida (1 a 9) y copia su nombre
   en materiaElegida. La opcion Otra permite materias no listadas. */
int seleccionarMateria(char *materiaElegida)
{
	char materias[MAX_MATERIAS][30];
	int i;
	int opcionMateria = 0;
	int idMateria = 0;

	strcpy(materias[0], "Mate Discretas");
	strcpy(materias[1], "Precalculo");
	strcpy(materias[2], "Programacion");
	strcpy(materias[3], "Ingles");
	strcpy(materias[4], "TCOE");
	strcpy(materias[5], "Redes");
	strcpy(materias[6], "Cultura");
	strcpy(materias[7], "Medio Ambiente");
	strcpy(materias[8], "Otra");

	printf("\n¿En qué materias requieres asistencia?\n");
	for (i = 0; i < MAX_MATERIAS; i++) {
		printf("%i. %s\n", i + 1, materias[i]);
	}
	do {
		if (!leerEntero("\nSeleccione una materia:\n", &opcionMateria)) {
			opcionMateria = -1;
		} else {
			if (opcionMateria < 1 || opcionMateria > MAX_MATERIAS) {
				printf("Opcion invalida. Elija entre 1 y %i.\n", MAX_MATERIAS);
				opcionMateria = -1;
			}
		}
	} while (opcionMateria < 1 || opcionMateria > MAX_MATERIAS);
	strcpy(materiaElegida, materias[opcionMateria - 1]);
	idMateria = opcionMateria;
	return idMateria;
}

/* ---------------- MODULO 7: PROMEDIO DE VALORACION DEL TUTOR ---------------- */

/* Promedia las valoraciones recibidas por un tutor. No imprime nada, solo
   calcula y devuelve el valor. Si no hay valoraciones, el promedio es 0. */
float calcularPromedioValoracion(struct Tutor *tutor)
{
	int i;
	float suma = 0;
	float promedio = 0;
	if (tutor->totalValoraciones <= 0 || tutor->totalValoraciones > MAX_VALORACIONES) {
		promedio = 0;
	} else {
		for (i = 0; i < tutor->totalValoraciones; i++) {
			suma = suma + tutor->valoraciones[i];
		}
		promedio = suma / tutor->totalValoraciones;
	}
	tutor->promedio = promedio;
	return promedio;
}

/* ---------------- MODULO 8: IMPRIMIR LISTADO DE USUARIOS ---------------- */

/* Muestra en pantalla el listado de usuarios registrados, tanto tutores
   como estudiantes, con su nombre y tipo. No regresa dato: solo imprime. */
void imprimirListadoUsuarios(struct Usuario usuarios[], int totalUsuarios)
{
	int i;
	if (totalUsuarios == 0) {
		printf("No hay usuarios registrados.\n");
	} else {
		printf("\n===========LISTADO DE USUARIOS==============\n");
		printf("%-5s %-30s %-15s\n", "ID", "Nombre", "Tipo");
		for (i = 0; i < totalUsuarios; i++) {
			printf("%-5i %-30s %-15s\n", usuarios[i].id, usuarios[i].nombre, usuarios[i].tipo);
		}
	}
}

/* ---------------- MODULO 2: INICIAR SESION Y REGISTRO ---------------- */

/* Permite entrar con una cuenta desde "¿ya tienes una cuenta?" o registrar
   un usuario nuevo con su nombre, tipo y contraseña. Regresa 1 si el acceso
   es válido y 0 si no lo es. El usuario que entra queda en usuarioActivo. */
int iniciarSesion(struct Usuario usuarios[], int *total, struct Usuario *usuarioActivo)
{
	int tieneCuenta = 0;
	int accesoValido = 0;
	int pos = -1;
	int opcionTipo = 0;
	char nombreUsuario[50];
	char contrasena[30];
	char tipo[20];
	struct Usuario usuario;

	printf("\n===========BIENVENIDOS A StudyMate!============\n");
	printf("¿Ya tienes una cuenta?\n");
	printf("1. Si, iniciar sesion\n");
	printf("2. No, registrarme\n");
	do {
		if (!leerEntero("\nSeleccione una opcion:\n", &tieneCuenta)) {
			tieneCuenta = -1;
		} else {
			if (tieneCuenta != 1 && tieneCuenta != 2) {
				printf("Opcion invalida.\n");
				tieneCuenta = -1;
			}
		}
	} while (tieneCuenta != 1 && tieneCuenta != 2);

	if (tieneCuenta == 1) {
		nombreUsuario[0] = '\0';
		do {
			printf("Nombre de usuario:\n");
			if (scanf(" %49[^\n]", nombreUsuario) != 1) {
				printf("Nombre invalido.\n");
				limpiarBuffer();
				nombreUsuario[0] = '\0';
			} else {
				limpiarBuffer();
				if (!nombreValido(nombreUsuario)) {
					printf("El nombre no debe tener numeros.\n");
					nombreUsuario[0] = '\0';
				}
			}
		} while (nombreUsuario[0] == '\0');
		contrasena[0] = '\0';
		do {
			printf("Contrasena:\n");
			if (scanf(" %29[^\n]", contrasena) != 1) {
				printf("Contrasena invalida.\n");
				limpiarBuffer();
				contrasena[0] = '\0';
			} else {
				limpiarBuffer();
			}
		} while (contrasena[0] == '\0');
		pos = buscarUsuario(usuarios, *total, nombreUsuario);
		if (pos == -1) {
			printf("El usuario no esta registrado.\n");
			accesoValido = 0;
		} else {
			if (strcmp(usuarios[pos].contrasena, contrasena) == 0) {
				*usuarioActivo = usuarios[pos];
				accesoValido = 1;
			} else {
				printf("Contrasena incorrecta.\n");
				accesoValido = 0;
			}
		}
	} else {
		if (*total >= MAX_USUARIOS) {
			printf("Se ha alcanzado la capacidad maxima de usuarios.\n");
			accesoValido = 0;
		} else {
			nombreUsuario[0] = '\0';
			do {
				printf("Nombre de usuario:\n");
				if (scanf(" %49[^\n]", nombreUsuario) != 1) {
					printf("Nombre invalido.\n");
					limpiarBuffer();
					nombreUsuario[0] = '\0';
				} else {
					limpiarBuffer();
					if (!nombreValido(nombreUsuario)) {
						printf("El nombre no debe tener numeros.\n");
						nombreUsuario[0] = '\0';
					} else {
						if (buscarUsuario(usuarios, *total, nombreUsuario) != -1) {
							printf("Ese nombre ya esta registrado.\n");
							nombreUsuario[0] = '\0';
						}
					}
				}
			} while (nombreUsuario[0] == '\0');
			do {
				printf("Tipo de usuario:\n");
				printf("1. Estudiante\n");
				printf("2. Tutor\n");
				if (!leerEntero("\nSeleccione una opcion:\n", &opcionTipo)) {
					opcionTipo = -1;
				} else {
					if (opcionTipo != 1 && opcionTipo != 2) {
						printf("Opcion invalida.\n");
						opcionTipo = -1;
					}
				}
			} while (opcionTipo != 1 && opcionTipo != 2);
			if (opcionTipo == 1) {
				strcpy(tipo, "Estudiante");
			} else {
				strcpy(tipo, "Tutor");
			}
			contrasena[0] = '\0';
			do {
				printf("Contrasena:\n");
				if (scanf(" %29[^\n]", contrasena) != 1) {
					printf("Contrasena invalida.\n");
					limpiarBuffer();
					contrasena[0] = '\0';
				} else {
					limpiarBuffer();
				}
			} while (contrasena[0] == '\0');
			usuario.id = *total + 1;
			strcpy(usuario.nombre, nombreUsuario);
			strcpy(usuario.tipo, tipo);
			strcpy(usuario.contrasena, contrasena);
			usuarios[*total] = usuario;
			(*total)++;
			*usuarioActivo = usuario;
			printf("Usuario registrado con id %i.\n", usuario.id);
			accesoValido = 1;
		}
	}
	return accesoValido;
}

/* ---------------- MODULO 4: BUSCAR CURSO O TUTOR ---------------- */

/* Busca cursos o tutores a partir del texto escrito en el buscador
   "Buscar curso o tutor..." de la pantalla de Inicio. Regresa el numero
   de coincidencias encontradas. Si no hay coincidencias, regresa 0. */
int buscarCursoOTutor(struct Curso cursos[], int totalCursos, struct Tutor tutores[], int totalTutores, const char *textoBusqueda)
{
	struct Curso resultados[MAX_CURSOS];
	int i;
	int totalResultados = 0;
	int totalCursosEncontrados = 0;
	if (totalCursos == 0 && totalTutores == 0) {
		printf("No hay cursos ni tutores registrados.\n");
	} else {
		for (i = 0; i < totalCursos; i++) {
			if (contiene(cursos[i].nombre, textoBusqueda) || contiene(cursos[i].materia, textoBusqueda)) {
				resultados[totalCursosEncontrados] = cursos[i];
				totalCursosEncontrados++;
				totalResultados++;
			}
		}
		for (i = 0; i < totalCursosEncontrados; i++) {
			printf("Curso: %s (%s)\n", resultados[i].nombre, resultados[i].materia);
		}
		for (i = 0; i < totalTutores; i++) {
			if (contiene(tutores[i].nombre, textoBusqueda) || contiene(tutores[i].materia, textoBusqueda)) {
				printf("Tutor: %s (%s) - Promedio: %.2f\n", tutores[i].nombre, tutores[i].materia, tutores[i].promedio);
				totalResultados++;
			}
		}
		if (totalResultados == 0) {
			printf("No se encontraron coincidencias.\n");
		}
	}
	return totalResultados;
}

/* ---------------- MODULO 5: MIS CURSOS ---------------- */

/* Lista los cursos del usuario y agrega un curso nuevo con la opcion
   "Agregar Curso". Regresa 1 si el curso se agrego y 0 si no fue posible. */
int misCursos(struct Curso cursos[], int *totalCursos)
{
	int i;
	int cursoAgregado = 0;
	int opcion = 0;
	int idMateria = 0;
	char nombreCurso[50];
	char materiaElegida[30];
	struct Curso nuevoCurso;

	if (*totalCursos == 0) {
		printf("No tienes cursos todavia.\n");
	} else {
		printf("\n===========MIS CURSOS==============\n");
		for (i = 0; i < *totalCursos; i++) {
			printf("%i. %s (%s)\n", cursos[i].id, cursos[i].nombre, cursos[i].materia);
		}
	}
	printf("\n¿Agregar un curso?\n");
	printf("1. Si\n");
	printf("2. No\n");
	do {
		if (!leerEntero("\nSeleccione una opcion:\n", &opcion)) {
			opcion = -1;
		} else {
			if (opcion != 1 && opcion != 2) {
				printf("Opcion invalida.\n");
				opcion = -1;
			}
		}
	} while (opcion != 1 && opcion != 2);
	if (opcion == 1) {
		if (*totalCursos >= MAX_CURSOS) {
			printf("Se ha alcanzado la capacidad maxima de cursos.\n");
			cursoAgregado = 0;
		} else {
			nombreCurso[0] = '\0';
			do {
				printf("Nombre del curso:\n");
				if (scanf(" %49[^\n]", nombreCurso) != 1) {
					printf("Nombre invalido.\n");
					limpiarBuffer();
					nombreCurso[0] = '\0';
				} else {
					limpiarBuffer();
				}
			} while (nombreCurso[0] == '\0');
			idMateria = seleccionarMateria(materiaElegida);
			printf("Materia elegida: %s (id %i).\n", materiaElegida, idMateria);
			nuevoCurso.id = *totalCursos + 1;
			strcpy(nuevoCurso.nombre, nombreCurso);
			strcpy(nuevoCurso.materia, materiaElegida);
			cursos[*totalCursos] = nuevoCurso;
			(*totalCursos)++;
			printf("Curso agregado con id %i.\n", nuevoCurso.id);
			cursoAgregado = 1;
		}
	} else {
		cursoAgregado = 0;
	}
	return cursoAgregado;
}

/* ---------------- MODULO 6: PREGUNTAS DE APOYO ---------------- */

/* Lista las preguntas publicadas con su descripcion y permite publicar una
   nueva con el boton "Nueva Pregunta". Regresa el id de la pregunta
   publicada, o 0 si no se publico ninguna. La pregunta queda asociada al
   usuario y a la materia indicados. */
int preguntasApoyo(struct Pregunta preguntas[], int *totalPreguntas, int idUsuario)
{
	int i;
	int idPregunta = 0;
	int opcion = 0;
	int idMateria = 0;
	char materiaElegida[30];
	char descripcion[200];
	struct Pregunta nuevaPregunta;

	if (*totalPreguntas == 0) {
		printf("No hay preguntas publicadas todavia.\n");
	} else {
		printf("\n===========PREGUNTAS DE APOYO==============\n");
		for (i = 0; i < *totalPreguntas; i++) {
			printf("%i. [%s] %s\n", preguntas[i].id, preguntas[i].materia, preguntas[i].descripcion);
		}
	}
	printf("\n¿Publicar una nueva pregunta?\n");
	printf("1. Nueva Pregunta\n");
	printf("2. Volver\n");
	do {
		if (!leerEntero("\nSeleccione una opcion:\n", &opcion)) {
			opcion = -1;
		} else {
			if (opcion != 1 && opcion != 2) {
				printf("Opcion invalida.\n");
				opcion = -1;
			}
		}
	} while (opcion != 1 && opcion != 2);
	if (opcion == 1) {
		if (*totalPreguntas >= MAX_PREGUNTAS) {
			printf("Se ha alcanzado la capacidad maxima de preguntas.\n");
			idPregunta = 0;
		} else {
			idMateria = seleccionarMateria(materiaElegida);
			printf("Materia elegida: %s (id %i).\n", materiaElegida, idMateria);
			descripcion[0] = '\0';
			do {
				printf("Escriba su pregunta:\n");
				if (scanf(" %199[^\n]", descripcion) != 1) {
					printf("Descripcion invalida.\n");
					limpiarBuffer();
					descripcion[0] = '\0';
				} else {
					limpiarBuffer();
				}
			} while (descripcion[0] == '\0');
			nuevaPregunta.id = *totalPreguntas + 1;
			nuevaPregunta.idUsuario = idUsuario;
			strcpy(nuevaPregunta.materia, materiaElegida);
			strcpy(nuevaPregunta.descripcion, descripcion);
			preguntas[*totalPreguntas] = nuevaPregunta;
			(*totalPreguntas)++;
			idPregunta = nuevaPregunta.id;
			printf("Pregunta publicada con id %i.\n", idPregunta);
		}
	} else {
		idPregunta = 0;
	}
	return idPregunta;
}

/* ---------------- MODULO 1: MENU PRINCIPAL ---------------- */

/* Controla la navegacion de la barra inferior entre Inicio, Preguntas y
   Configuracion. Regresa la opcion seleccionada. Es el punto de entrada y
   permanece visible en las pantallas principales. */
int menuPrincipal(void)
{
	int opcion = -1;
	int totalOpciones = 3;
	int opcionValida = 0;
	do {
		printf("\n===========STUDYMATE!============\n");
		printf("1. Inicio\n");
		printf("2. Preguntas\n");
		printf("3. Configuracion\n");
		printf("0. Salir\n");
		if (!leerEntero("\nSeleccione una opcion:\n", &opcion)) {
			opcion = -1;
			opcionValida = 0;
		} else {
			if (opcion < 0 || opcion > totalOpciones) {
				printf("Opcion invalida. Elija entre 0 y %i.\n", totalOpciones);
				opcion = -1;
				opcionValida = 0;
			} else {
				opcionValida = 1;
			}
		}
	} while (opcionValida == 0);
	return opcion;
}

/* Pantalla de Inicio: buscador "Buscar curso o tutor..." y Mis Cursos. */
void menuInicio(struct Curso cursos[], int *totalCursos, struct Tutor tutores[], int totalTutores)
{
	int opcion = -1;
	int totalResultados = 0;
	char textoBusqueda[50];

	do {
		printf("\n--- INICIO ---\n");
		printf("1. Buscar curso o tutor\n");
		printf("2. Mis Cursos\n");
		printf("0. Volver\n");
		if (!leerEntero("\nSeleccione una opcion:\n", &opcion)) {
			opcion = -1;
		} else {
			if (opcion < 0 || opcion > 2) {
				printf("Opcion invalida.\n");
				opcion = -1;
			}
		}
		if (opcion == 1) {
			textoBusqueda[0] = '\0';
			do {
				printf("Buscar curso o tutor...\n");
				if (scanf(" %49[^\n]", textoBusqueda) != 1) {
					printf("Texto invalido.\n");
					limpiarBuffer();
					textoBusqueda[0] = '\0';
				} else {
					limpiarBuffer();
				}
			} while (textoBusqueda[0] == '\0');
			totalResultados = buscarCursoOTutor(cursos, *totalCursos, tutores, totalTutores, textoBusqueda);
			printf("Se encontraron %i coincidencias.\n", totalResultados);
		} else {
			if (opcion == 2) {
				misCursos(cursos, totalCursos);
			}
		}
	} while (opcion != 0);
}

/* Pantalla de Configuracion: listado de usuarios y promedio de un tutor. */
void menuConfiguracion(struct Usuario usuarios[], int totalUsuarios, struct Tutor tutores[], int totalTutores)
{
	int opcion = -1;
	int idTutor = 0;
	int pos = -1;
	float promedio = 0;

	do {
		printf("\n--- CONFIGURACION ---\n");
		printf("1. Listado de usuarios\n");
		printf("2. Promedio de valoracion de un tutor\n");
		printf("0. Volver\n");
		if (!leerEntero("\nSeleccione una opcion:\n", &opcion)) {
			opcion = -1;
		} else {
			if (opcion < 0 || opcion > 2) {
				printf("Opcion invalida.\n");
				opcion = -1;
			}
		}
		if (opcion == 1) {
			imprimirListadoUsuarios(usuarios, totalUsuarios);
		} else {
			if (opcion == 2) {
				imprimirListadoUsuarios(usuarios, totalUsuarios);
				do {
					if (!leerEntero("\nId del tutor:\n", &idTutor)) {
						idTutor = -1;
					} else {
						if (idTutor < 1) {
							printf("Id invalido.\n");
							idTutor = -1;
						}
					}
				} while (idTutor < 1);
				pos = buscarTutor(tutores, totalTutores, idTutor);
				if (pos == -1) {
					printf("No existe un tutor con ese id.\n");
				} else {
					promedio = calcularPromedioValoracion(&tutores[pos]);
					printf("Promedio de valoracion de %s: %.2f\n", tutores[pos].nombre, promedio);
				}
			}
		}
	} while (opcion != 0);
}

/* ---------------- DATOS DE EJEMPLO ---------------- */

/* Carga datos de ejemplo para la demostracion: un tutor y un estudiante,
   tres cursos y una pregunta. El promedio del tutor se calcula con el
   modulo 7, para que el listado ya muestre su valoracion. */
void cargarDatosEjemplo(struct Usuario usuarios[], int *totalUsuarios, struct Curso cursos[], int *totalCursos, struct Pregunta preguntas[], int *totalPreguntas, struct Tutor tutores[], int *totalTutores)
{
	struct Usuario usuario;
	struct Curso curso;
	struct Pregunta pregunta;
	struct Tutor tutor;

	usuario.id = 1;
	strcpy(usuario.nombre, "Angel Mateo");
	strcpy(usuario.tipo, "Tutor");
	strcpy(usuario.contrasena, "1234");
	usuarios[*totalUsuarios] = usuario;
	(*totalUsuarios)++;

	usuario.id = 2;
	strcpy(usuario.nombre, "Yamil");
	strcpy(usuario.tipo, "Estudiante");
	strcpy(usuario.contrasena, "1234");
	usuarios[*totalUsuarios] = usuario;
	(*totalUsuarios)++;

	tutor.id = 1;
	strcpy(tutor.nombre, "Angel Mateo");
	strcpy(tutor.materia, "Mate Discretas");
	tutor.valoraciones[0] = 9;
	tutor.valoraciones[1] = 10;
	tutor.valoraciones[2] = 8;
	tutor.totalValoraciones = 3;
	tutor.promedio = 0;
	tutores[*totalTutores] = tutor;
	(*totalTutores)++;
	calcularPromedioValoracion(&tutores[0]);

	curso.id = 1;
	strcpy(curso.nombre, "Mate Discretas");
	strcpy(curso.materia, "Mate Discretas");
	cursos[*totalCursos] = curso;
	(*totalCursos)++;

	curso.id = 2;
	strcpy(curso.nombre, "Precalculo");
	strcpy(curso.materia, "Precalculo");
	cursos[*totalCursos] = curso;
	(*totalCursos)++;

	curso.id = 3;
	strcpy(curso.nombre, "Programacion en C");
	strcpy(curso.materia, "Programacion");
	cursos[*totalCursos] = curso;
	(*totalCursos)++;

	pregunta.id = 1;
	pregunta.idUsuario = 2;
	strcpy(pregunta.materia, "Mate Discretas");
	strcpy(pregunta.descripcion, "Que es un factorial y para que sirve?");
	preguntas[*totalPreguntas] = pregunta;
	(*totalPreguntas)++;
}

/* ---------------- PROGRAMA PRINCIPAL ---------------- */

/* Bienvenida, inicio de sesion o registro, seleccion de materia y luego la
   barra inferior: Inicio, Preguntas y Configuracion. */
int main(void)
{
	struct Usuario usuarios[MAX_USUARIOS];
	struct Curso cursos[MAX_CURSOS];
	struct Pregunta preguntas[MAX_PREGUNTAS];
	struct Tutor tutores[MAX_TUTORES];

	int totalUsuarios = 0, totalCursos = 0, totalPreguntas = 0, totalTutores = 0;
	int accesoValido = 0;
	int opcion = -1;
	char materiaElegida[30];
	struct Usuario usuarioActivo;

	cargarDatosEjemplo(usuarios, &totalUsuarios, cursos, &totalCursos,
	                   preguntas, &totalPreguntas, tutores, &totalTutores);

	accesoValido = iniciarSesion(usuarios, &totalUsuarios, &usuarioActivo);
	if (accesoValido == 1) {
		printf("\nBienvenido, %s.\n", usuarioActivo.nombre);
		seleccionarMateria(materiaElegida);
		printf("Elegiste la materia: %s.\n", materiaElegida);
		do {
			opcion = menuPrincipal();
			switch (opcion) {
			case 1:
				menuInicio(cursos, &totalCursos, tutores, totalTutores);
				break;

			case 2:
				preguntasApoyo(preguntas, &totalPreguntas, usuarioActivo.id);
				break;

			case 3:
				menuConfiguracion(usuarios, totalUsuarios, tutores, totalTutores);
				break;

			case 0:
				printf("\nSaliendo de StudyMate!...\n");
				break;

			default:
				printf("Opcion invalida\n");
				break;
			}
		} while (opcion != 0);
	} else {
		printf("No se pudo iniciar sesion. Saliendo del programa...\n");
	}
	return 0;
}
