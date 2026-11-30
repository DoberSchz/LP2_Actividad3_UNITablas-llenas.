#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cctype>

#pragma comment(lib, "odbc32.lib")

struct CentroCatalogo {
    std::string numeroCentro;
    std::string nombreCentro;
    std::string ciudad;
};

class Empleado {
protected:
    int numeroEmpleado;
    std::string nombre;
    std::string apellidoPaterno;
    std::string apellidoMaterno;
    std::string fechaNacimiento; // Formato DD/MM/AAAA
    std::string rfc;
    std::string numeroCentro;
    std::string nombreCentro;
    std::string puesto;
    std::string descripcionPuesto;
    int esDirectivo; // 1 = Directivo, 0 = Empleado normal

    static std::string limpiarTexto(const std::string& texto) {
        std::string limpio;
        for (char c : texto) {
            if (!std::isspace(static_cast<unsigned char>(c))) {
                limpio += static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            }
        }
        return limpio;
    }

    static bool esVocal(char c) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        return (c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U');
    }

    // Calculo academico de RFC (10 caracteres: AP(2) + AM(1) + Nom(1) + AAMMDD(6))
    static std::string calcularRFC(const std::string& apPat, const std::string& apMat,
        const std::string& nom, const std::string& fecha) {
        std::string p = limpiarTexto(apPat);
        std::string m = limpiarTexto(apMat);
        std::string n = limpiarTexto(nom);

        char l1 = !p.empty() ? p[0] : 'X';
        char l2 = 'X';
        for (size_t i = 1; i < p.size(); ++i) {
            if (esVocal(p[i])) {
                l2 = static_cast<char>(std::toupper(static_cast<unsigned char>(p[i])));
                break;
            }
        }
        char l3 = !m.empty() ? m[0] : 'X';
        char l4 = !n.empty() ? n[0] : 'X';

        std::string anio = (fecha.size() >= 10) ? fecha.substr(8, 2) : "00";
        std::string mes = (fecha.size() >= 5) ? fecha.substr(3, 2) : "00";
        std::string dia = (fecha.size() >= 2) ? fecha.substr(0, 2) : "00";

        std::string resultado;
        resultado += l1;
        resultado += l2;
        resultado += l3;
        resultado += l4;
        resultado += anio + mes + dia;
        return resultado;
    }

public:
    Empleado(int numEmp,
        const std::string& nom,
        const std::string& apPat,
        const std::string& apMat,
        const std::string& fechaNac,
        const CentroCatalogo& centro,
        const std::string& pto,
        const std::string& descPto,
        int directivo = 0)
        : numeroEmpleado(numEmp),
        nombre(nom),
        apellidoPaterno(apPat),
        apellidoMaterno(apMat),
        fechaNacimiento(fechaNac),
        numeroCentro(centro.numeroCentro),
        nombreCentro(centro.nombreCentro),
        puesto(pto),
        descripcionPuesto(descPto),
        esDirectivo(directivo) {
        rfc = calcularRFC(apellidoPaterno, apellidoMaterno, nombre, fechaNacimiento);
    }

    virtual ~Empleado() = default;

    int getNumeroEmpleado() const { return numeroEmpleado; }
    std::string getNombreCompleto() const {
        return nombre + " " + apellidoPaterno + " " + apellidoMaterno;
    }
    std::string getFechaNacimiento() const { return fechaNacimiento; }
    std::string getRFC() const { return rfc; }
    std::string getNumeroCentro() const { return numeroCentro; }
    std::string getNombreCentro() const { return nombreCentro; }
    std::string getPuesto() const { return puesto; }
    std::string getDescripcionPuesto() const { return descripcionPuesto; }
    int getBanderaDirectivo() const { return esDirectivo; }

    virtual bool esTipoDirectivo() const { return esDirectivo == 1; }
    virtual std::string getEtiquetaDirectivo() const { return (esDirectivo == 1) ? "Si" : "No"; }
    virtual std::string getCentroQueSupervisaTexto() const { return "N/A"; }
    virtual std::string getPrestacionCombustibleTexto() const { return "N/A"; }
};

class Directivo : public Empleado {
private:
    int numeroCentroSupervisa;
    bool prestacionCombustible;

public:
    Directivo(int numEmp,
        const std::string& nom,
        const std::string& apPat,
        const std::string& apMat,
        const std::string& fechaNac,
        const CentroCatalogo& centro,
        const std::string& pto,
        const std::string& descPto,
        int centroSupervisa,
        bool combustible)
        : Empleado(numEmp, nom, apPat, apMat, fechaNac, centro, pto, descPto, 1),
        numeroCentroSupervisa(centroSupervisa),
        prestacionCombustible(combustible) {
    }

