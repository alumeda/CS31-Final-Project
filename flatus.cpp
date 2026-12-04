
#include <iostream>
#include <string>
#include <random>
#include <utility>
#include <cstdlib>
using namespace std;

///////////////////////////////////////////////////////////////////////////
// Constants
///////////////////////////////////////////////////////////////////////////

const int MAXROWS = 20;               // max number of rows in a city
const int MAXCOLS = 25;               // max number of columns in a city
const int MAXFLATULANS = 110;         // max number of Flatulans allowed

const int UP      = 0;
const int DOWN    = 1;
const int LEFT    = 2;
const int RIGHT   = 3;
const int NUMDIRS = 4;

///////////////////////////////////////////////////////////////////////////
// Type definitions
///////////////////////////////////////////////////////////////////////////

class City;  

class Flatulan
{
  public:
    Flatulan(City* cp, int r, int c);

    int  row() const;
    int  col() const;

    void move();

  private:
    City* m_city;
    int   m_row;
    int   m_col;
};

class Player
{
  public:
    Player(City *cp, int r, int c);

    int  row() const;
    int  col() const;
    int  age() const;
    int  health() const;
    bool isPassedOut() const;

    void  preach();
    void  move(int dir);
    void  getGassed();

  private:
    City* m_city;
    int   m_row;
    int   m_col;
    int   m_age;
    int   m_health;
};

class City
{
  public:
    City(int nRows, int nCols);
    ~City();

    int     rows() const;
    int     cols() const;
    Player* player() const;
    bool    isPlayerAt(int r, int c) const;
    int     flatulanCount() const;
    int     nFlatulansAt(int r, int c) const;
    bool    determineNewPosition(int& r, int& c, int dir) const;
    void    display() const;

    bool addFlatulan(int r, int c);
    bool addPlayer(int r, int c);
    void preachToFlatulansAroundPlayer();
    void moveFlatulans();

  private:
    int       m_rows;
    int       m_cols;
    Player*   m_player;
    Flatulan* m_flatulans[MAXFLATULANS];
    int       m_nFlatulans;

    bool isInBounds(int r, int c) const;
    void removeFlat(int ind); 
};

class Game
{
  public:
    Game(int rows, int cols, int nFlatulans);
    ~Game();

    void play();

  private:
    City* m_city;
};

//  Auxiliary function declarations

int decodeDirection(char dir);
int randInt(int min, int max);
void clearScreen();

///////////////////////////////////////////////////////////////////////////
//  Flatulan implementations
///////////////////////////////////////////////////////////////////////////

Flatulan::Flatulan(City* cp, int r, int c)
{
    if (cp == nullptr)
    {
        cout << "***** A Flatulan must be created in some City!" << endl;
        exit(1);
    }
    if (r < 1  ||  r > cp->rows()  ||  c < 1  ||  c > cp->cols())
    {
        cout << "***** Flatulan created with invalid coordinates (" << r << ","
             << c << ")!" << endl;
        exit(1);
    }
    m_city = cp;
    m_row = r;
    m_col = c;
}

int Flatulan::row() const
{
    return m_row;
}

int Flatulan::col() const
{
    return m_col; 
}

void Flatulan::move()
{
    int dir = randInt(0, NUMDIRS-1); 
    switch (dir) {
        case DOWN:
            if (m_row + 1 <= m_city->rows() && !m_city->isPlayerAt(m_row+1, m_col)) {
                m_row += 1;
            }
            break;
        case UP:
            if (m_row - 1 >= 1 && !m_city->isPlayerAt(m_row-1, m_col)) {
                m_row -= 1;
            }
            break;
        case RIGHT:
            if (m_col + 1 <= m_city->cols() && !m_city->isPlayerAt(m_row, m_col+1)) {
                m_col += 1;
            }
            break;
        case LEFT:
            if (m_col - 1 >= 1 && !m_city->isPlayerAt(m_row, m_col-1)) {
                m_col -= 1;
            }
            break;
    } 
}

