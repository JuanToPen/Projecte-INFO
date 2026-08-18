#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cctype>
#include <cmath>
using namespace std;

// Añadir un menu para comparar 2 peliculas
// Añadir las estadisticas (max valor de cada cosa, % de peliculas de cada genero, etc.)

struct T_Datos
{
    string titol;
    vector<string> genere;
    vector<string> palabrasclave;
};

struct T_Datos2
{
    int budget, popularidad, rate;
};
struct T_Datos3
{
    long long int revenue;
    int runtime, vote_count;
};

struct T_vector
{
    vector<T_Datos> datos;
    vector<T_Datos2> datos2;
    vector<T_Datos3> datos3;
};

struct T_palabrasClave
{
    string titulo;
    int cont;
    vector<string> palabrasClave;
};

struct T_valoracion
{
    string titulo;
    int rate;
};

struct T_presupuesto
{
    string titulo;
    int budget;
};

struct T_genero
{
    string genero;
    int cont;
    double porcentaje;
};

struct T_beneficio
{
    string titulo;
    long long beneficio;
};

T_vector llegir_fitxer(const string &, const string &, const string &); // lectura
vector<string> separador(const string &str);
void rango(int, int, int, T_vector &);
void palabrasClaveFuncion(T_vector &, const vector<string> &, vector<T_palabrasClave> &);
void generoFuncion(T_vector &, string, vector<string> &);
void valoracion(const T_vector &vectores, T_valoracion &v);
void presupuesto(const T_vector &vectores, T_presupuesto &p);
void generoPorcentaje(const T_vector &vectores, vector<T_genero> &generos);
double correlacion(const T_vector &vectores);
void beneficio(const T_vector &vectores, vector<T_beneficio> &ben, string &benMaxTitulo, long long &benMax);
void quitar(T_vector &vectores, string titulo);

void imprimirVector(vector<T_Datos> &, int); // impresion
void imprimirVector(vector<T_Datos2> &, int);
void imprimirVector(vector<T_Datos3> &, int);

void menu_principal(T_vector &vectores); // menus
void menu_busqueda(T_vector &vectores);
void comparacion_peliculas(T_vector &vectores);
void menu_modificar(T_vector &vectores);
void menu_estadistica(T_vector &vectores);
void menu2_nombre(T_vector &vectores, int &entrada_int, string &entrada);
void regresar_menu(T_vector &vectores);
void buscador(int &entrada_int, int &salida, string &entrada, T_vector &vectores);

int main()
{
    T_vector vectores = llegir_fitxer("fitxers/bases .txt/base1.txt", "fitxers/bases .txt/base2.txt", "fitxers/bases .txt/base3.txt");
    menu_principal(vectores);
    return 0;
}
// menu
void menu_principal(T_vector &vectores)
{
    int menu;
    int salida, entrada_int;
    cout << "Bienvenido a la base de datos de peliculas" << endl;
    cout << "Que deseas hacer?" << endl;
    cout << "1. Buscar" << endl;
    cout << "2. Comparar 2 peliculas" << endl;
    cout << "3. Consultar estadisticas" << endl;
    cout << "4. Anadir/Quitar una pelicula" << endl;
    cout << "5. Salir" << endl;
    cin >> menu;
    if (menu == 1)
    {
        menu_busqueda(vectores);
    }
    else if (menu == 2)
    {
        comparacion_peliculas(vectores);
    }
    else if (menu == 3)
    {
        menu_estadistica(vectores);
    }
    else if (menu == 4)
    {
        menu_modificar(vectores);
    }
    else if (menu == 5)
    {
        cout << "Gracias por usar la base de datos!" << endl;
        return;
    }
    else
    {
        cout << "Opcion no valida" << endl;
    }
}

