#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <vector>
#include <string>
#include <iostream>
#include <ctime>
#include <memory>
#include <functional>

// ==============================================================================
// PILLAR 1: ENCAPSULATION & PILLAR 2: ABSTRACTION
// ==============================================================================
// The `SudokuLogic` class completely hides the algorithms for generating, solving,
// and storing the board state. External access is only provided through methods.
class SudokuLogic {
private:
    int grid[9][9];
    int solution[9][9];
    bool initial[9][9]; // Tracks which cells were part of the initial puzzle (unchangeable)

    // Private helper for backtracking: Checks if placing 'num' at [row][col] is valid
    bool isValid(int board[9][9], int row, int col, int num) {
        for (int x = 0; x < 9; ++x) {
            if (board[row][x] == num) return false;
            if (board[x][col] == num) return false;
        }
        int startRow = row - (row % 3), startCol = col - (col % 3);
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board[i + startRow][j + startCol] == num) return false;
            }
        }
        return true;
    }

    // Private abstraction of the recursive solving algorithm
    bool solveHelper(int board[9][9], int row = 0, int col = 0) {
        if (row == 8 && col == 9) return true;
        if (col == 9) { row++; col = 0; }
        if (board[row][col] != 0) return solveHelper(board, row, col + 1);

        for (int num = 1; num <= 9; ++num) {
            if (isValid(board, row, col, num)) {
                board[row][col] = num;
                if (solveHelper(board, row, col + 1)) return true;
                board[row][col] = 0;
            }
        }
        return false;
    }

public:
    SudokuLogic() {
        reset();
    }

    void reset() {
        for(int i=0; i<9; ++i) {
            for(int j=0; j<9; ++j) {
                grid[i][j] = 0;
                solution[i][j] = 0;
                initial[i][j] = false;
            }
        }
    }

    bool generate(int emptyCells = 40) {
        reset();
        srand(static_cast<unsigned>(time(NULL)));
        
        // Fill diagonal 3x3 blocks to ensure randomness before solving
        for(int i=0; i<9; i+=3) {
            for(int r=0; r<3; ++r) {
                for(int c=0; c<3; ++c) {
                    int num;
                    do {
                        num = (rand() % 9) + 1;
                    } while(!isValid(grid, i+r, i+c, num));
                    grid[i+r][i+c] = num;
                }
            }
        }
        
        // Solve the board completely to get the solution
        solveHelper(grid);
        
        // Copy correct values to solution array
        for(int i=0; i<9; ++i)
            for(int j=0; j<9; ++j)
                solution[i][j] = grid[i][j];
                
        // Remove numbers to create the puzzle
        int removed = 0;
        while(removed < emptyCells) {
            int r = rand() % 9;
            int c = rand() % 9;
            if(grid[r][c] != 0) {
                grid[r][c] = 0;
                removed++;
            }
        }
        
        // Mark initial puzzle pieces
        for(int i=0; i<9; ++i) {
            for(int j=0; j<9; ++j) {
                if(grid[i][j] != 0) initial[i][j] = true;
            }
        }
        return true;
    }
    
    // Automatically solve using encapsulated logic
    void solve() {
        for(int i=0; i<9; ++i)
            for(int j=0; j<9; ++j)
                grid[i][j] = solution[i][j];
    }

    // Getters and Setters strictly controlling data access
    int getCell(int r, int c) const { return grid[r][c]; }
    void setCell(int r, int c, int val) { 
        if(!initial[r][c]) grid[r][c] = val; 
    }
    bool isInitial(int r, int c) const { return initial[r][c]; }
    bool checkWin() const {
        for(int i=0; i<9; ++i)
            for(int j=0; j<9; ++j)
                if(grid[i][j] != solution[i][j]) return false;
        return true;
    }
};

// ==============================================================================
// PILLAR 3: INHERITANCE & PILLAR 4: POLYMORPHISM
// ==============================================================================

// Abstract Base Class representing any logical UI Element
class UIElement {
protected:
    sf::Vector2f position;

public:
    UIElement(float x, float y) : position(x, y) {}
    virtual ~UIElement() {} // Virtual destructor for proper polymorphic cleanup

