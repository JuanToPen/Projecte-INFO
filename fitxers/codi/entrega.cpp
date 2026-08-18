#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cctype>
using namespace std;

// Añadir las estadisticas (max valor de cada cosa, % de peliculas de cada genero, etc.)

// Estructuras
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

// Lectura de archivos
T_vector llegir_fitxer(const string &, const string &, const string &); // lectura
vector<string> separador(const string &str);

// Funcionalidades
void rango(int, int, int, T_vector &);
void palabrasClaveFuncion(T_vector &, const vector<string> &, vector<T_palabrasClave> &);
void generoFuncion(T_vector &, string, vector<string> &);
// nuevo
void comparacion_peliculas(T_vector &);
void buscador(int &entrada_int, int &salida, string &entrada, T_vector &vectores);

void imprimirVector(vector<T_Datos> &, int); // impresion
void imprimirVector(vector<T_Datos2> &, int);
void imprimirVector(vector<T_Datos3> &, int);

// Menus
void menu_principal(T_vector &vectores);
void menu_busqueda(T_vector &vectores);
void menu_estadisticas(T_vector &vectores);
void menu2_nombre(T_vector &vectores, int &entrada_int, string &entrada);
void regresar_menu(T_vector &vectores);

// Programa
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
    cout << "4. Anadir una nueva pelicula" << endl;
    cout << "5. Salir" << endl;
    cin >> menu;
    if (menu == 1)
    {
        menu_busqueda(vectores);
    }
    else if (menu == 2)
    {
        // nuevo
        comparacion_peliculas(vectores);
    }
    else if (menu == 3)
    {
    }
    else if (menu == 4)
    {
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
void menu_busqueda(T_vector &vectores)
{
    int entrada_int, salida;
    string entrada;
    cout << "Busqueda por...: " << endl;
    cout << "1. Nombre" << endl;
    cout << "2. Genero" << endl;
    cout << "3. Keywords" << endl;
    cout << "4. Rango de presupuesto, popularidad o rating" << endl;
    cin >> entrada_int;
    if (entrada_int == 1)
    {
        cout << "Introduce el nombre de la pelicula: ";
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

// buscador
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
        } // nuevo, he cambiado lo que habia antes pq sino imprimia bien pero luego siempre ponia: "no se ha encontrado.."
        if (palabrasClaveExact.empty())
        {
            cout << "No se ha encontrado ninguna pelicula con esas palabras clave" << endl;
            regresar_menu(vectores);
        }
        else
            cout << "Un total de " << palabrasClaveExact.size() + 1 << " peliculas contienen 1 o mas de tus palabras claves";
    }
    // busqueda por rango
    else if (entrada_int == 4)
    {
        int op4, n_min, n_max;
        cout << "Que dato deseas buscar por rango? (1.Presupuesto, 2.Popularidad, 3.Valoracion, 4. Duracion, 5. Ingresos, 6. Nº votos): ";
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
    istringstream ss(str); // no fet servir en el curs pero necesari per l'aplicació, ho hem recercat i creat nosaltres.
    while (getline(ss, total, ','))
    {
        ret.push_back(total);
    }
    return ret;
}

// busqueda por genero
void generoFuncion(T_vector &vectores, string genero, vector<string> &generosPelicula)
{
    generosPelicula.clear();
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

// Volver al menu principal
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

// Busqueda de palabras clave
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

// Busqueda por rango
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
    // nuevo:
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

// nuevo:
//  Comparacion de peliculas
void comparacion_peliculas(T_vector &vectores)
{
    string entrada1, entrada2;
    int n1, n2;
    bool encontrada1 = false, encontrada2 = false;
    cout << "COMPARACION DE PELICULAS:" << endl;
    cout << "! | Introduce los nombres con la primera letras en mayuscula, y separadas por una _ (ej: El_Señor_de_los_anillos):" << endl;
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
