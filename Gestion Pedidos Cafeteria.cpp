#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <cctype>
#include <cstdlib>
#include <ctime>
using namespace std;

string aMinusculas(string s) {
    for (char& c : s) c = (char)tolower((unsigned char)c);
    return s;
}

string recortar(const string& s) {
    size_t ini = s.find_first_not_of(" \t\r\n");
    if (ini == string::npos) return "";
    size_t fin = s.find_last_not_of(" \t\r\n");
    return s.substr(ini, fin - ini + 1);
}

string leerTexto(const string& mensaje) {
    string linea;
    while (true) {
        cout << mensaje;
        if (!getline(cin, linea)) exit(0);
        linea = recortar(linea);
        if (!linea.empty()) return linea;
        cout << "  ! El valor no puede estar vacío.\n";
    }
}

int leerEntero(const string& mensaje, int minimo, int maximo) {
    while (true) {
        string linea = leerTexto(mensaje);
        try {
            size_t pos;
            int valor = stoi(linea, &pos);
            if (pos == linea.size() && valor >= minimo && valor <= maximo) return valor;
        }
        catch (...) {}
        cout << "  ! Ingresa un número entero entre " << minimo << " y " << maximo << ".\n";
    }
}

double leerDecimal(const string& mensaje, double minimo) {
    while (true) {
        string linea = leerTexto(mensaje);
        for (char& c : linea) if (c == ',') c = '.';
        try {
            size_t pos;
            double valor = stod(linea, &pos);
            if (pos == linea.size() && valor >= minimo) return valor;
        }
        catch (...) {}
        cout << "  ! Ingresa un número mayor o igual a " << minimo << ".\n";
    }
}

bool leerSiNo(const string& mensaje) {
    while (true) {
        string r = aMinusculas(leerTexto(mensaje + " (s/n): "));
        if (r == "s" || r == "si" || r == "sí") return true;
        if (r == "n" || r == "no") return false;
        cout << "  ! Responde 's' o 'n'.\n";
    }
}

void pausar() {
    cout << "\nPresiona Enter para continuar...";
    string tmp;
    if (!getline(cin, tmp)) exit(0);
}

string horaActual() {
    time_t t = time(nullptr);
    tm info;
#ifdef _WIN32
    localtime_s(&info, &t);
#else
    localtime_r(&t, &info);
#endif
    char buf[20];
    strftime(buf, sizeof(buf), "%H:%M:%S", &info);
    return buf;
}

string dinero(double valor) {
    ostringstream os;
    os << fixed << setprecision(2) << valor;
    return os.str();
}

string columna(const string& s, size_t ancho) {
    string res;
    size_t visibles = 0;
    for (size_t i = 0; i < s.size() && visibles < ancho;) {
        unsigned char c = s[i];
        size_t len = (c < 0x80) ? 1 : ((c >> 5) == 6) ? 2 : ((c >> 4) == 14) ? 3 : 4;
        res += s.substr(i, len);
        i += len;
        visibles++;
    }
    res.append(ancho - visibles, ' ');
    return res;
}

string derecha(const string& s, size_t ancho) {
    return s.size() >= ancho ? s : string(ancho - s.size(), ' ') + s;
}

void titulo(const string& texto) {
    cout << "\n==================================================\n  " << texto
        << "\n==================================================\n";
}

struct Producto {
    int codigo = 0;
    string nombre;
    string categoria;
    double precio = 0.0;
    bool disponible = true;
};

void encabezadoProductos() {
    cout << columna("Código", 8) << columna("Nombre", 24) << columna("Categoría", 16)
        << derecha("Precio", 10) << "  Disponible\n"
        << string(70, '-') << "\n";
}

void mostrarProducto(const Producto& p) {
    cout << columna(to_string(p.codigo), 8) << columna(p.nombre, 24) << columna(p.categoria, 16)
        << derecha(dinero(p.precio), 10) << "  " << (p.disponible ? "Sí" : "No") << "\n";
}

void fichaProducto(const Producto& p) {
    cout << "  Código      : " << p.codigo << "\n"
        << "  Nombre      : " << p.nombre << "\n"
        << "  Categoría   : " << p.categoria << "\n"
        << "  Precio      : " << dinero(p.precio) << "\n"
        << "  Disponible  : " << (p.disponible ? "Sí" : "No") << "\n";
}

class ArregloProductos {
    Producto* datos;
    int tamano;
    int capacidad;

