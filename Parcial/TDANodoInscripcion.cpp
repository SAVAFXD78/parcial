#include <string>
using namespace std;

// Estructura para almacenar los datos de cada inscripción de forma organizada
struct Inscripcion {
    string idInscripcion;
    string cedulaEstudiante;
    string nombreEstudiante;
    string apellidoEstudiante;
    string fecha;
    bool estado;
    string idCurso;
    string nombreCurso;
};