///////////////////////////////////////////////////////////////////////////
//  Player implementations
///////////////////////////////////////////////////////////////////////////

Player::Player(City* cp, int r, int c)
{
    if (cp == nullptr)
    {
        cout << "***** The player must be created in some City!" << endl;
        exit(1);
    }
    if (r < 1  ||  r > cp->rows()  ||  c < 1  ||  c > cp->cols())
    {
        cout << "**** Player created with invalid coordinates (" << r
             << "," << c << ")!" << endl;
        exit(1);
    }
    m_city = cp;
    m_row = r;
    m_col = c;
    m_age = 0;
    m_health = 10; 
}

int Player::row() const
{
    return m_row; 
}

int Player::col() const
{
    return m_col; 
}

int Player::age() const
{
    return m_age; 
}

int Player::health() const
{
    return m_health; 
}

bool Player::isPassedOut() const
{
    if (m_health > 0) {
        return false;
    }
    else {
        return true; 
    }
}

void Player::preach()
{
    m_age++;
    m_city->preachToFlatulansAroundPlayer();
}

void Player::move(int dir)
{
    m_age++;
    switch (dir) {
        case DOWN:
            if (m_row + 1 <= m_city->rows() && m_city->nFlatulansAt(m_row+1, m_col) == 0) {
                m_row += 1;
            }
            break;
        case UP:
            if (m_row - 1 >= 1 && m_city->nFlatulansAt(m_row-1, m_col) == 0) {
                m_row -= 1;
            }
            break;
        case RIGHT:
            if (m_col + 1 <= m_city->cols() && m_city->nFlatulansAt(m_row, m_col+1) == 0) {
                m_col += 1;
            }
            break;
        case LEFT:
            if (m_col - 1 >= 1 && m_city->nFlatulansAt(m_row, m_col-1) == 0) {
                m_col -= 1;
            }
            break;
    } 
    
}

void Player::getGassed()
{
    if (m_health > 0) {m_health -= 1;} 
}

///////////////////////////////////////////////////////////////////////////
//  City implementations
///////////////////////////////////////////////////////////////////////////

City::City(int nRows, int nCols)
{
    if (nRows <= 0  ||  nCols <= 0  ||  nRows > MAXROWS  ||  nCols > MAXCOLS)
    {
        cout << "***** City created with invalid size " << nRows << " by "
             << nCols << "!" << endl;
        exit(1);
    }
    m_rows = nRows;
    m_cols = nCols;
    m_player = nullptr;
    m_nFlatulans = 0;
}

City::~City()
{
    delete m_player;
    for (int i = 0; i < m_nFlatulans; i++) {
        delete m_flatulans[i];
    } 
}

int City::rows() const
{
    return m_rows; 
}

int City::cols() const
{
    return m_cols; 
}

Player* City::player() const
{
    return m_player;
}

bool City::isPlayerAt(int r, int c) const
{
    if (m_player->row() == r && m_player->col() == c) {
        return true;
    }
    else {
        return false;
    } 
}

int City::flatulanCount() const
{
    return m_nFlatulans;
}

int City::nFlatulansAt(int r, int c) const
{
    int count = 0;
    for (int i = 0; i < m_nFlatulans; i++) {
        if (m_flatulans[i]->row() == r && m_flatulans[i]->col() == c) {
            count++;
        }
    }
    return count; 
}

bool City::determineNewPosition(int& r, int& c, int dir) const
{
    switch (dir)
    {
      case UP:
            if (r - 1 >= 1) {
                r -= 1;
                return true;
            }
            return false;
            break;
      case DOWN:
            if (r + 1 <= m_rows) {
                r += 1;
                return true;
            }
            return false;
            break;
      case LEFT:
            if (c - 1 >= 1) {
                c -= 1;
                return true;
            }
            return false;
            break;
      case RIGHT:
            if (c + 1 <= m_cols) {
                c += 1;
                return true;
            }
            return false;
            break; 
      default:
        return false;
    }
    return true;
}

