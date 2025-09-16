#include "TDANodoInscripcion.cpp"
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <limits>

// Vector global que actuará como nuestra base de datos en memoria
vector<Inscripcion> g_inscripciones;

// --- Implementación de Funciones ---

void cargarDatos() {
    ifstream archivo("inscripcion.txt");
    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir el archivo inscripcion.txt" << endl;
        return;
    }
    g_inscripciones.clear();
    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;
        stringstream ss(linea);
        Inscripcion insc;
        string estado_str;
        getline(ss, insc.idInscripcion, ',');
        getline(ss, insc.cedulaEstudiante, ',');
        getline(ss, insc.nombreEstudiante, ',');
        getline(ss, insc.apellidoEstudiante, ',');
        getline(ss, insc.fecha, ',');
        getline(ss, estado_str, ',');
        getline(ss, insc.idCurso, ',');
        getline(ss, insc.nombreCurso, '\n');
        auto quitarComillas = [](string& s) {
            if (s.length() >= 2 && s.front() == '"' && s.back() == '"') {
                s = s.substr(1, s.length() - 2);
            }
        };
        quitarComillas(insc.idInscripcion);
        quitarComillas(insc.cedulaEstudiante);
        quitarComillas(insc.nombreEstudiante);
        quitarComillas(insc.apellidoEstudiante);
        quitarComillas(insc.fecha);
        quitarComillas(estado_str);
        quitarComillas(insc.idCurso);
        quitarComillas(insc.nombreCurso);
        insc.estado = (estado_str == "true" || estado_str == "1");
        g_inscripciones.push_back(insc);
    }
    archivo.close();
}

void guardarDatos() {
    ofstream archivo("inscripcion.txt");
    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir el archivo para guardar." << endl;
        return;
    }
    for (size_t i = 0; i < g_inscripciones.size(); ++i) {
        const auto& insc = g_inscripciones[i];
        archivo << "\"" << insc.idInscripcion << "\","
                << "\"" << insc.cedulaEstudiante << "\","
                << "\"" << insc.nombreEstudiante << "\","
                << "\"" << insc.apellidoEstudiante << "\","
                << "\"" << insc.fecha << "\","
                << "\"" << (insc.estado ? "true" : "false") << "\","
                << "\"" << insc.idCurso << "\","
                << "\"" << insc.nombreCurso << "\"";
        if (i < g_inscripciones.size() - 1) {
            archivo << endl;
        }
    }
    archivo.close();
}

int buscarInscripcionPorID(const string& id) {
    for (size_t i = 0; i < g_inscripciones.size(); ++i) {
        if (g_inscripciones[i].idInscripcion == id) {
            return i;
        }
    }
    return -1;
}

void inscripcionEstudiante() {
    string cedula;
    cout << "--- Inscripciones por Estudiante ---\nIngrese el ID (cedula) del estudiante: ";
    getline(cin, cedula);
    bool encontrado = false;
    cout << "\nCursos para el estudiante con cedula " << cedula << ":\n------------------------------------------\n";
    for (const auto& insc : g_inscripciones) {
        if (insc.cedulaEstudiante == cedula) {
            cout << "Curso: " << insc.nombreCurso << " (ID: " << insc.idCurso << ")\n"
                 << "  - Estado: " << (insc.estado ? "Activo" : "Inactivo") << "\n"
                 << "  - Fecha de inscripcion: " << insc.fecha << endl;
            encontrado = true;
        }
    }
    if (!encontrado) {
        cout << "No se encontraron inscripciones para la cedula proporcionada." << endl;
    }
}