void menu_modificar(T_vector &vectores)
{
    int entrada_int;
    string entrada;
    cout << "1. Quitar pelicula" << endl;
    cout << "2. Anadir pelicula" << endl;
    cin >> entrada_int;
    if (entrada_int == 1)
    {
        string titulo;
        cout << "Titulo de pelicula: ";
        cin >> titulo;
        quitar(vectores, titulo);
        regresar_menu(vectores);
    }
    else if (entrada_int == 2)
    {
        int generosNum, palabrasClaveNum;
        string genero, palabraClaveStr;
        T_Datos d;
        T_Datos2 d2;
        T_Datos3 d3;

        cout << endl;
        cout << "Titulo: ";
        cin >> d.titol;
        cout << "Presupuesto (budget) [tipo int]: ";
        cin >> d2.budget;
        cout << "Cuantos generos: ";
        cin >> generosNum;
        cout << "- Debe ser en ingles -" << endl;
        for (int i = 0; i < generosNum; i++)
        {
            cout << "Genero " << i + 1 << ": ";
            cin >> genero;
            d.genere.push_back(genero);
        }
        cout << "Cuantas palabras clave: ";
        cin >> palabrasClaveNum;
        cout << "En ingles y para espacios usa '_'" << endl;
        for (int i = 0; i < palabrasClaveNum; i++)
        {
            cout << "Palabra clave " << i + 1 << ": ";
            cin >> palabraClaveStr;
            d.palabrasclave.push_back(palabraClaveStr);
        }
        cout << "Popularidad [tipo int]: ";
        cin >> d2.popularidad;
        cout << "Ganancia (revenue) [tipo long long int]: ";
        cin >> d3.revenue;
        cout << "Duracion (runtime) [tipo int]: ";
        cin >> d3.runtime;
        cout << "Valoracion (vote_average) [tipo int]: ";
        cin >> d2.rate;
        cout << "# votos (vote_count) [tipo int]: ";
        cin >> d3.vote_count;

        vectores.datos.push_back(d);
        vectores.datos2.push_back(d2);
        vectores.datos3.push_back(d3);

        regresar_menu(vectores);
    }
    else
    {
        cout << "Opcion no valida" << endl;
        return;
    }
}

void quitar(T_vector &vectores, string titulo)
{
    for (int i = 0; i < vectores.datos.size(); i++)
    {
        if (vectores.datos[i].titol == titulo)
        {
            vectores.datos.erase(vectores.datos.begin() + i);
            vectores.datos2.erase(vectores.datos2.begin() + i);
            vectores.datos3.erase(vectores.datos3.begin() + i);
        }
    }
};

void menu_estadistica(T_vector &vectores)
{
    int entrada_int;
    string entrada;
    cout << "Consultar: " << endl;
    cout << "1. Valoracion mas alta" << endl;
    cout << "2. Presupuesto mas alto" << endl;
    cout << "3. Beneficio mas alto" << endl;
    cout << "4. % cada genero" << endl;
    cout << "5. Relacion presupuesto / valoracion" << endl;
    cin >> entrada_int;
    if (entrada_int == 1)
    {
        T_valoracion val;
        valoracion(vectores, val);
        cout << endl;
        cout << "La pelicula con valoracion mas alta:" << endl
             << endl;
        cout << "Titlo: " << val.titulo << endl;
        cout << "Valoracion: " << val.rate << endl;
        regresar_menu(vectores);
    }
    else if (entrada_int == 2)
    {
        T_presupuesto pres;
        presupuesto(vectores, pres);
        cout << endl;
        cout << "La pelicula con presupuesto mas alto:" << endl
             << endl;
        cout << "Titlo: " << pres.titulo << endl;
        cout << "Presupuesto: " << pres.budget << endl;
        regresar_menu(vectores);
    }
    else if (entrada_int == 3)
    {
        string beneficioMaxTitulo;
        long long beneficioMax;
        vector<T_beneficio> ben;
        beneficio(vectores, ben, beneficioMaxTitulo, beneficioMax);
        cout << "La pelicula con mas beneficio es: " << endl
             << endl;
        cout << "Titulo: " << beneficioMaxTitulo << endl;
        cout << "Beneficio: " << beneficioMax << endl;
        regresar_menu(vectores);
    }
    else if (entrada_int == 4)
    {
        vector<T_genero> generos;
        generoPorcentaje(vectores, generos);
        cout << "Porcentaje de cada genero: " << endl
             << endl;
        for (int i = 0; i < generos.size(); i++)
        {
            cout << "Genero: " << generos[i].genero << endl;
            cout << "Porcentaje: " << generos[i].porcentaje << " %" << endl;
            cout << endl;
        }
        regresar_menu(vectores);
    }
    else if (entrada_int == 5)
    {
        cout << "La correlacion de parson es: " << endl;
        cout << correlacion(vectores) << endl;
        cout << "Indicando una correlacion positiva muy debil o practicamente nula" << endl;
        regresar_menu(vectores);
    }
    else
    {
        cout << "Opcion no valida" << endl;
        return;
    }
}