    void redimensionar() {
        capacidad *= 2;
        Producto* nuevo = new Producto[capacidad];
        for (int i = 0; i < tamano; i++) nuevo[i] = datos[i];
        delete[] datos;
        datos = nuevo;
    }

public:
    explicit ArregloProductos(int capacidadInicial = 4)
        : datos(new Producto[capacidadInicial]), tamano(0), capacidad(capacidadInicial) {
    }
    ~ArregloProductos() { delete[] datos; }
    ArregloProductos(const ArregloProductos&) = delete;
    ArregloProductos& operator=(const ArregloProductos&) = delete;

    void agregar(const Producto& p) {
        if (tamano == capacidad) redimensionar();
        datos[tamano++] = p;
    }
    int getTamano() const { return tamano; }
    int getCapacidad() const { return capacidad; }
    bool estaVacio() const { return tamano == 0; }
    Producto& obtener(int i) { return datos[i]; }
    void intercambiar(int i, int j) {
        Producto tmp = datos[i];
        datos[i] = datos[j];
        datos[j] = tmp;
    }
};

enum Criterio { SIN_ORDEN = 0, POR_CODIGO = 1, POR_NOMBRE = 2, POR_PRECIO = 3 };

string nombreCriterio(Criterio c) {
    switch (c) {
    case POR_CODIGO: return "código";
    case POR_NOMBRE: return "nombre";
    case POR_PRECIO: return "precio";
    default:         return "sin ordenar";
    }
}

int comparar(const Producto& a, const Producto& b, Criterio c) {
    switch (c) {
    case POR_CODIGO: return (a.codigo > b.codigo) - (a.codigo < b.codigo);
    case POR_NOMBRE: {
        int r = aMinusculas(a.nombre).compare(aMinusculas(b.nombre));
        return (r > 0) - (r < 0);
    }
    case POR_PRECIO: return (a.precio > b.precio) - (a.precio < b.precio);
    default:         return 0;
    }
}

int particionar(ArregloProductos& arr, int bajo, int alto, Criterio c) {
    Producto pivote = arr.obtener(alto);
    int i = bajo - 1;
    for (int j = bajo; j < alto; j++) {
        if (comparar(arr.obtener(j), pivote, c) <= 0) {
            i++;
            arr.intercambiar(i, j);
        }
    }
    arr.intercambiar(i + 1, alto);
    return i + 1;
}

void quickSort(ArregloProductos& arr, int bajo, int alto, Criterio c) {
    if (bajo < alto) {
        int p = particionar(arr, bajo, alto, c);
        quickSort(arr, bajo, p - 1, c);
        quickSort(arr, p + 1, alto, c);
    }
}

int busquedaSecuencial(ArregloProductos& arr, const Producto& clave, Criterio c,
    int desde, int& comparaciones) {
    for (int i = desde; i < arr.getTamano(); i++) {
        comparaciones++;
        if (comparar(arr.obtener(i), clave, c) == 0) return i;
    }
    return -1;
}

int busquedaBinaria(ArregloProductos& arr, const Producto& clave, Criterio c, int& comparaciones) {
    int izq = 0, der = arr.getTamano() - 1;
    while (izq <= der) {
        int medio = izq + (der - izq) / 2;
        comparaciones++;
        int r = comparar(arr.obtener(medio), clave, c);
        if (r == 0) return medio;
        if (r < 0) izq = medio + 1;
        else       der = medio - 1;
    }
    return -1;
}
struct Pedido {
    int numero = 0;
    string cliente;
    int codigoProducto = 0;
    string nombreProducto;
    int cantidad = 0;
    double precioUnitario = 0.0;
    double total = 0.0;
    string estado = "Pendiente";
};

struct NodoPedido {
    Pedido dato;
    NodoPedido* siguiente;
    explicit NodoPedido(const Pedido& p) : dato(p), siguiente(nullptr) {}
};

void encabezadoPedidos() {
    cout << columna("N°", 6) << columna("Cliente", 18) << columna("Producto", 20)
        << derecha("Cant", 5) << derecha("P.Unit", 10) << derecha("Total", 11) << "  Estado\n"
        << string(82, '-') << "\n";
}

void mostrarPedido(const Pedido& p) {
    cout << columna(to_string(p.numero), 6) << columna(p.cliente, 18) << columna(p.nombreProducto, 20)
        << derecha(to_string(p.cantidad), 5) << derecha(dinero(p.precioUnitario), 10)
        << derecha(dinero(p.total), 11) << "  " << p.estado << "\n";
}

void fichaPedido(const Pedido& p) {
    cout << "  Número          : " << p.numero << "\n"
        << "  Cliente         : " << p.cliente << "\n"
        << "  Producto        : " << p.nombreProducto << " (cód. " << p.codigoProducto << ")\n"
        << "  Cantidad        : " << p.cantidad << "\n"
        << "  Precio unitario : " << dinero(p.precioUnitario) << "\n"
        << "  Total           : " << dinero(p.total) << "\n"
        << "  Estado          : " << p.estado << "\n";
}