void editarInscripcion() {
    string id;
    cout << "--- Editar Inscripcion ---\nIngrese el ID de la inscripcion a editar: ";
    getline(cin, id);
    int indice = buscarInscripcionPorID(id);
    if (indice == -1) {
        cout << "Error: No se encontro una inscripcion con ese ID." << endl;
        return;
    }
    cout << "\nDatos actuales:\n"
         << "  Estudiante: " << g_inscripciones[indice].nombreEstudiante << " " << g_inscripciones[indice].apellidoEstudiante << "\n"
         << "  Curso: " << g_inscripciones[indice].nombreCurso << "\n"
         << "  Estado actual: " << (g_inscripciones[indice].estado ? "Activo" : "Inactivo") << endl;
    int nuevoEstado;
    cout << "\nIngrese el nuevo estado (1 para Activo, 0 para Inactivo): ";
    cin >> nuevoEstado;
    if (cin.fail() || (nuevoEstado != 0 && nuevoEstado != 1)) {
        cout << "Entrada invalida. No se realizaron cambios." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    g_inscripciones[indice].estado = (nuevoEstado == 1);
    guardarDatos();
    cout << "¡Inscripcion actualizada con exito!" << endl;
}

void validarInscripcion() {
    string id;
    cout << "--- Validar Inscripcion ---\nIngrese el ID de la inscripcion a validar: ";
    getline(cin, id);
    int indice = buscarInscripcionPorID(id);
    if (indice == -1) {
        cout << "Error: No se encontro una inscripcion con ese ID." << endl;
        return;
    }
    const auto& insc = g_inscripciones[indice];
    bool esValida = true;
    cout << "\nIniciando validacion para la inscripcion " << id << "...\n";
    if (insc.cedulaEstudiante.back() == '0') {
        cout << "[FALLO] El estudiante tiene pagos pendientes." << endl; esValida = false;
    } else { cout << "[OK] Pagos del estudiante al dia." << endl; }
    if (insc.nombreCurso == "Calculo I") {
        cout << "[FALLO] El curso no tiene cupo disponible." << endl; esValida = false;
    } else { cout << "[OK] El curso tiene cupo disponible." << endl; }
    if (insc.apellidoEstudiante == "Perez") {
        cout << "[FALLO] El estudiante no cumple con los prerrequisitos." << endl; esValida = false;
    } else { cout << "[OK] El estudiante cumple con los prerrequisitos." << endl; }
    cout << "------------------------------------------\n";
    cout << "Resultado: La inscripcion es " << (esValida ? "VALIDA." : "INVALIDA.") << endl;
} 

void mostrarInscripcion() {
    string id;
    cout << "--- Mostrar Detalles de Inscripcion ---\n";
    cout << "Por favor, ingresa el ID de la inscripcion que quieres ver: ";
    getline(cin, id);

    int indice = buscarInscripcionPorID(id);

    if (indice == -1) {
        cout << "\nLo siento, no pude encontrar ninguna inscripcion con el ID '" << id << "'." << endl;
        cout << "Asegurate de que este bien escrito." << endl;
        return;
    }

    // Si llegamos aquí, es porque la encontramos.
    const auto& insc = g_inscripciones[indice];
    cout << "\n¡Inscripcion encontrada! Aqui estan los detalles:\n";
    cout << "--------------------------------------------------\n";
    cout << "  > ID de Inscripcion: " << insc.idInscripcion << "\n";
    cout << "  > Estudiante:        " << insc.nombreEstudiante << " " << insc.apellidoEstudiante << "\n";
    cout << "  > Cedula:            " << insc.cedulaEstudiante << "\n";
    cout << "  > Curso:             " << insc.nombreCurso << " (ID: " << insc.idCurso << ")\n";
    cout << "  > Fecha de Registro: " << insc.fecha << "\n";
    
    // Mostramos el estado de una forma más amigable
    string estadoActual = insc.estado ? "Activa" : "Inactiva";
    cout << "  > Estado:            " << estadoActual << "\n";
    cout << "--------------------------------------------------\n";
}

void contarInscripcion() {
    cout << "--- Total de Inscripciones ---\n";
    size_t total = g_inscripciones.size();

    if (total == 0) {
        cout << "Actualmente no tenemos ninguna inscripcion registrada en el sistema." << endl;
    } else if (total == 1) {
        cout << "En este momento, hay solo 1 inscripcion registrada." << endl;
    } else {
        cout << "¡Perfecto! Ahora mismo contamos con " << total << " inscripciones en total." << endl;
    }
}

void inscripcionCurso() {
    string idCurso;
    cout << "--- Consultar Inscripciones por Curso ---\n";
    cout << "Ingresa el ID del curso para ver quienes estan inscritos: ";
    getline(cin, idCurso);

    bool encontrado = false;
    // Preparamos un encabezado para cuando encontremos resultados.
    cout << "\nBuscando estudiantes para el curso con ID '" << idCurso << "'...\n";
    cout << "------------------------------------------\n";

    for (const auto& insc : g_inscripciones) {
        if (insc.idCurso == idCurso) {
            if (!encontrado) {
                // Solo mostramos este título la primera vez que encontramos a alguien.
                cout << "Estudiantes encontrados:\n\n";
                encontrado = true;
            }
            cout << "  - Nombre: " << insc.nombreEstudiante << " " << insc.apellidoEstudiante
                 << " (Cedula: " << insc.cedulaEstudiante << ")\n";
            cout << "    Estado de su inscripcion: " << (insc.estado ? "Activa" : "Inactiva") << "\n\n";
        }
    }

    if (!encontrado) {
        cout << "Parece que no hay nadie inscrito en este curso por el momento." << endl;
    }
}

void limpiarPantalla() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}