void beneficio(const T_vector &vectores, vector<T_beneficio> &ben, string &benMaxTitulo, long long &benMax)
{
    T_beneficio b;
    for (int i = 0; i < vectores.datos.size(); i++)
    {
        b.beneficio = 0;
        b.beneficio = vectores.datos3[i].revenue - vectores.datos2[i].budget;
        b.titulo = vectores.datos[i].titol;
        ben.push_back(b);
    }
    benMax = ben[0].beneficio;
    benMaxTitulo = ben[0].titulo;
    for (int j = 0; j < ben.size(); j++)
    {
        if (ben[j].beneficio > benMax)
        {
            benMax = ben[j].beneficio;
            benMaxTitulo = ben[j].titulo;
        }
    }
};

void generoPorcentaje(const T_vector &vectores, vector<T_genero> &generos)
{
    int generoTot = 0;
    for (int i = 0; i < vectores.datos.size(); i++)
    {
        for (int j = 0; j < vectores.datos[i].genere.size(); ++j)
        {
            const string &gen = vectores.datos[i].genere[j];
            bool encontrado = false;

            for (int k = 0; k < generos.size(); ++k)
            {
                if (generos[k].genero == gen)
                {
                    generos[k].cont++;
                    encontrado = true;
                    break;
                }
            }

            if (!encontrado)
            {
                T_genero g;
                g.genero = gen;
                g.cont = 1;
                generos.push_back(g);
            }
            generoTot++;
        }
    }

    for (int i = 0; i < generos.size(); i++)
    {
        generos[i].porcentaje = 100.0 * generos[i].cont / generoTot;
    }
}

void valoracion(const T_vector &vectores, T_valoracion &v)
{
    int maxim = vectores.datos2[0].rate;
    string titulo = "";
    for (int i = 0; i < vectores.datos2.size(); i++)
    {
        if (vectores.datos2[i].rate > maxim)
        {
            maxim = vectores.datos2[i].rate;
            titulo = vectores.datos[i].titol;
        }
    }
    v.rate = maxim;
    v.titulo = titulo;
}

double correlacion(const T_vector &vectores)
{
    double sumX = 0.0, sumY = 0.0, mediaX = 0.0, mediaY = 0.0, num = 0.0, denx = 0.0, deny = 0.0;
    int N = vectores.datos2.size();
    for (int i = 0; i < N; i++)
    {
        sumX += vectores.datos2[i].budget;
        sumY += vectores.datos2[i].rate;
    }

    mediaX = sumX / N;
    mediaY = sumY / N;

    for (int i = 0; i < N; i++)
    {
        double dx = vectores.datos2[i].budget - mediaX;
        double dy = vectores.datos2[i].rate - mediaY;
        num += dx * dy;
        denx += dx * dx;
        deny += dy * dy;
    }
    return num / (sqrt(denx) * sqrt(deny));
};

void presupuesto(const T_vector &vectores, T_presupuesto &p)
{
    int maxim = vectores.datos2[0].budget;
    string titulo = "";
    for (int i = 0; i < vectores.datos2.size(); i++)
    {
        if (vectores.datos2[i].budget > maxim)
        {
            maxim = vectores.datos2[i].budget;
            titulo = vectores.datos[i].titol;
        }
    }
    p.budget = maxim;
    p.titulo = titulo;
}

