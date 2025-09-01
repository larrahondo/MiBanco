#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Cliente {
    string nombre;
    double saldo;
};

struct Transaccion {
    string tipo;
    string clienteOrigen;
    string clienteDestino;
    double monto;
    double saldoFinal;
};

vector<Cliente> clientes;
vector<Transaccion> historial;

// Buscar cliente por nombre
int buscarCliente(const string& nombre) {
    for (int i = 0; i < clientes.size(); i++) {
        if (clientes[i].nombre == nombre) {
            return i;
        }
    }
    return -1; // no encontrado
}

// Agregar cliente
void agregarCliente() {
    if (clientes.size() >= 100) {
        cout << "No se pueden registrar mas clientes (maximo 100)." << endl;
        return;
    }
    string nombre;
    cout << "Nombre= ";
    cin >> nombre;

    if (buscarCliente(nombre) != -1) {
        cout << "El cliente ya existe." << endl;
        return;
    }

    clientes.push_back({nombre, 0.0});
    cout << "Cliente agregado exitosamente." << endl;
}

// Listar clientes
void listarClientes() {
    if (clientes.empty()) {
        cout << "No hay clientes registrados." << endl;
        return;
    }
    for (auto &c : clientes) {
        cout << c.nombre << " " << c.saldo << endl;
    }
}

// Consignar
void consignar() {
    string nombre;
    double monto;
    cout << "Nombre= ";
    cin >> nombre;
    int idx = buscarCliente(nombre);
    if (idx == -1) {
        cout << "Cliente no encontrado." << endl;
        return;
    }
    cout << "Monto a consignar= ";
    cin >> monto;
    clientes[idx].saldo += monto;

    historial.push_back({"Consignar", nombre, "-", monto, clientes[idx].saldo});
    cout << "Consignacion exitosa." << endl;
}

// Retirar
void retirar() {
    string nombre;
    double monto;
    cout << "Nombre= ";
    cin >> nombre;
    int idx = buscarCliente(nombre);
    if (idx == -1) {
        cout << "Cliente no encontrado." << endl;
        return;
    }
    cout << "Monto a retirar= ";
    cin >> monto;
    if (clientes[idx].saldo < monto) {
        cout << "Fondos insuficientes." << endl;
        return;
    }
    clientes[idx].saldo -= monto;

    historial.push_back({"Retirar", nombre, "-", monto, clientes[idx].saldo});
    cout << "Retiro exitoso." << endl;
}

// Transferir
void transferir() {
    string origen, destino;
    double monto;
    cout << "Cliente origen= ";
    cin >> origen;
    cout << "Cliente destino= ";
    cin >> destino;
    cout << "Monto= ";
    cin >> monto;

    int idxO = buscarCliente(origen);
    int idxD = buscarCliente(destino);

    if (idxO == -1 || idxD == -1) {
        cout << "Uno de los clientes no existe." << endl;
        return;
    }
    if (clientes[idxO].saldo < monto) {
        cout << "Fondos insuficientes en la cuenta de " << origen << endl;
        return;
    }

    clientes[idxO].saldo -= monto;
    clientes[idxD].saldo += monto;

    historial.push_back({"Transferir", origen, destino, monto, clientes[idxO].saldo});
    cout << "Transferencia exitosa." << endl;
}

// Totales
void totales() {
    double total = 0;
    for (auto &c : clientes) {
        total += c.saldo;
    }
    cout << "Total de saldos en el banco: " << total << endl;
}

// Ver historial
void verHistorial() {
    if (historial.empty()) {
        cout << "No hay transacciones registradas." << endl;
        return;
    }
    for (auto &t : historial) {
        cout << t.tipo << " | ";
        cout << "Origen: " << t.clienteOrigen;
        if (t.tipo == "Transferir") {
            cout << " -> Destino: " << t.clienteDestino;
        }
        cout << " | Monto: " << t.monto;
        cout << " | Saldo final: " << t.saldoFinal << endl;
    }
}

int main() {
    int opcion;
    do {
        cout << "\nMENU MI BANCO\n";
        cout << "1. Agregar cliente\n";
        cout << "2. Listar clientes\n";
        cout << "3. Consignar\n";
        cout << "4. Retirar\n";
        cout << "5. Transferir\n";
        cout << "6. Totales\n";
        cout << "7. Ver historial\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: agregarCliente(); break;
            case 2: listarClientes(); break;
            case 3: consignar(); break;
            case 4: retirar(); break;
            case 5: transferir(); break;
            case 6: totales(); break;
            case 7: verHistorial(); break;
            case 0: cout << "Saliendo del sistema..." << endl; break;
            default: cout << "Opcion invalida." << endl;
        }
    } while (opcion != 0);

    return 0;
}