class ColaPedidos {
    NodoPedido* frente;
    NodoPedido* final;
    int cantidad;

public:
    ColaPedidos() : frente(nullptr), final(nullptr), cantidad(0) {}
    ~ColaPedidos() {
        Pedido tmp;
        while (desencolar(tmp)) {}
    }
    ColaPedidos(const ColaPedidos&) = delete;
    ColaPedidos& operator=(const ColaPedidos&) = delete;

    void encolar(const Pedido& p) {
        NodoPedido* nuevo = new NodoPedido(p);
        if (final == nullptr) frente = nuevo;
        else final->siguiente = nuevo;
        final = nuevo;
        cantidad++;
    }

    bool desencolar(Pedido& salida) {
        if (frente == nullptr) return false;
        NodoPedido* aux = frente;
        salida = aux->dato;
        frente = frente->siguiente;
        if (frente == nullptr) final = nullptr;
        delete aux;
        cantidad--;
        return true;
    }

    Pedido* verFrente() { return frente ? &frente->dato : nullptr; }
    bool estaVacia() const { return frente == nullptr; }
    int getCantidad() const { return cantidad; }

    void mostrar() const {
        for (NodoPedido* n = frente; n != nullptr; n = n->siguiente) mostrarPedido(n->dato);
    }

    Pedido* buscar(int numero) {
        for (NodoPedido* n = frente; n != nullptr; n = n->siguiente)
            if (n->dato.numero == numero) return &n->dato;
        return nullptr;
    }
};
class ListaPedidos {
    NodoPedido* cabeza;
    int cantidad;

public:
    ListaPedidos() : cabeza(nullptr), cantidad(0) {}
    ~ListaPedidos() {
        while (cabeza != nullptr) {
            NodoPedido* aux = cabeza;
            cabeza = cabeza->siguiente;
            delete aux;
        }
    }
    ListaPedidos(const ListaPedidos&) = delete;
    ListaPedidos& operator=(const ListaPedidos&) = delete;

    void agregar(const Pedido& p) {
        NodoPedido* nuevo = new NodoPedido(p);
        if (cabeza == nullptr) {
            cabeza = nuevo;
        }
        else {
            NodoPedido* n = cabeza;
            while (n->siguiente != nullptr) n = n->siguiente;
            n->siguiente = nuevo;
        }
        cantidad++;
    }

    void mostrar() const {
        for (NodoPedido* n = cabeza; n != nullptr; n = n->siguiente) mostrarPedido(n->dato);
    }

    Pedido* buscar(int numero) {
        for (NodoPedido* n = cabeza; n != nullptr; n = n->siguiente)
            if (n->dato.numero == numero) return &n->dato;
        return nullptr;
    }

    bool eliminar(int numero) {
        NodoPedido* anterior = nullptr;
        NodoPedido* actual = cabeza;
        while (actual != nullptr && actual->dato.numero != numero) {
            anterior = actual;
            actual = actual->siguiente;
        }
        if (actual == nullptr) return false;
        if (anterior == nullptr) cabeza = actual->siguiente;
        else anterior->siguiente = actual->siguiente;
        delete actual;
        cantidad--;
        return true;
    }

    bool estaVacia() const { return cabeza == nullptr; }
    int getCantidad() const { return cantidad; }
};

struct NodoOperacion {
    string hora;
    string descripcion;
    NodoOperacion* siguiente;
};

class PilaHistorial {
    NodoOperacion* tope;
    int cantidad;

public:
    PilaHistorial() : tope(nullptr), cantidad(0) {}
    ~PilaHistorial() {
        while (tope != nullptr) {
            NodoOperacion* aux = tope;
            tope = tope->siguiente;
            delete aux;
        }
    }
    PilaHistorial(const PilaHistorial&) = delete;
    PilaHistorial& operator=(const PilaHistorial&) = delete;

    void apilar(const string& descripcion) {
        tope = new NodoOperacion{ horaActual(), descripcion, tope };
        cantidad++;
    }

    void mostrar() const {
        int i = cantidad;
        for (NodoOperacion* n = tope; n != nullptr; n = n->siguiente, i--)
            cout << "  " << setw(3) << i << ". [" << n->hora << "] " << n->descripcion << "\n";
    }

    bool estaVacia() const { return tope == nullptr; }
    int getCantidad() const { return cantidad; }
};
struct NodoArbol {
    Producto dato;
    NodoArbol* izquierdo;
    NodoArbol* derecho;
    explicit NodoArbol(const Producto& p) : dato(p), izquierdo(nullptr), derecho(nullptr) {}
};