void menu_busqueda(T_vector &vectores)
{
    int entrada_int, salida;
    string entrada;
    cout << "Busqueda por...: " << endl;
    cout << "1. Nombre" << endl;
    cout << "2. Genero" << endl;
    cout << "3. Keywords" << endl;
    cout << "4. Rango de presupuesto, popularidad, valoracion, duracion, ingresos o rating" << endl;
    cin >> entrada_int;
    if (entrada_int == 1)
    {
        cout << "Introduce el nombre de la pelicula (en ingles): ";
        cin >> entrada;
        menu2_nombre(vectores, entrada_int, entrada);
    }
    else if (entrada_int == 2)
    {
        cout << "Introduce el genero de la pelicula: ";
        cin >> entrada;
        buscador(entrada_int, salida, entrada, vectores);
    }
    else if (entrada_int == 3)
    {
        entrada = " ";
        buscador(entrada_int, salida, entrada, vectores);
    }
    else if (entrada_int == 4)
    {
        entrada = " ";
        buscador(entrada_int, salida, entrada, vectores);
    }
    else
    {
        cout << "Opcion no valida" << endl;
        return;
    }
}

void menu2_nombre(T_vector &vectores, int &entrada_int, string &entrada)
{
    int salida;

    cout << "Que dato deseas sobre esa pelicula?" << endl;
    cout << "1. Genero" << endl;
    cout << "2. Budget" << endl;
    cout << "3. Popularidad" << endl;
    cout << "4. Rate" << endl;
    cout << "5. Revenue" << endl;
    cout << "6. Runtime" << endl;
    cout << "7. Vote count" << endl;
    cout << "8. Keywords" << endl;
    cout << "9. Todos" << endl;
    cin >> salida;
    buscador(entrada_int, salida, entrada, vectores);
}

