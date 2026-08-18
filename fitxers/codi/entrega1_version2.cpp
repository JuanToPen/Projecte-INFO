// El programa muestra un menu que implementa las siguientes funciones:
// - Ver la cantidad de peliculas en la base de datos
// - Imprimir las peliculas por pantalla o guardarlas en un fichero
// - Ver el mayor presupuesto, popularidad o valoracion de las peliculas (o las 3 juntas)
// - Buscar peliculas por un rango de presupuesto, popularidad o valoracion

#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

// ESTRUCTURAS
// Estructuras de cada entidad
struct T_Datos
{
    string titol, keyw, genere;
};
struct T_Datos2
{
    long long int popularidad;
    int budget, rate;
};

// Estructura que guarda ambas entidades en una
struct T_vector
{
    vector<T_Datos> base1;
    vector<T_Datos2> base2;
};

// FUNCIONES
// Lectura de ficheros
T_vector llegir_fitxer();
// Menus
void menu();
void regresar_menu();
// Funciones implementadas
void maxim(T_vector &, int &);
void rango(int, int, int, T_vector &);
void imprimirPeliculas(T_vector &, int &);

int main()
{
    menu();
    return 0;
}

void menu()
{
    T_vector datos = llegir_fitxer();
    int opcion, op2, op3, op4, n_min, n_max;

    cout << "Bienvenido al menu! Que deseas hacer?" << endl;
    cout << "1. Ver numero de peliculas" << endl;
    cout << "2. Imprimir peliculas" << endl;
    cout << "3. Ver mayor presupuesto, popularidad o valoracion" << endl;
    cout << "4. Buscar por rango de presupuesto, popularidad o valoracion" << endl;
    cout << "5. Salir" << endl;
    cin >> opcion;

    if (opcion == 1)
    {
        cout << "Numero de peliculas en la base de datos: " << datos.base1.size() << endl;
        regresar_menu();
    }
    else if (opcion == 2)
    {
        cout << "Como quieres imprimir las peliculas?" << endl;
        cout << "1. Por pantalla" << endl;
        cout << "2. En un fichero" << endl;
        cin >> op2;
        imprimirPeliculas(datos, op2);
        regresar_menu();
    }
    else if (opcion == 3)
    {
        cout << "Que dato deseas ver?" << endl;
        cout << "1. Presupuesto" << endl;
        cout << "2. Popularidad" << endl;
        cout << "3. Valoracion" << endl;
        cout << "4. Todos" << endl;
        cin >> op3;
        if (op3 == 4)
        {
            maxim(datos, op3 = 1);
            cout << "------------------------" << endl;
            maxim(datos, op3 = 2);
            cout << "------------------------" << endl;
            maxim(datos, op3 = 3);
        }
        else
            maxim(datos, op3);
        regresar_menu();
    }
    else if (opcion == 4)
    {
        cout << "Que dato deseas buscar por rango? (1.Presupuesto, 2.Popularidad, 3.Valoracion): ";
        cin >> op4;
        cout << "Introduce el valor minimo: ";
        cin >> n_min;
        cout << "Introduce el valor maximo: ";
        cin >> n_max;
        rango(op4, n_min, n_max, datos);
        regresar_menu();
    }
    else if (opcion == 5)
    {
        cout << "Gracias por usar la base de datos!" << endl;
    }
    else
    {
        cout << "Opcion no valida" << endl;
        regresar_menu();
    }
    return;
}
T_vector llegir_fitxer()
{
    T_vector datos;
    T_Datos base1;
    T_Datos2 base2;
    ifstream Fin("fitxers/bases .txt/base1.txt");
    ifstream Fin2("fitxers/bases .txt/base2.txt");
    if (!Fin || !Fin2)
        cout << "Error al abrir los archivos base2.txt o base1.txt" << endl;

    while (Fin >> base1.genere >> base1.keyw >> base1.titol)
    {
        datos.base1.push_back(base1);
    }
    while (Fin2 >> base2.budget >> base2.popularidad >> base2.rate)
    {
        datos.base2.push_back(base2);
    }
    Fin.close();
    return datos;
}