    // Pure virtual functions demonstrating abstraction and polymorphism.
    // Every derived class must define its own specific behavior for updating and rendering.
    virtual void update(const sf::Event& event, const sf::RenderWindow& window) = 0;
    virtual void render(sf::RenderWindow& window) = 0;
};

// Derived Class 1: A clickable UI Button
class Button : public UIElement {
private:
    sf::RectangleShape rect;
    sf::Text text;
    std::function<void()> onClick;

public:
    Button(float x, float y, float w, float h, const std::string& label, const sf::Font& font, std::function<void()> callback) 
        : UIElement(x, y), onClick(callback) {
        
        rect.setPosition(x, y);
        rect.setSize(sf::Vector2f(w, h));
        rect.setFillColor(sf::Color(70, 130, 180));
        rect.setOutlineThickness(2.f);
        rect.setOutlineColor(sf::Color(30, 30, 30));

        text.setFont(font);
        text.setString(label);
        text.setCharacterSize(22);
        text.setFillColor(sf::Color::White);
        
        // Centering text perfectly inside the button rect
        sf::FloatRect textRect = text.getLocalBounds();
        text.setOrigin(textRect.left + textRect.width/2.0f, textRect.top + textRect.height/2.0f);
        text.setPosition(x + w/2.0f, y + h/2.0f);
    }

    // Overriding polymorphic methods
    void update(const sf::Event& event, const sf::RenderWindow& window) override {
        // Detect click events mapped specifically to this button bounds
        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            if (rect.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
                onClick(); // Execute associated std::function callback
            }
        }
    }

    void render(sf::RenderWindow& window) override {
        window.draw(rect);
        window.draw(text);
    }
};

// Derived Class 2: The playable visual grid for the Sudoku game
class GridUI : public UIElement {
private:
    SudokuLogic* logic; // Reference to logic layer (Aggregation)
    sf::Font font;
    int selectedRow = -1;
    int selectedCol = -1;
    float cellSize = 60.f;

public:
    GridUI(float x, float y, SudokuLogic* logicRef, const sf::Font& f) 
        : UIElement(x, y), logic(logicRef), font(f) {}

    // Overriding polymorphic method to handle grid clicks and numbers typed
    void update(const sf::Event& event, const sf::RenderWindow& window) override {
        // Handle Cell Selection via Mouse
        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            float mx = mousePos.x - position.x;
            float my = mousePos.y - position.y;

            if (mx >= 0 && mx < cellSize * 9 && my >= 0 && my < cellSize * 9) {
                selectedCol = static_cast<int>(mx / cellSize);
                selectedRow = static_cast<int>(my / cellSize);
            } else {
                selectedRow = -1;
                selectedCol = -1;
            }
        }

        // Handle Number Input via Keyboard
        if (event.type == sf::Event::KeyPressed && selectedRow != -1 && selectedCol != -1) {
            int num = -1;
            // Support both horizontal number row and numpad
            if (event.key.code >= sf::Keyboard::Num1 && event.key.code <= sf::Keyboard::Num9) {
                num = event.key.code - sf::Keyboard::Num1 + 1;
            } else if (event.key.code >= sf::Keyboard::Numpad1 && event.key.code <= sf::Keyboard::Numpad9) {
                num = event.key.code - sf::Keyboard::Numpad1 + 1;
            } else if (event.key.code == sf::Keyboard::Backspace || event.key.code == sf::Keyboard::Delete || event.key.code == sf::Keyboard::Num0) {
                num = 0; // Clear cell
            }

            if (num != -1 && !logic->isInitial(selectedRow, selectedCol)) {
                logic->setCell(selectedRow, selectedCol, num);
            }
        }
    }

    void render(sf::RenderWindow& window) override {
        // Draw the 81 standard cells
        for (int row = 0; row < 9; ++row) {
            for (int col = 0; col < 9; ++col) {
                sf::RectangleShape cell(sf::Vector2f(cellSize, cellSize));
                cell.setPosition(position.x + col * cellSize, position.y + row * cellSize);
                
                if (row == selectedRow && col == selectedCol) {
                    cell.setFillColor(sf::Color(173, 216, 230)); // Highlight selected (Light Blue)
                } else if (logic->isInitial(row, col)) {
                    cell.setFillColor(sf::Color(220, 220, 220)); // Fixed initial hints
                } else {
                    cell.setFillColor(sf::Color::White); // Empty user fields
                }
                
                cell.setOutlineThickness(1.f);
                cell.setOutlineColor(sf::Color(150, 150, 150));
                window.draw(cell);

                int val = logic->getCell(row, col);
                if (val != 0) {
                    sf::Text text;
                    text.setFont(font);
                    text.setString(std::to_string(val));
                    text.setCharacterSize(30);
                    text.setFillColor(logic->isInitial(row, col) ? sf::Color::Black : sf::Color(0, 50, 150));
                    
                    sf::FloatRect textRect = text.getLocalBounds();
                    text.setOrigin(textRect.left + textRect.width/2.0f, textRect.top + textRect.height/2.0f);
                    text.setPosition(position.x + col * cellSize + cellSize/2.0f, position.y + row * cellSize + cellSize/2.0f);
                    window.draw(text);
                }
            }
        }

        // Draw thick black borders demarcating 3x3 logical blocks
        for (int i = 0; i <= 9; i+=3) {
            // Vertical structural line
            sf::RectangleShape vline(sf::Vector2f(4.f, 9 * cellSize));
            vline.setPosition(position.x + i * cellSize - 2.f, position.y);
            vline.setFillColor(sf::Color::Black);
            window.draw(vline);
            
            // Horizontal structural line
            sf::RectangleShape hline(sf::Vector2f(9 * cellSize, 4.f));
            hline.setPosition(position.x, position.y + i * cellSize - 2.f);
            hline.setFillColor(sf::Color::Black);
            window.draw(hline);
        }
    }
};