// buscador, adaptado a la salida deseada
void buscador(int &entrada_int, int &salida, string &entrada, T_vector &vectores)
{
    char respuesta;
    // busqueda por nombre
    if (entrada_int == 1)
    {
        for (int i = 0; i < vectores.datos.size(); i++)
        {
            if (vectores.datos[i].titol == entrada)
            {
                if (salida >= 1 && salida <= 8)
                {
                    cout << "|| Nombre: " << vectores.datos[i].titol << endl;
                    switch (salida)
                    {
                    case 1:
                        cout << "|| Genero: ";
                        for (int g = 0; g < vectores.datos[i].genere.size(); ++g)
                        {
                            cout << vectores.datos[i].genere[g] << ", ";
                        }
                        cout << endl;
                        break;
                    case 2:
                        cout << "  || Budget: " << vectores.datos2[i].budget << endl;
                        break;
                    case 3:
                        cout << "|| Popularidad: " << vectores.datos2[i].popularidad << endl;
                        break;
                    case 4:
                        cout << "|| Rate: " << vectores.datos2[i].rate << endl;
                        break;
                    case 5:
                        cout << "|| Revenue: " << vectores.datos3[i].revenue << endl;
                        break;
                    case 6:
                        cout << "|| Runtime: " << vectores.datos3[i].runtime << endl;
                        break;
                    case 7:
                        cout << "|| Vote count: " << vectores.datos3[i].vote_count << endl;
                        break;
                    case 8:
                        cout << " || Keywords: ";
                        for (int k = 0; k < vectores.datos[i].palabrasclave.size(); ++k)
                        {
                            cout << vectores.datos[i].palabrasclave[k] << ", ";
                        }
                        cout << endl;
                        break;
                    default:
                        cout << "|| Opcion no valida" << endl;
                        break;
                    }
                }
                else if (salida == 9)
                {
                    imprimirVector(vectores.datos, i);
                    imprimirVector(vectores.datos2, i);
                    imprimirVector(vectores.datos3, i);
                }
                cout << "Desea saber algo mas de esta pelicula(s/n)?" << endl;
                cin >> respuesta;
                // division del menu en varias funciones para poder volver a llamar a cada parte
                if (tolower(respuesta) == 's')
                {
                    menu2_nombre(vectores, entrada_int, entrada);
                }
                else if (tolower(respuesta) == 'n')
                {
                    regresar_menu(vectores);
                }
                else
                    return;
                return; // volver si se ha encontrado la pelicula
            }
        }
    } // busqueda por genero
    else if (entrada_int == 2)
    {
        vector<string> generosPelicula;
        string resp;
        char respuesta;
        generoFuncion(vectores, entrada, generosPelicula);
        if (generosPelicula.empty())
        {
            cout << "No se ha encontrado ninguna pelicula de ese genero" << endl;
            regresar_menu(vectores);
        }
        else
        {
            cout << "Hay " << generosPelicula.size() << " peliculas de ese genero" << endl;
            cout << endl;
            cout << "Quieres ver cuales son? (Si, No): ";
            cin >> resp;

            if (resp == "Si")
            {
                for (int i = 0; i < generosPelicula.size(); i++)
                {
                    cout << "[" << i + 1 << "]: " << generosPelicula[i] << endl;
                }
            }
        }
        cout << "Desea buscar por otro genero (s/n)?" << endl;
        cin >> respuesta;
        if (tolower(respuesta) == 's')
        {
            cout << "Introduce el genero de la pelicula: ";
            cin >> entrada;
            buscador(entrada_int, salida, entrada, vectores);
        }
        else if (tolower(respuesta) == 'n')
            regresar_menu(vectores);
        else
            return;
    }
    // busqueda por keywords
    else if (entrada_int == 3)
    {
        string resp;
        int n_palabras, totalesClaveRes = 0;
        vector<string> palabrasClaveUsuario;
        vector<T_palabrasClave> palabrasClaveRes, palabrasClaveExact;
        cout << "Cuantas palabras clave quieres para encontrar tu pelicula?" << endl;
        cin >> n_palabras;
        cout << endl;
        cout << "Introduce palabras clave (una palabra clave puede ser mas que una palabra, pero, es en minusculas y para el espacio se usa '_'):" << endl;
        for (int i = 0; i < n_palabras; i++)
        {
            cin >> entrada;
            palabrasClaveUsuario.push_back(entrada);
        }
        palabrasClaveFuncion(vectores, palabrasClaveUsuario, palabrasClaveRes);
        for (int i = 0; i < palabrasClaveRes.size(); i++)
        {
            T_palabrasClave p;
            if (palabrasClaveRes[i].cont == palabrasClaveUsuario.size())
            {
                p.titulo = palabrasClaveRes[i].titulo;
                p.cont = palabrasClaveRes[i].cont;
                p.palabrasClave = palabrasClaveRes[i].palabrasClave;
                palabrasClaveExact.push_back(p);
            }
        }
        cout << endl;
        cout << "Hay " << palabrasClaveExact.size() << " peliculas con todas tus palabras clave, son: " << endl;
        cout << endl;
        for (int i = 0; i < palabrasClaveExact.size(); i++)
        {
            cout << "Titulo: " << palabrasClaveExact[i].titulo << endl;
            cout << "Palabras clave: ";
            for (int j = 0; j < palabrasClaveExact[i].palabrasClave.size(); j++)
            {
                cout << palabrasClaveExact[i].palabrasClave[j] << ", ";
            }
            cout << endl;
            cout << endl;
        }

        cout << "Quieres ver las que contienen 1 o mas de tus palabras claves? (s/n): ";
        cin >> resp;
        cout << endl;

        if (resp == "s")
        {
            for (int i = 0; i < palabrasClaveRes.size(); i++)
            {
                if (palabrasClaveRes[i].cont != 0)
                {
                    totalesClaveRes++;
                    cout << "Titulo: " << palabrasClaveRes[i].titulo << endl;
                    cout << "Palabras clave: ";
                    for (int j = 0; j < palabrasClaveRes[i].palabrasClave.size(); j++)
                    {
                        cout << palabrasClaveRes[i].palabrasClave[j] << ", ";
                    }
                    cout << endl;
                    cout << endl;
                }
            }
            cout << "Un total de " << totalesClaveRes << " peliculas contienen 1 o mas de tus palabras claves" << endl;
        }

        cout << endl;

        regresar_menu(vectores);
    }
    else if (entrada_int == 4)
    {
        int op4, n_min, n_max;
        cout << "Que dato deseas buscar por rango? (1.Presupuesto, 2.Popularidad, 3.Valoracion, 4. Duracion, 5. Ingresos, 6. # votos): ";
        cin >> op4;
        cout << "Introduce el valor minimo: ";
        cin >> n_min;
        cout << "Introduce el valor maximo: ";
        cin >> n_max;
        rango(op4, n_min, n_max, vectores);
        regresar_menu(vectores);
    }
}