void imprimirPeliculas(T_vector &datos, int &op2)
{
    ofstream Fout("fitxers/peliculas.txt");
    if (op2 == 1)
    {
        cout << "Aqui tienes las peliculas de la base de datos: " << endl;
        for (int i = 0; i < datos.base1.size(); i++)
        {
            cout << i + 1 << "." << endl;
            cout << "Pelicula: " << datos.base1[i].titol << endl;
            cout << "Presupuesto: " << datos.base2[i].budget << endl;
            cout << "Popularidad: " << datos.base2[i].popularidad << endl;
            cout << "Valoracion: " << datos.base2[i].rate << endl;
            cout << "------------------------" << endl;
        }
    }
    else if (op2 == 2)
    {
        Fout << "Aqui tienes las peliculas de la base de datos: " << endl;
        for (int i = 0; i < datos.base1.size(); i++)
        {
            Fout << i + 1 << "." << endl;
            Fout << "Pelicula: " << datos.base1[i].titol << endl;
            Fout << "Presupuesto: " << datos.base2[i].budget << endl;
            Fout << "Popularidad: " << datos.base2[i].popularidad << endl;
            Fout << "Valoracion: " << datos.base2[i].rate << endl;
            Fout << "------------------------" << endl;
        }
        cout << "Peliculas guardadas en: peliculas.txt" << endl;
    }
    else
        cout << "Opcion no valida" << endl;
}

void maxim(T_vector &datos, int &op2)
{
    int n_max;
    int num = 0;
    if (op2 == 1)
    {
        n_max = datos.base2[0].budget;
        for (int i = 0; i < datos.base2.size(); i++)
        {
            if (datos.base2[i].budget > n_max)
            {
                n_max = datos.base2[i].budget;
                num = i;
            }
        }
        cout << "La pelicula con mayor presupuesto es: " << datos.base1[num].titol << endl;
        cout << "Con un presupuesto de: " << n_max << endl;
    }
    else if (op2 == 2)
    {
        n_max = datos.base2[0].popularidad;
        for (int i = 0; i < datos.base2.size(); i++)
        {
            if (datos.base2[i].popularidad > n_max)
            {
                n_max = datos.base2[i].popularidad;
                num = i;
            }
        }
        cout << "La pelicula mas popular es: " << datos.base1[num].titol << endl;
        cout << "Con una popularidad de: " << n_max << endl;
    }
    else if (op2 == 3)
    {
        n_max = datos.base2[0].rate;
        for (int i = 0; i < datos.base2.size(); i++)
        {
            if (datos.base2[i].rate > n_max)
            {
                n_max = datos.base2[i].rate;
                num = i;
            }
        }
        cout << "La pelicula con la valoracion mas alta es: " << datos.base1[num].titol << endl;
        cout << "Y su valoracion es: " << n_max << endl;
    }

    else
    {
        cout << "Dato no valido" << endl;
    }
}

void rango(int op4, int n_min, int n_max, T_vector &datos)
{
    int cont = 0;
    if (op4 == 1)
    {
        cout << "Peliculas con un presupuesto entre " << n_min << " y " << n_max << ":" << endl;
        for (int i = 0; i < datos.base2.size(); i++)
        {
            if (datos.base2[i].budget >= n_min && datos.base2[i].budget <= n_max)
            {
                cont++;
                cout << cont << "." << endl;
                cout << "Pelicula: " << datos.base1[i].titol << endl;
                cout << "Presupuesto: " << datos.base2[i].budget << endl;
                cout << "-----------------" << endl;
            }
        }
    }
    else if (op4 == 2)
    {
        cout << "Peliculas con una popularidad entre " << n_min << " y " << n_max << ":" << endl;
        for (int i = 0; i < datos.base2.size(); i++)
        {
            if (datos.base2[i].popularidad >= n_min && datos.base2[i].popularidad <= n_max)
            {
                cont++;
                cout << cont << "." << endl;
                cout << "Pelicula: " << datos.base1[i].titol << endl;
                cout << "Popularidad: " << datos.base2[i].popularidad << endl;
                cout << "----------------" << endl;
            }
        }
    }
    else if (op4 == 3)
    {
        cout << "Peliculas con una valoracion entre " << n_min << " y " << n_max << ":" << endl;
        for (int i = 0; i < datos.base2.size(); i++)
        {
            if (datos.base2[i].rate >= n_min && datos.base2[i].rate <= n_max)
            {
                cont++;
                cout << cont << "." << endl;
                cout << "Pelicula: " << datos.base1[i].titol << endl;
                cout << "Valoracion: " << datos.base2[i].rate << endl;
                cout << "----------------" << endl;
            }
        }
    }
    else
    {
        cout << "Opcion no valida" << endl;
    }
}

void regresar_menu()
{
    char respuesta;
    cout << "Deseas volver al menu? (s/n): ";
    cin >> respuesta;
    if (respuesta == 's' || respuesta == 'S')
        menu();
    else
        cout << "Gracias por usar la base de datos!" << endl;
}