class ArbolProductos {
    NodoArbol* raiz;
    int cantidad;

    bool insertar(NodoArbol*& nodo, const Producto& p) {
        if (nodo == nullptr) {
            nodo = new NodoArbol(p);
            return true;
        }
        if (p.codigo < nodo->dato.codigo) return insertar(nodo->izquierdo, p);
        if (p.codigo > nodo->dato.codigo) return insertar(nodo->derecho, p);
        return false;
    }

    void inorden(NodoArbol* n) const {
        if (!n) return;
        inorden(n->izquierdo);
        mostrarProducto(n->dato);
        inorden(n->derecho);
    }
    void preorden(NodoArbol* n) const {
        if (!n) return;
        mostrarProducto(n->dato);
        preorden(n->izquierdo);
        preorden(n->derecho);
    }
    void postorden(NodoArbol* n) const {
        if (!n) return;
        postorden(n->izquierdo);
        postorden(n->derecho);
        mostrarProducto(n->dato);
    }
    int altura(NodoArbol* n) const {
        if (!n) return 0;
        int a = altura(n->izquierdo), b = altura(n->derecho);
        return 1 + (a > b ? a : b);
    }
    void destruir(NodoArbol* n) {
        if (!n) return;
        destruir(n->izquierdo);
        destruir(n->derecho);
        delete n;
    }

public:
    ArbolProductos() : raiz(nullptr), cantidad(0) {}
    ~ArbolProductos() { destruir(raiz); }
    ArbolProductos(const ArbolProductos&) = delete;
    ArbolProductos& operator=(const ArbolProductos&) = delete;

    bool insertar(const Producto& p) {
        bool ok = insertar(raiz, p);
        if (ok) cantidad++;
        return ok;
    }

    const Producto* buscar(int codigo, int& comparaciones) const {
        NodoArbol* n = raiz;
        while (n != nullptr) {
            comparaciones++;
            if (codigo == n->dato.codigo) return &n->dato;
            n = (codigo < n->dato.codigo) ? n->izquierdo : n->derecho;
        }
        return nullptr;
    }
    const Producto* buscar(int codigo) const {
        int ignorar = 0;
        return buscar(codigo, ignorar);
    }

    void mostrarInorden() const { inorden(raiz); }
    void mostrarPreorden() const { preorden(raiz); }
    void mostrarPostorden() const { postorden(raiz); }
    int getAltura() const { return altura(raiz); }
    int getCantidad() const { return cantidad; }
    bool estaVacio() const { return raiz == nullptr; }
};

struct Sistema {
    ArregloProductos productos;
    ArbolProductos arbol;
    ColaPedidos pendientes;
    ListaPedidos procesados;
    PilaHistorial historial;
    int siguienteNumeroPedido = 1;
    Criterio ordenActual = SIN_ORDEN;
};
bool agregarProducto(Sistema& s, const Producto& p) {
    if (s.arbol.buscar(p.codigo) != nullptr) return false;
    s.productos.agregar(p);
    s.arbol.insertar(p);
    s.ordenActual = SIN_ORDEN;
    s.historial.apilar("Producto registrado: " + to_string(p.codigo) + " - " + p.nombre);
    return true;
}

void registrarProducto(Sistema& s) {
    titulo("REGISTRAR PRODUCTO");
    Producto p;
    p.codigo = leerEntero("Código (1-999999): ", 1, 999999);
    if (s.arbol.buscar(p.codigo) != nullptr) {
        cout << "  ! Ya existe un producto con el código " << p.codigo << ".\n";
        return;
    }
    p.nombre = leerTexto("Nombre: ");
    p.categoria = leerTexto("Categoría: ");
    p.precio = leerDecimal("Precio: ", 0.0);
    p.disponible = leerSiNo("¿Disponible?");
    agregarProducto(s, p);
    cout << "\n  Producto registrado (arreglo: " << s.productos.getTamano() << "/"
        << s.productos.getCapacidad() << " posiciones usadas; también insertado en el árbol).\n";
}

void listarProductos(Sistema& s) {
    titulo("LISTA DE PRODUCTOS");
    if (s.productos.estaVacio()) {
        cout << "  No hay productos registrados.\n";
        return;
    }
    cout << "  Orden actual: " << nombreCriterio(s.ordenActual) << "\n\n";
    encabezadoProductos();
    for (int i = 0; i < s.productos.getTamano(); i++) mostrarProducto(s.productos.obtener(i));
    cout << "\n  Total: " << s.productos.getTamano() << " producto(s).\n";
}