// lectura de los archivos y creacion de los vectores
T_vector llegir_fitxer(const string &t_base1, const string &t_base2, const string &t_base3)
{
    T_vector vectores;
    T_Datos base;
    T_Datos2 base2;
    T_Datos3 base3;
    ifstream Fin(t_base1), Fin2(t_base2), Fin3(t_base3);
    string str_gen, str_keyw;
    if (!Fin || !Fin2 || !Fin3)
    {
        cout << "Error al abrir el archivo ";
        if (!Fin)
        {
            cout << t_base1 << endl;
        }
        else if (!Fin2)
        {
            cout << t_base2 << endl;
        }
        else if (!Fin3)
        {
            cout << t_base3 << endl;
        }
        return {};
    }
    while (Fin >> str_gen >> str_keyw >> base.titol)
    {
        base.genere = separador(str_gen);
        base.palabrasclave = separador(str_keyw);
        vectores.datos.push_back(base);
    }

    while (Fin2 >> base2.budget >> base2.popularidad >> base2.rate)
    {
        vectores.datos2.push_back(base2);
    }
    while (Fin3 >> base3.revenue >> base3.runtime >> base3.vote_count)
    {
        vectores.datos3.push_back(base3);
    }
    Fin.close();
    Fin2.close();
    Fin3.close();
    // Comprobamos que los vectores tienen el mismo tamaño
    if (vectores.datos.size() != vectores.datos2.size() || vectores.datos.size() != vectores.datos3.size())
    {
        cout << "Error: los archivos no tienen el mismo numero de lineas." << endl;
        cout << "Size de base1: " << vectores.datos.size() << endl;
        cout << "Size de base2: " << vectores.datos2.size() << endl;
        cout << "Size de base3: " << vectores.datos3.size() << endl;
        return {};
    }
    return vectores;
}

// imprimir vector 1
void imprimirVector(vector<T_Datos> &datos, int i)
{
    // no utilizo if (i<datos.size()) porque ya lo he comprobado en la lectura
    cout << " Nombre: " << datos[i].titol << endl;
    cout << " Genero: ";
    for (int gen = 0; gen < datos[i].genere.size(); gen++)
        cout << datos[i].genere[gen] << ", ";
    cout << endl
         << " Keywords: ";
    for (int k = 0; k < datos[i].palabrasclave.size(); k++)
        cout << datos[i].palabrasclave[k] << " ,";
    cout << endl;
}

// imprimir vector 2
void imprimirVector(vector<T_Datos2> &datos2, int i)
{
    cout << " Budget: " << datos2[i].budget << endl;
    cout << " Popularidad: " << datos2[i].popularidad << endl;
    cout << " Rate: " << datos2[i].rate << endl;
}

// imprimir vector 3
void imprimirVector(vector<T_Datos3> &datos3, int i)
{
    cout << " Revenue: " << datos3[i].revenue << endl;
    cout << " Runtime: " << datos3[i].runtime << endl;
    cout << " Vote count: " << datos3[i].vote_count << endl;
    cout << "------------------" << endl;
}

vector<string> separador(const string &str)
{
    vector<string> ret;
    string total;
    istringstream ss(str);
    while (getline(ss, total, ','))
    {
        ret.push_back(total);
    }
    return ret;
}

void generoFuncion(T_vector &vectores, string genero, vector<string> &generosPelicula)
{
    for (int i = 0; i < vectores.datos.size(); i++)
    {
        for (int j = 0; j < vectores.datos[i].genere.size(); j++)
        {
            if (vectores.datos[i].genere[j] == genero)
            {
                generosPelicula.push_back(vectores.datos[i].titol);
            }
        }
    }
}

void regresar_menu(T_vector &vectores)
{
    char respuesta;
    cout << "Deseas volver al menu? (s/n): ";
    cin >> respuesta;
    if (respuesta == 's' || respuesta == 'S')
        menu_principal(vectores);
    else
    {
        cout << "Gracias por usar la base de datos!" << endl;
        return;
    }
}