    bool esTipoDirectivo() const override { return true; }
    std::string getEtiquetaDirectivo() const override { return "Si"; }
    std::string getCentroQueSupervisaTexto() const override {
        return std::to_string(numeroCentroSupervisa);
    }
    std::string getPrestacionCombustibleTexto() const override {
        return prestacionCombustible ? "Si" : "No";
    }
};

// Conserva tu estructura de tablas vacias de la Actividad 2
void imprimirTablasVaciasConEncabezados() {
    std::cout << "\n--- TABLA 1: EMPLEADOS (VACIA) ---\n";
    std::cout << "+------+------------------------+----------+-------------+------------------------+----------------+---------+\n";
    std::cout << "| " << std::left
        << std::setw(6) << "NumEmp"
        << "| " << std::setw(24) << "Nombre ApPat ApMat"
        << "| " << std::setw(10) << "FechaNac"
        << "| " << std::setw(13) << "RFC"
        << "| " << std::setw(24) << "NombreCentro"
        << "| " << std::setw(16) << "DescPuesto"
        << "| " << std::setw(9) << "Directivo" << "|\n";
    std::cout << "+------+------------------------+----------+-------------+------------------------+----------------+---------+\n";

    std::cout << "\n--- TABLA 2: DIRECTIVOS (VACIA) ---\n";
    std::cout << "+------+---------------------+-----------------------+\n";
    std::cout << "| " << std::left
        << std::setw(6) << "NumEmp"
        << "| " << std::setw(21) << "CentroQueSupervisa"
        << "| " << std::setw(23) << "PrestacionCombustible" << "|\n";
    std::cout << "+------+---------------------+-----------------------+\n";

    std::cout << "\n--- TABLA 3: CATALOGO DE CENTROS (VACIA) ---\n";
    std::cout << "+------------+------------------------------+----------+\n";
    std::cout << "| " << std::left
        << std::setw(12) << "NumeroCentro"
        << "| " << std::setw(30) << "NombreCentro"
        << "| " << std::setw(10) << "Ciudad" << "|\n";
    std::cout << "+------------+------------------------------+----------+\n";
}

// Actividad 3: Imprime los datos dentro de las 3 tablas en pantalla
void imprimirTablasConDatos(const std::vector<Empleado*>& empleados,
    const std::vector<CentroCatalogo>& catalogo) {
    // 1. Tabla Empleados
    std::cout << "\n--- TABLA 1: EMPLEADOS (CON DATOS) ---\n";
    std::cout << "+------+------------------------+----------+-------------+------------------------+----------------+---------+\n";
    std::cout << "| " << std::left
        << std::setw(6) << "NumEmp"
        << "| " << std::setw(24) << "Nombre ApPat ApMat"
        << "| " << std::setw(10) << "FechaNac"
        << "| " << std::setw(13) << "RFC"
        << "| " << std::setw(24) << "NombreCentro"
        << "| " << std::setw(16) << "DescPuesto"
        << "| " << std::setw(9) << "Directivo" << "|\n";
    std::cout << "+------+------------------------+----------+-------------+------------------------+----------------+---------+\n";

    for (const auto* emp : empleados) {
        std::cout << "| " << std::left
            << std::setw(6) << emp->getNumeroEmpleado()
            << "| " << std::setw(24) << emp->getNombreCompleto().substr(0, 23)
            << "| " << std::setw(10) << emp->getFechaNacimiento().substr(0, 10)
            << "| " << std::setw(13) << emp->getRFC().substr(0, 12)
            << "| " << std::setw(24) << emp->getNombreCentro().substr(0, 23)
            << "| " << std::setw(16) << emp->getDescripcionPuesto().substr(0, 15)
            << "| " << std::setw(9) << emp->getEtiquetaDirectivo().substr(0, 8) << "|\n";
    }
    std::cout << "+------+------------------------+----------+-------------+------------------------+----------------+---------+\n";

    // 2. Tabla Directivos
    std::cout << "\n--- TABLA 2: DIRECTIVOS (CON DATOS) ---\n";
    std::cout << "+------+---------------------+-----------------------+\n";
    std::cout << "| " << std::left
        << std::setw(6) << "NumEmp"
        << "| " << std::setw(21) << "CentroQueSupervisa"
        << "| " << std::setw(23) << "PrestacionCombustible" << "|\n";
    std::cout << "+------+---------------------+-----------------------+\n";

    for (const auto* emp : empleados) {
        if (emp->esTipoDirectivo()) {
            std::cout << "| " << std::left
                << std::setw(6) << emp->getNumeroEmpleado()
                << "| " << std::setw(21) << emp->getCentroQueSupervisaTexto().substr(0, 20)
                << "| " << std::setw(23) << emp->getPrestacionCombustibleTexto().substr(0, 22) << "|\n";
        }
    }
    std::cout << "+------+---------------------+-----------------------+\n";

    // 3. Tabla Catalogo de Centros
    std::cout << "\n--- TABLA 3: CATALOGO DE CENTROS (CON DATOS) ---\n";
    std::cout << "+------------+------------------------------+----------+\n";
    std::cout << "| " << std::left
        << std::setw(12) << "NumeroCentro"
        << "| " << std::setw(30) << "NombreCentro"
        << "| " << std::setw(10) << "Ciudad" << "|\n";
    std::cout << "+------------+------------------------------+----------+\n";

    for (const auto& c : catalogo) {
        std::cout << "| " << std::left
            << std::setw(12) << c.numeroCentro.substr(0, 11)
            << "| " << std::setw(30) << c.nombreCentro.substr(0, 29)
            << "| " << std::setw(10) << c.ciudad.substr(0, 9) << "|\n";
    }
    std::cout << "+------------+------------------------------+----------+\n";
}