void consultarProducto(Sistema& s) {
    titulo("CONSULTAR PRODUCTO");
    if (s.productos.estaVacio()) {
        cout << "  No hay productos registrados.\n";
        return;
    }
    Producto clave;
    clave.codigo = leerEntero("Código del producto: ", 1, 999999);
    int comp = 0;
    int i = busquedaSecuencial(s.productos, clave, POR_CODIGO, 0, comp);
    if (i == -1) {
        cout << "  No existe un producto con ese código.\n";
        return;
    }
    cout << "\n";
    fichaProducto(s.productos.obtener(i));
}

void cargarEjemplos(Sistema& s) {
    titulo("CARGAR DATOS DE EJEMPLO");
    Producto ejemplos[] = {
        { 105, "Hamburguesa clásica", "Comida",  8.50, true },
        { 102, "Café americano",      "Bebidas", 2.25, true },
        { 110, "Pizza personal",      "Comida",  9.75, true },
        { 101, "Agua mineral",        "Bebidas", 1.50, true },
        { 108, "Pastel de chocolate", "Postres", 4.00, false },
        { 103, "Ensalada César",      "Comida",  6.80, true },
        { 112, "Té helado",           "Bebidas", 2.25, true },
    };
    int agregados = 0;
    for (const Producto& p : ejemplos)
        if (agregarProducto(s, p)) agregados++;
    cout << "  Se agregaron " << agregados << " producto(s) de ejemplo"
        << (agregados < 7 ? " (los demás ya existían)" : "") << ".\n";
}

void menuProductos(Sistema& s) {
    int op;
    do {
        titulo("MENÚ DE PRODUCTOS");
        cout << "  1. Registrar producto\n"
            << "  2. Listar productos\n"
            << "  3. Consultar producto por código\n"
            << "  0. Volver\n";
        op = leerEntero("Opción: ", 0, 3);
        switch (op) {
        case 1: registrarProducto(s); pausar(); break;
        case 2: listarProductos(s);   pausar(); break;
        case 3: consultarProducto(s); pausar(); break;
        }
    } while (op != 0);
}

Criterio elegirCriterio() {
    cout << "  Criterio:  1. Código   2. Nombre   3. Precio\n";
    return (Criterio)leerEntero("Elige el criterio: ", 1, 3);
}

Producto leerClave(Criterio c) {
    Producto clave;
    switch (c) {
    case POR_CODIGO: clave.codigo = leerEntero("Código a buscar: ", 1, 999999); break;
    case POR_NOMBRE: clave.nombre = leerTexto("Nombre a buscar: ");             break;
    case POR_PRECIO: clave.precio = leerDecimal("Precio a buscar: ", 0.0);      break;
    default: break;
    }
    return clave;
}

void ordenar(Sistema& s, Criterio c) {
    quickSort(s.productos, 0, s.productos.getTamano() - 1, c);
    s.ordenActual = c;
    s.historial.apilar("Productos ordenados por " + nombreCriterio(c) + " (QuickSort)");
}

void ordenarProductos(Sistema& s) {
    titulo("ORDENAR PRODUCTOS (QuickSort)");
    if (s.productos.estaVacio()) {
        cout << "  No hay productos registrados.\n";
        return;
    }
    ordenar(s, elegirCriterio());
    cout << "\n  Productos ordenados por " << nombreCriterio(s.ordenActual) << ":\n\n";
    encabezadoProductos();
    for (int i = 0; i < s.productos.getTamano(); i++) mostrarProducto(s.productos.obtener(i));
}

void buscarSecuencial(Sistema& s) {
    titulo("BÚSQUEDA SECUENCIAL");
    if (s.productos.estaVacio()) {
        cout << "  No hay productos registrados.\n";
        return;
    }
    Criterio c = elegirCriterio();
    Producto clave = leerClave(c);
    int comparaciones = 0, encontrados = 0;
    for (int i = busquedaSecuencial(s.productos, clave, c, 0, comparaciones); i != -1;
        i = busquedaSecuencial(s.productos, clave, c, i + 1, comparaciones)) {
        if (encontrados == 0) { cout << "\n"; encabezadoProductos(); }
        mostrarProducto(s.productos.obtener(i));
        encontrados++;
    }
    if (encontrados == 0) cout << "\n  No se encontraron coincidencias.\n";
    else cout << "\n  Coincidencias: " << encontrados << "\n";
    cout << "  Comparaciones realizadas: " << comparaciones << "\n";
}