void palabrasClaveFuncion(T_vector &vectores, const vector<string> &palabrasClaveUsuario, vector<T_palabrasClave> &palabrasClaveRes)
{
    T_palabrasClave p;
    for (int i = 0; i < vectores.datos.size(); i++)
    {
        p.titulo = vectores.datos[i].titol;
        p.cont = 0;
        p.palabrasClave.clear();
        for (int j = 0; j < vectores.datos[i].palabrasclave.size(); j++)
        {
            for (int k = 0; k < palabrasClaveUsuario.size(); k++)
            {
                if (vectores.datos[i].palabrasclave[j] == palabrasClaveUsuario[k])
                {
                    p.cont++;
                    p.palabrasClave.push_back(palabrasClaveUsuario[k]);
                }
            }
        }
        palabrasClaveRes.push_back(p);
    }
}

void rango(int op4, int n_min, int n_max, T_vector &vectores)
{
    int cont = 0;
    if (op4 == 1)
    {
        cout << "Peliculas con un presupuesto entre " << n_min << " y " << n_max << ":" << endl;
        for (int i = 0; i < vectores.datos.size(); i++)
        {
            if (vectores.datos2[i].budget >= n_min && vectores.datos2[i].budget <= n_max)
            {
                cont++;
                cout << cont << "." << endl;
                cout << "Pelicula: " << vectores.datos[i].titol << endl;
                cout << "Presupuesto: " << vectores.datos2[i].budget << endl;
                cout << "-----------------" << endl;
            }
        }
    }
    else if (op4 == 2)
    {
        cout << "Peliculas con una popularidad entre " << n_min << " y " << n_max << ":" << endl;
        for (int i = 0; i < vectores.datos2.size(); i++)
        {
            if (vectores.datos2[i].popularidad >= n_min && vectores.datos2[i].popularidad <= n_max)
            {
                cont++;
                cout << cont << "." << endl;
                cout << "Pelicula: " << vectores.datos[i].titol << endl;
                cout << "Popularidad: " << vectores.datos2[i].popularidad << endl;
                cout << "----------------" << endl;
            }
        }
    }
    else if (op4 == 3)
    {
        cout << "Peliculas con una valoracion entre " << n_min << " y " << n_max << ":" << endl;
        for (int i = 0; i < vectores.datos2.size(); i++)
        {
            if (vectores.datos2[i].rate >= n_min && vectores.datos2[i].rate <= n_max)
            {
                cont++;
                cout << cont << "." << endl;
                cout << "Pelicula: " << vectores.datos[i].titol << endl;
                cout << "Valoracion: " << vectores.datos2[i].rate << endl;
                cout << "----------------" << endl;
            }
        }
    }
    else if (op4 == 4)
    {
        cout << "Peliculas con una duracion entre " << n_min << " y " << n_max << ":" << endl;
        for (int i = 0; i < vectores.datos3.size(); i++)
        {
            if (vectores.datos3[i].runtime >= n_min && vectores.datos3[i].runtime <= n_max)
            {
                cont++;
                cout << cont << "." << endl;
                cout << "Pelicula: " << vectores.datos[i].titol << endl;
                cout << "Duracion: " << vectores.datos3[i].runtime << endl;
                cout << "----------------" << endl;
            }
        }
    }
    else if (op4 == 5)
    {
        cout << "Peliculas con unos ingresos entre " << n_min << " y " << n_max << ":" << endl;
        for (int i = 0; i < vectores.datos3.size(); i++)
        {
            if (vectores.datos3[i].revenue >= n_min && vectores.datos3[i].revenue <= n_max)
            {
                cont++;
                cout << cont << "." << endl;
                cout << "Pelicula: " << vectores.datos[i].titol << endl;
                cout << "Ingresos: " << vectores.datos3[i].revenue << endl;
                cout << "----------------" << endl;
            }
        }
    }
    else if (op4 == 6)
    {
        cout << "Peliculas con un numero de votos entre " << n_min << " y " << n_max << ":" << endl;
        for (int i = 0; i < vectores.datos3.size(); i++)
        {
            if (vectores.datos3[i].vote_count >= n_min && vectores.datos3[i].vote_count <= n_max)
            {
                cont++;
                cout << cont << "." << endl;
                cout << "Pelicula: " << vectores.datos[i].titol << endl;
                cout << "Numero de votos: " << vectores.datos3[i].vote_count << endl;
                cout << "----------------" << endl;
            }
        }
    }
    else
    {
        cout << "Opcion no valida" << endl;
    }
}