bool conectarSQLServer(SQLHENV& hEnv, SQLHDBC& hDbc) {
    if (SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &hEnv) != SQL_SUCCESS) {
        return false;
    }
    SQLSetEnvAttr(hEnv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);

    if (SQLAllocHandle(SQL_HANDLE_DBC, hEnv, &hDbc) != SQL_SUCCESS) {
        SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
        return false;
    }

    SQLWCHAR connStr[] =
        L"DRIVER={ODBC Driver 17 for SQL Server};"
        L"SERVER=localhost\\SQLEXPRESS01;"
        L"DATABASE=EmpresaUNI;"
        L"Trusted_Connection=Yes;";

    SQLWCHAR outStr[1024];
    SQLSMALLINT outLen = 0;

    SQLRETURN ret = SQLDriverConnectW(
        hDbc, nullptr, connStr, SQL_NTS,
        outStr, sizeof(outStr) / sizeof(SQLWCHAR), &outLen,
        SQL_DRIVER_NOPROMPT
    );

    if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
        return true;
    }

    SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
    SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
    return false;
}

int main() {
    std::vector<CentroCatalogo> catalogo = {
        { "000201", "Tiendas Angel Flores Ropa",    "Culiacan" },
        { "000202", "Tiendas Angel Flores Muebles", "Culiacan" },
        { "000203", "Tiendas Angel Flores Cajas",   "Culiacan" },
        { "049001", "La Primavera Ropa",            "Culiacan" },
        { "049002", "La Primavera Muebles",         "Culiacan" },
        { "049003", "La Primavera Cajas",           "Culiacan" }
    };

    SQLHENV hEnv = SQL_NULL_HENV;
    SQLHDBC hDbc = SQL_NULL_HDBC;
    if (conectarSQLServer(hEnv, hDbc)) {
        std::cout << "[OK] Conexion exitosa a SQL Server (EmpresaUNI).\n";
        SQLDisconnect(hDbc);
        SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
        SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
    }
    else {
        std::cout << "[Aviso] No se establecio conexion ODBC en esta ejecucion; se muestran los objetos en memoria.\n";
    }

    std::vector<Empleado*> empleados;
    int folioActual = 1;

    // Empleado normal (bandera 0)
    empleados.push_back(new Empleado(
        folioActual++,
        "Jesus", "Vega", "Castro", "26/03/1988",
        catalogo[0], "Vendedor", "Vendedor", 0
    ));

    // Directivo (bandera 1 + centro que supervisa + prestacion de combustible)
    empleados.push_back(new Directivo(
        folioActual++,
        "Jose", "Lopez", "Perez", "01/01/1980",
        catalogo[5], "Gerente", "Gerente", 49003, true
    ));

    // Otro ejemplo de empleado normal
    empleados.push_back(new Empleado(
        folioActual++,
        "Ana", "Ruiz", "Mendoza", "15/07/1992",
        catalogo[2], "Cajera", "Cajera", 0
    ));

    imprimirTablasVaciasConEncabezados();
    imprimirTablasConDatos(empleados, catalogo);

    for (auto* emp : empleados) {
        delete emp;
    }
    empleados.clear();

    return 0;
}