void buscarBinaria(Sistema& s) {
    titulo("BÚSQUEDA BINARIA");
    if (s.productos.estaVacio()) {
        cout << "  No hay productos registrados.\n";
        return;
    }
    Criterio c = elegirCriterio();
    if (s.ordenActual != c) {
        ordenar(s, c);
        cout << "  (Se ordenaron los productos por " << nombreCriterio(c)
            << " antes de buscar, como requiere la búsqueda binaria)\n";
    }
    Producto clave = leerClave(c);
    int comparaciones = 0;
    int i = busquedaBinaria(s.productos, clave, c, comparaciones);
    if (i == -1) {
        cout << "\n  No se encontraron coincidencias.\n";
    }
    else {
        int ini = i, fin = i;
        while (ini > 0 && comparar(s.productos.obtener(ini - 1), clave, c) == 0) ini--;
        while (fin < s.productos.getTamano() - 1 && comparar(s.productos.obtener(fin + 1), clave, c) == 0) fin++;
        cout << "\n";
        encabezadoProductos();
        for (int k = ini; k <= fin; k++) mostrarProducto(s.productos.obtener(k));
        cout << "\n  Coincidencias: " << (fin - ini + 1) << " (encontrado en la posición " << i << ")\n";
    }
    cout << "  Comparaciones de la búsqueda binaria: " << comparaciones << "\n";
}

void menuOrdenBusqueda(Sistema& s) {
    int op;
    do {
        titulo("ORDENAMIENTO Y BÚSQUEDA");
        cout << "  Orden actual: " << nombreCriterio(s.ordenActual) << "\n\n"
            << "  1. Ordenar productos (QuickSort)\n"
            << "  2. Búsqueda secuencial\n"
            << "  3. Búsqueda binaria\n"
            << "  0. Volver\n";
        op = leerEntero("Opción: ", 0, 3);
        switch (op) {
        case 1: ordenarProductos(s); pausar(); break;
        case 2: buscarSecuencial(s); pausar(); break;
        case 3: buscarBinaria(s);    pausar(); break;
        }
    } while (op != 0);
}
void registrarPedido(Sistema& s) {
    titulo("REGISTRAR PEDIDO");
    if (s.productos.estaVacio()) {
        cout << "  Primero registra productos.\n";
        return;
    }
    cout << "  Productos disponibles:\n\n";
    encabezadoProductos();
    int disponibles = 0;
    for (int i = 0; i < s.productos.getTamano(); i++) {
        if (s.productos.obtener(i).disponible) {
            mostrarProducto(s.productos.obtener(i));
            disponibles++;
        }
    }
    if (disponibles == 0) {
        cout << "  (ninguno)\n\n  No hay productos disponibles para pedir.\n";
        return;
    }
    cout << "\n";

    int codigo = leerEntero("Código del producto: ", 1, 999999);
    const Producto* prod = s.arbol.buscar(codigo);
    if (prod == nullptr) {
        cout << "  ! No existe un producto con ese código.\n";
        return;
    }
    if (!prod->disponible) {
        cout << "  ! El producto \"" << prod->nombre << "\" no está disponible.\n";
        return;
    }

    Pedido p;
    p.numero = s.siguienteNumeroPedido++;
    p.cliente = leerTexto("Nombre del cliente: ");
    p.codigoProducto = prod->codigo;
    p.nombreProducto = prod->nombre;
    p.cantidad = leerEntero("Cantidad: ", 1, 100000);
    p.precioUnitario = prod->precio;
    p.total = p.cantidad * p.precioUnitario;
    p.estado = "Pendiente";

    s.pendientes.encolar(p);
    s.historial.apilar("Pedido #" + to_string(p.numero) + " registrado (" + p.cliente +
        ", " + to_string(p.cantidad) + " x " + p.nombreProducto + ")");

    cout << "\n  Pedido agregado a la cola:\n";
    fichaPedido(p);
    cout << "  Posición en la cola: " << s.pendientes.getCantidad() << "\n";
}

void verPendientes(Sistema& s) {
    titulo("PEDIDOS PENDIENTES (COLA)");
    if (s.pendientes.estaVacia()) {
        cout << "  No hay pedidos pendientes.\n";
        return;
    }
    encabezadoPedidos();
    s.pendientes.mostrar();
    cout << "\n  Pendientes: " << s.pendientes.getCantidad()
        << "   |   Sigue: pedido #" << s.pendientes.verFrente()->numero << "\n";
}

void verSiguiente(Sistema& s) {
    titulo("SIGUIENTE PEDIDO A ATENDER");
    Pedido* p = s.pendientes.verFrente();
    if (p == nullptr) {
        cout << "  No hay pedidos pendientes.\n";
        return;
    }
    fichaPedido(*p);
}