void comparacion_peliculas(T_vector &vectores)
{
    string entrada1, entrada2;
    int n1, n2;
    bool encontrada1 = false, encontrada2 = false;
    cout << "COMPARACION DE PELICULAS:" << endl;
    cout << "! | Introduce los nombres con la primera letras en mayuscula, y separadas por una _ (ej: El_Senor_de_los_anillos):" << endl;
    cout << "Introduce el nombre de la primera pelicula: ";
    cin >> entrada1;
    cout << "Introduce el nombre de la segunda pelicula: ";
    cin >> entrada2;

    for (int i = 0; i < vectores.datos.size(); i++)
    {
        if (vectores.datos[i].titol == entrada1)
        {
            n1 = i;
            encontrada1 = true;
        }
        if (vectores.datos[i].titol == entrada2)
        {
            encontrada2 = true;
            n2 = i;
        }
    }
    if (!encontrada1 || !encontrada2)
    {
        cout << "Una o ambas peliculas no se encuentran en la base de datos." << endl;
        regresar_menu(vectores);
        return;
    }
    cout << "-----------------------------------" << endl;
    cout << vectores.datos[n1].titol << " vs " << vectores.datos[n2].titol << endl;
    cout << "-----------------------------------" << endl;
    // valoracion
    if (vectores.datos2[n1].rate > vectores.datos2[n2].rate)
    {
        cout << "Mejor valoracion: " << vectores.datos[n1].titol << endl;
    }
    else if (vectores.datos2[n1].rate < vectores.datos2[n2].rate)
    {
        cout << "Mejor valoracion: " << vectores.datos[n2].titol << endl;
    }
    else
    {
        cout << "Ambas peliculas tienen la misma valoracion." << endl;
    }
    // presupuesto
    if (vectores.datos2[n1].budget > vectores.datos2[n2].budget)
    {
        cout << "Mayor presupuesto: " << vectores.datos[n1].titol << endl;
    }
    else if (vectores.datos2[n1].budget < vectores.datos2[n2].budget)
    {
        cout << "Mayor presupuesto: " << vectores.datos[n2].titol << endl;
    }
    else
    {
        cout << "Ambas peliculas tienen el mismo presupuesto." << endl;
    }
    // popularidad
    if (vectores.datos2[n1].popularidad > vectores.datos2[n2].popularidad)
    {
        cout << "Mayor popularidad: " << vectores.datos[n1].titol << endl;
    }
    else if (vectores.datos2[n1].popularidad < vectores.datos2[n2].popularidad)
    {
        cout << "Mayor popularidad: " << vectores.datos[n2].titol << endl;
    }
    else
    {
        cout << "Ambas peliculas tienen la misma popularidad." << endl;
    }
    // runtime
    if (vectores.datos3[n1].runtime > vectores.datos3[n2].runtime)
    {
        cout << "Mayor duracion: " << vectores.datos[n1].titol << endl;
    }
    else if (vectores.datos3[n1].runtime < vectores.datos3[n2].runtime)
    {
        cout << "Mayor duracion: " << vectores.datos[n2].titol << endl;
    }
    else
    {
        cout << "Ambas peliculas tienen la misma duracion." << endl;
    }
    // revenue
    if (vectores.datos3[n1].revenue > vectores.datos3[n2].revenue)
    {
        cout << "Mayores ingresos: " << vectores.datos[n1].titol << endl;
    }
    else if (vectores.datos3[n1].revenue < vectores.datos3[n2].revenue)
    {
        cout << "Mayores ingresos: " << vectores.datos[n2].titol << endl;
    }
    else
    {
        cout << "Ambas peliculas generaron los mismos ingresos." << endl;
    }
    // vote count
    if (vectores.datos3[n1].vote_count > vectores.datos3[n2].vote_count)
    {
        cout << "Mayor numero de votos: " << vectores.datos[n1].titol << endl;
    }
    else if (vectores.datos3[n1].vote_count < vectores.datos3[n2].vote_count)
    {
        cout << "Mayor numero de votos: " << vectores.datos[n2].titol << endl;
    }
    else
    {
        cout << "Ambas peliculas tienen el mismo numero de votos." << endl;
    }
    regresar_menu(vectores);
}
