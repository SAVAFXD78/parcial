#include "TDAInscripciones.cpp"

int main() {
    cargarDatos();

    if (g_inscripciones.empty()) {
        cout << "No se pudieron cargar datos o el archivo esta vacio. Finalizando." << endl;
        return 1;
    }

    int opcion;
    do {
        limpiarPantalla();
        cout << "MENU DE GESTION DE INSCRIPCIONES" << endl;
        cout << "1. " << endl;
        cout << "2. " << endl;
        cout << "3. " << endl;
        cout << "4. Mostrar inscripciones" << endl;
        cout << "5. Contar inscripciones" << endl;
        cout << "6. Ver inscripciones por curso" << endl;
        cout << "7. Ver inscripciones por estudiante" << endl;
        cout << "8. Editar una inscripcion" << endl;
        cout << "9. Validar una inscripcion" << endl;
        cout << "0. Salir" << endl;
        cout << "-----------------------------------------" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (cin.fail()) {
            cout << "Opcion invalida. Por favor, ingrese un numero." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            opcion = -1; 
            cout << "\nPresiona Enter para continuar...";
            cin.get();
            continue;
        }
        
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 

        switch (opcion) {
        	case 1:
                inscripcionEstudiante();
                break;
            case 2:
                inscripcionEstudiante();
                break;
            case 3:
                inscripcionEstudiante();
                break;
            case 4:
                mostrarInscripcion();
                break;
            case 5:
                contarInscripcion();
                break;
            case 6:
                inscripcionCurso();
                break;
            case 7:
                inscripcionEstudiante();
                break;
            case 8:
                editarInscripcion();
                break;
            case 9:
                validarInscripcion();
                break;
            case 0:
                cout << "Saliendo del programa..." << endl;
                break;
            default:
                cout << "Opcion no valida. Intente de nuevo." << endl;
                break;
        }

        if (opcion != 0) {
            cout << "\nPresiona Enter para volver al menu...";
            cin.get();
        }

    } while (opcion != 0);

    return 0;
}