void atenderPedido(Sistema& s) {
    titulo("ATENDER PEDIDO (FIFO)");
    Pedido p;
    if (!s.pendientes.desencolar(p)) {
        cout << "  No hay pedidos pendientes.\n";
        return;
    }
    p.estado = "Entregado";
    s.procesados.agregar(p);
    s.historial.apilar("Pedido #" + to_string(p.numero) + " atendido y entregado a " + p.cliente);

    cout << "  Pedido atendido:\n";
    fichaPedido(p);
    cout << "\n  Pendientes restantes: " << s.pendientes.getCantidad() << "\n";
    if (Pedido* sig = s.pendientes.verFrente())
        cout << "  Siguiente en la cola: pedido #" << sig->numero << " (" << sig->cliente << ")\n";
}

void menuAtencion(Sistema& s) {
    int op;
    do {
        titulo("ATENCIÓN DE PEDIDOS");
        cout << "  Pendientes en cola: " << s.pendientes.getCantidad() << "\n\n"
            << "  1. Ver pedidos pendientes\n"
            << "  2. Ver siguiente pedido\n"
            << "  3. Atender siguiente pedido\n"
            << "  0. Volver\n";
        op = leerEntero("Opción: ", 0, 3);
        switch (op) {
        case 1: verPendientes(s); pausar(); break;
        case 2: verSiguiente(s);  pausar(); break;
        case 3: atenderPedido(s); pausar(); break;
        }
    } while (op != 0);
}

Pedido* buscarPedido(Sistema& s, int numero) {
    Pedido* p = s.pendientes.buscar(numero);
    return p ? p : s.procesados.buscar(numero);
}

void mostrarTodosPedidos(Sistema& s) {
    titulo("TODOS LOS PEDIDOS");
    if (s.pendientes.estaVacia() && s.procesados.estaVacia()) {
        cout << "  No hay pedidos registrados.\n";
        return;
    }
    encabezadoPedidos();
    s.procesados.mostrar();
    s.pendientes.mostrar();
    cout << "\n  Procesados: " << s.procesados.getCantidad()
        << "   |   Pendientes: " << s.pendientes.getCantidad() << "\n";
}

void mostrarProcesados(Sistema& s) {
    titulo("PEDIDOS PROCESADOS (LISTA ENLAZADA)");
    if (s.procesados.estaVacia()) {
        cout << "  No hay pedidos procesados.\n";
        return;
    }
    encabezadoPedidos();
    s.procesados.mostrar();
    cout << "\n  Procesados: " << s.procesados.getCantidad() << "\n";
}

void buscarPedidoPorNumero(Sistema& s) {
    titulo("BUSCAR PEDIDO");
    Pedido* p = buscarPedido(s, leerEntero("Número de pedido: ", 1, 1000000));
    if (p == nullptr) {
        cout << "  No existe un pedido con ese número.\n";
        return;
    }
    cout << "\n";
    fichaPedido(*p);
}

void consultarEstado(Sistema& s) {
    titulo("CONSULTAR ESTADO DE PEDIDO");
    int numero = leerEntero("Número de pedido: ", 1, 1000000);
    Pedido* p = buscarPedido(s, numero);
    if (p == nullptr) {
        cout << "  No existe un pedido con ese número.\n";
        return;
    }
    cout << "\n  El pedido #" << numero << " de " << p->cliente << " está: " << p->estado << "\n";
}

void eliminarProcesado(Sistema& s) {
    titulo("ELIMINAR PEDIDO PROCESADO");
    if (s.procesados.estaVacia()) {
        cout << "  No hay pedidos procesados.\n";
        return;
    }
    encabezadoPedidos();
    s.procesados.mostrar();
    cout << "\n";
    int numero = leerEntero("Número del pedido a eliminar: ", 1, 1000000);
    if (s.pendientes.buscar(numero) != nullptr) {
        cout << "  ! Ese pedido sigue pendiente; solo se eliminan pedidos procesados.\n";
        return;
    }
    if (s.procesados.buscar(numero) == nullptr) {
        cout << "  No existe un pedido procesado con ese número.\n";
        return;
    }
    if (!leerSiNo("¿Eliminar el pedido #" + to_string(numero) + "?")) {
        cout << "  Operación cancelada.\n";
        return;
    }
    s.procesados.eliminar(numero);
    s.historial.apilar("Pedido procesado #" + to_string(numero) + " eliminado");
    cout << "  Pedido #" << numero << " eliminado de la lista de procesados.\n";
}