void City::display() const
{
    char grid[MAXROWS][MAXCOLS];
    int r, c;
    
    for (r = 0; r < rows(); r++)
        for (c = 0; c < cols(); c++)
            grid[r][c] = '.';

    for (int i = 0; i < m_nFlatulans; i++) {
        if (grid[m_flatulans[i]->row() - 1][m_flatulans[i]->col() - 1] == '.') {
            grid[m_flatulans[i]->row() - 1][m_flatulans[i]->col() - 1] = 'F';
        }
        else if (grid[m_flatulans[i]->row() - 1][m_flatulans[i]->col() - 1] == 'F') {
            grid[m_flatulans[i]->row() - 1][m_flatulans[i]->col() - 1] = '2';
        }
        else if (grid[m_flatulans[i]->row() - 1][m_flatulans[i]->col() - 1] == '9') {
            continue;
        }
        else {
            grid[m_flatulans[i]->row() - 1][m_flatulans[i]->col() - 1] += 1;
        }
    } 

    if (m_player != nullptr)
    {
        char& gridChar = grid[m_player->row()-1][m_player->col()-1];
        if (gridChar == '.')
            gridChar = '@';
        else
            gridChar = '*';
    }

    clearScreen();
    for (r = 0; r < rows(); r++)
    {
        for (c = 0; c < cols(); c++)
            cout << grid[r][c];
        cout << endl;
    }
    cout << endl;


    cout << "There are " << m_nFlatulans << " unconverted Flatulans remaining." << endl;
    if (m_player == nullptr)
        cout << "There is no player." << endl;
    else
    {
        if (m_player->age() > 0)
            cout << "The player has lasted " << m_player->age() << " steps." << endl;
        if (m_player->isPassedOut())
            cout << "The player has passed out." << endl;
        else
            cout << "The player's health level is " << m_player->health() << endl;
    }
}

bool City::addFlatulan(int r, int c)
{
    if ( ! isInBounds(r, c))
        return false;

    if (m_player != nullptr  &&  m_player->row() == r  &&  m_player->col() == c)
        return false;


    if (m_nFlatulans == MAXFLATULANS) {
        return false;
    }
    Flatulan* f = new Flatulan(this, r, c);
    m_flatulans[m_nFlatulans] = f;
    m_nFlatulans += 1;
    return true; 
}

bool City::addPlayer(int r, int c)
{
    if ( ! isInBounds(r, c))
        return false;

    if (m_player != nullptr)
        return false;

    if (nFlatulansAt(r, c) > 0)
        return false;

    m_player = new Player(this, r, c);
    return true;
}

void City::removeFlat(int ind) { 
    
    delete m_flatulans[ind];

    for (int i = ind; i < m_nFlatulans - 1; i++) {
        m_flatulans[i] = m_flatulans[i+1];
    }
    
    m_nFlatulans -= 1;
}

void City::preachToFlatulansAroundPlayer()
{

    for (int i = 0; i < m_nFlatulans; i++) {
        if (abs(m_flatulans[i]->row() - m_player->row()) <= 1 && abs(m_flatulans[i]->col() - m_player->col()) <= 1) {
            
            int n = randInt(1, 3);
            if (n != 3) {
                removeFlat(i);
                i--;
            }
        }
    } 
    
}

void City::moveFlatulans()
{
    for (int k = 0; k < m_nFlatulans; k++)
    {
        
        m_flatulans[k]->move();
        if (abs(m_flatulans[k]->row() - m_player->row()) == 1 && m_flatulans[k]->col() == m_player->col()) {
            m_player->getGassed();
        }
        else if (abs(m_flatulans[k]->col() - m_player->col()) == 1 && m_flatulans[k]->row() == m_player->row()) {
            m_player->getGassed();
        } 
    }
    
}

bool City::isInBounds(int r, int c) const
{
    return (r >= 1  &&  r <= m_rows  &&  c >= 1  &&  c <= m_cols);
}

///////////////////////////////////////////////////////////////////////////
//  Game implementations
///////////////////////////////////////////////////////////////////////////

