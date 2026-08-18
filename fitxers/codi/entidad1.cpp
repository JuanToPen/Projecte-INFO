#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

struct pelicula
{
    string titulo;
    vector<string> generos;
    vector<string> palabrasClave;
};

struct palabrasClave
{
    string titulo;
    int cont;
    vector<string> palabrasClave;
};

void generoFuncion(const vector<pelicula> &peliculas, string genero, vector<string> &generosPelicula)
{
    for (int i = 0; i < peliculas.size(); i++)
    {
        for (int j = 0; j < peliculas[i].generos.size(); j++)
        {
            if (peliculas[i].generos[j] == genero)
            {
                generosPelicula.push_back(peliculas[i].titulo);
            }
        }
    }
}

void palabraClaveFuncion(const vector<pelicula> &peliculas, const vector<string> &palabrasClaveUsuario, vector<palabrasClave> &palabrasClaveRes)
{
    palabrasClave p;
    for (int i = 0; i < peliculas.size(); i++)
    {
        p.titulo = peliculas[i].titulo;
        p.cont = 0;
        p.palabrasClave.clear();
        for (int j = 0; j < peliculas[i].palabrasClave.size(); j++)
        {
            for (int k = 0; k < palabrasClaveUsuario.size(); k++)
            {
                if (peliculas[i].palabrasClave[j] == palabrasClaveUsuario[k])
                {
                    p.cont++;
                    p.palabrasClave.push_back(palabrasClaveUsuario[k]);
                }
            }
        }
        palabrasClaveRes.push_back(p);
    }
}

int main()
{
    ifstream fin("fitxers/bases .txt/base1.txt");
    string genero, palabraClave, palabraClaveU, resp;
    vector<pelicula> peliculas;
    vector<palabrasClave> palabrasClaveRes, palabrasClaveExact;
    vector<string> generosPelicula, palabrasClaveUsuario;
    int numClave;
    int totalesClaveRes = 0;

    while (fin >> genero >> palabraClave)
    {
        pelicula p;
        fin >> p.titulo;
        string palabra = "", palabra2 = "";
        for (int i = 0; i < genero.size(); i++)
        {
            if (genero[i] != ',')
            {
                palabra += genero[i];
            }
            if (genero[i] == ',' || i == genero.size() - 1)
            {
                p.generos.push_back(palabra);
                palabra.clear();
            }
        }
        for (int i = 0; i < palabraClave.size(); i++)
        {
            if (palabraClave[i] != ',')
            {
                palabra2 += palabraClave[i];
            }
            if (palabraClave[i] == ',' || i == palabraClave.size() - 1)
            {
                p.palabrasClave.push_back(palabra2);
                palabra2.clear();
            }
        }
        peliculas.push_back(p);
    }

    cout << "Que genero de pelicula quieres ver: " << endl;
    cin >> genero;

    generoFuncion(peliculas, genero, generosPelicula);
    cout << endl;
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
    cout << endl;
    cout << "Cuantas palabras clave quieres para encontrar tu pelicula?" << endl;
    cin >> numClave;
    cout << endl;
    cout << "Introduce palabras clave (una palabra clave puede ser mas que una palabra, pero, es en minusculas y para el espacio se usa '_'):" << endl;
    for (int i = 0; i < numClave; i++)
    {
        cin >> palabraClaveU;
        palabrasClaveUsuario.push_back(palabraClaveU);
    }

    palabraClaveFuncion(peliculas, palabrasClaveUsuario, palabrasClaveRes);

    for (int i = 0; i < palabrasClaveRes.size(); i++)
    {
        palabrasClave p;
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

    cout << "Quieres ver las que contienen 1 o mas de tus palabras claves? (Si, No): ";
    cin >> resp;
    cout << endl;

    if (resp == "Si")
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
    }

    cout << "Unas " << totalesClaveRes << " contienen 1 o mas de tus palabras claves";

    return 0;
}