// ==============================================================================
// TOP LEVEL COMPONENT: THE APPLICATION
// ==============================================================================
// Orchestrates logic and UI, providing a high level application abstraction.
class Application {
private:
    sf::RenderWindow window;
    SudokuLogic logic;
    sf::Font font;
    
    // Abstract collection utilizing polymorphic pointers. 
    // This perfectly demonstrates standard OOP interface usage.
    std::vector<std::unique_ptr<UIElement>> uiElements;

    void loadFont() {
        // Falling back sequentially on common Windows systemic fonts to avoid
        // dependency on external asset files for this academic project.
        if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf") &&
            !font.loadFromFile("C:/Windows/Fonts/consola.ttf")) {
            std::cerr << "CRITICAL ERROR: Failed to load built-in fonts (Arial/Consolas).\n";
        }
    }

public:
    Application() : window(sf::VideoMode(800, 600), "OOP Sudoku - Academic Project") {
        window.setFramerateLimit(60);
        loadFont();
        logic.generate(45); // Generate puzzle with 45 empty spaces

        // Instantiate Polymorphic UI Elements
        uiElements.push_back(std::make_unique<GridUI>(30, 30, &logic, font));
        
        uiElements.push_back(std::make_unique<Button>(600, 100, 160, 50, "New Game", font, [this](){
            logic.generate(45);
        }));

        uiElements.push_back(std::make_unique<Button>(600, 200, 160, 50, "Solve Board", font, [this](){
            logic.solve();
        }));
    }

    void run() {
        while (window.isOpen()) {
            sf::Event event;
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed)
                    window.close();

                // -----------------------------------------------------
                // POLYMORPHIC DISPATCH: UPDATE
                // We don't care if element is a Button or a GridUI,
                // we just call their overridden virtual update() method.
                for (auto& element : uiElements) {
                    element->update(event, window);
                }
            }

            window.clear(sf::Color(240, 245, 250)); // Soft background color

            // -----------------------------------------------------
            // POLYMORPHIC DISPATCH: RENDER
            for (auto& element : uiElements) {
                element->render(window);
            }
            
            // Validate win state dynamically
            if(logic.checkWin()) {
                sf::Text winText("PUZZLE SOLVED!", font, 36);
                winText.setFillColor(sf::Color(0, 150, 0)); // Green validation
                
                sf::FloatRect textRect = winText.getLocalBounds();
                winText.setOrigin(textRect.left + textRect.width/2.0f, textRect.top + textRect.height/2.0f);
                winText.setPosition(680, 400);
                
                window.draw(winText);
            }

            window.display();
        }
    }
};

// ==============================================================================
// ENTRY POINT
// ==============================================================================
int main() {
    Application app;
    app.run();
    return 0;
}