void menuConsultas(Sistema& s) {
    int op;
    do {
        titulo("CONSULTAS DE PEDIDOS");
        cout << "  1. Mostrar todos los pedidos\n"
            << "  2. Mostrar pendientes\n"
            << "  3. Mostrar procesados\n"
            << "  4. Buscar pedido por número\n"
            << "  5. Consultar estado de un pedido\n"
            << "  6. Eliminar pedido procesado\n"
            << "  0. Volver\n";
        op = leerEntero("Opción: ", 0, 6);
        switch (op) {
        case 1: mostrarTodosPedidos(s);   pausar(); break;
        case 2: verPendientes(s);         pausar(); break;
        case 3: mostrarProcesados(s);     pausar(); break;
        case 4: buscarPedidoPorNumero(s); pausar(); break;
        case 5: consultarEstado(s);       pausar(); break;
        case 6: eliminarProcesado(s);     pausar(); break;
        }
    } while (op != 0);
}

void mostrarHistorial(Sistema& s) {
    titulo("HISTORIAL (más reciente primero)");
    if (s.historial.estaVacia()) {
        cout << "  No hay operaciones registradas.\n";
        return;
    }
    s.historial.mostrar();
    cout << "\n  Total de operaciones: " << s.historial.getCantidad() << "\n";
}
void buscarEnArbol(Sistema& s) {
    titulo("BUSCAR EN EL ÁRBOL");
    if (s.arbol.estaVacio()) {
        cout << "  El árbol está vacío.\n";
        return;
    }
    int comparaciones = 0;
    const Producto* p = s.arbol.buscar(leerEntero("Código a buscar: ", 1, 999999), comparaciones);
    if (p == nullptr) cout << "\n  No se encontró el producto.\n";
    else { cout << "\n"; fichaProducto(*p); }
    cout << "  Nodos visitados: " << comparaciones << "\n";
}

void recorrido(Sistema& s, int tipo) {
    const char* nombres[] = { "", "INORDEN (izq - raíz - der)", "PREORDEN (raíz - izq - der)",
                             "POSTORDEN (izq - der - raíz)" };
    titulo(string("RECORRIDO ") + nombres[tipo]);
    if (s.arbol.estaVacio()) {
        cout << "  El árbol está vacío.\n";
        return;
    }
    encabezadoProductos();
    if (tipo == 1) s.arbol.mostrarInorden();
    else if (tipo == 2) s.arbol.mostrarPreorden();
    else s.arbol.mostrarPostorden();
    cout << "\n  Nodos: " << s.arbol.getCantidad() << "   |   Altura: " << s.arbol.getAltura() << "\n";
}

void menuArbol(Sistema& s) {
    int op;
    do {
        titulo("ÁRBOL DE PRODUCTOS (ABB por código)");
        cout << "  1. Insertar producto\n"
            << "  2. Buscar producto por código\n"
            << "  3. Mostrar recorrido inorden\n"
            << "  4. Mostrar recorrido preorden\n"
            << "  5. Mostrar recorrido postorden\n"
            << "  0. Volver\n";
        op = leerEntero("Opción: ", 0, 5);
        switch (op) {
        case 1: registrarProducto(s); pausar(); break;
        case 2: buscarEnArbol(s);     pausar(); break;
        case 3: case 4: case 5: recorrido(s, op - 2); pausar(); break;
        }
    } while (op != 0);
}

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif
    Sistema s;
    int op;
    do {
        titulo("SISTEMA DE PRODUCTOS Y PEDIDOS");
        cout << "  Productos: " << s.productos.getTamano()
            << "  |  Pendientes: " << s.pendientes.getCantidad()
            << "  |  Procesados: " << s.procesados.getCantidad() << "\n\n"
            << "  1. Menú de productos\n"
            << "  2. Ordenamiento y búsqueda\n"
            << "  3. Registrar pedido\n"
            << "  4. Atención de pedidos\n"
            << "  5. Consultas de pedidos\n"
            << "  6. Historial de operaciones\n"
            << "  7. Árbol de productos\n"
            << "  8. Cargar productos de ejemplo\n"
            << "  0. Salir\n";
        op = leerEntero("Opción: ", 0, 8);
        switch (op) {
        case 1: menuProductos(s);     break;
        case 2: menuOrdenBusqueda(s); break;
        case 3: registrarPedido(s);   pausar(); break;
        case 4: menuAtencion(s);      break;
        case 5: menuConsultas(s);     break;
        case 6: mostrarHistorial(s);  pausar(); break;
        case 7: menuArbol(s);         break;
        case 8: cargarEjemplos(s);    pausar(); break;
        }
    } while (op != 0);
    cout << "\n  ¡Hasta luego!\n";
    return 0;
}