Game::Game(int rows, int cols, int nFlatulans)
{
    if (nFlatulans < 0)
    {
        cout << "***** Cannot create Game with negative number of Flatulans!" << endl;
        exit(1);
    }
    if (nFlatulans > MAXFLATULANS)
    {
        cout << "***** Trying to create Game with " << nFlatulans
             << " Flatulans; only " << MAXFLATULANS << " are allowed!" << endl;
        exit(1);
    }
    if (rows == 1  &&  cols == 1  &&  nFlatulans > 0)
    {
        cout << "***** Cannot create Game with nowhere to place the Flatulans!" << endl;
        exit(1);
    }

    m_city = new City(rows, cols);


    int rPlayer = randInt(1, rows);
    int cPlayer = randInt(1, cols);
    m_city->addPlayer(rPlayer, cPlayer);


    while (nFlatulans > 0)
    {
        int r = randInt(1, rows);
        int c = randInt(1, cols);
        if (r == rPlayer  &&  c == cPlayer)
            continue;
        m_city->addFlatulan(r, c);
        nFlatulans--;
    }
}

Game::~Game()
{
    delete m_city;
}

void Game::play()
{
    m_city->display();
    Player* p = m_city->player();
    if (p == nullptr)
        return;

    while ( ! p->isPassedOut()  &&  m_city->flatulanCount() > 0)
    {
        cout << "Move (u/d/l/r//q): ";
        string action;
        getline(cin,action);
        if (action.size() == 0) 
            p->preach();
        else
        {
            switch (action[0])
            {
              default:   
                cout << '\a' << endl;  
                continue;
              case 'q':
                return;
              case 'u':
              case 'd':
              case 'l':
              case 'r':
                p->move(decodeDirection(action[0]));
                break;
            }
        }
        m_city->moveFlatulans();
        m_city->display();
    }
    if (p->isPassedOut())
        cout << "You lose." << endl;
    else
        cout << "You win." << endl;
}

///////////////////////////////////////////////////////////////////////////
//  Auxiliary function implementations
///////////////////////////////////////////////////////////////////////////

int decodeDirection(char dir)
{
    switch (dir)
    {
      case 'u':  return UP;
      case 'd':  return DOWN;
      case 'l':  return LEFT;
      case 'r':  return RIGHT;
    }
    return -1;  
}


int randInt(int min, int max)
{
    if (max < min)
        swap(max, min);
    static random_device randev;
    static default_random_engine generator(randev());
    uniform_int_distribution<> distro(min, max);
    return distro(generator);
}

///////////////////////////////////////////////////////////////////////////
//  main()
///////////////////////////////////////////////////////////////////////////

int main()
{

    Game g(7, 8, 25);

      // Play the game
    g.play();
}

///////////////////////////////////////////////////////////////////////////
//  clearScreen implementation
///////////////////////////////////////////////////////////////////////////


#ifdef _WIN32

#pragma warning(disable : 4005)  // redefined macro in <windows.h>
#define WIN32_LEAN_AND_MEAN  // fixes "byte" for pre-Windows SDK 10.0.20348.0
#include <windows.h>

void clearScreen()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    DWORD dwConSize = csbi.dwSize.X * csbi.dwSize.Y;
    COORD upperLeft = { 0, 0 };
    DWORD dwCharsWritten;
    FillConsoleOutputCharacter(hConsole, TCHAR(' '), dwConSize, upperLeft,
                                                        &dwCharsWritten);
    SetConsoleCursorPosition(hConsole, upperLeft);
}

#else 

#include <iostream>
#include <cstring>
#include <cstdlib>

void clearScreen()  
{
    static const char* term = getenv("TERM");
    if (term == nullptr  ||  strcmp(term, "dumb") == 0)
        cout << endl;
    else
    {
        static const char* ESC_SEQ = "\x1B[";  
        cout << ESC_SEQ << "2J" << ESC_SEQ << "H" << flush;
    }
}

#endif
