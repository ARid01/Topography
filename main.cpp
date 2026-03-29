#include "SFML/Graphics.hpp"
#include "Noise.cpp"
#include <iostream>

float maxv, minv;

sf::Color getGrayCol(float noise) {
    float adjNoise = (noise - minv) / (maxv - minv);
    return sf::Color(255 * adjNoise, 255 * adjNoise, 255 * adjNoise);
}

void updateGrid(float (&grid)[40][40], int GH, int GW, double freq, int octaves, double pers, Noise* n, float cX, float cY) {
    float min = 1.0f;
    float max = 0.0f;
    for (int y = 0; y < GH; y++) {
        for (int x = 0; x < GW; x++) {
            grid[y][x] = ((*n).Noise2D((cX + x) * freq, (cY + y) * freq, octaves, pers) + 1.0f) / 2.0f;
            
            if (grid[y][x] < min) {
                min = grid[y][x];
            }
            if (grid[y][x] > max) {
                max = grid[y][x];
            }
        }
    }
    maxv = max;
    minv = min;
}

int getLayer(float noise, int layers) {
    float dl = 1.0f / (float)layers;

    for (int i = layers - 1; i >= 0; i--) {
        if (noise > dl * i) {
            return i;
        }
    }

    return 0;
}

sf::VertexArray formBoundaries(float (&grid)[40][40], int GH, int GW, int scale, int layers) {
    sf::VertexArray arr(sf::Lines);

    for (int y = 0; y < GH; y++) {
        for (int x = 0; x < GW; x++) {
            //Find increase dir
            for (int dy = -1; dy <= 1; dy++) {
                if (y + dy < 0 || y + dy >= GH) continue;
                for (int dx = -1; dx <= 1; dx++) {
                    if (x + dx < 0 || x + dx >= GW) continue;
                    if (dx == 0 && dy == 0 || abs(dx) == abs(dy)) continue;

                    //float dv = abs(grid[y + dy][x + dx] - grid[y][x]);
                    if (getLayer(grid[y + dy][x + dx], layers) != getLayer(grid[y][x], layers)) {
                        if (dx > 0) {
                            arr.append(sf::Vertex(sf::Vector2f(scale * (x + 1), scale * y)));
                            arr.append(sf::Vertex(sf::Vector2f((x + 1) * scale, (y + 1) * scale)));
                        }
                        else if (dx < 0) {
                            arr.append(sf::Vertex(sf::Vector2f(scale * x, scale * y)));
                            arr.append(sf::Vertex(sf::Vector2f(scale * x, scale * (y + 1))));
                        }
                        else if (dy > 0) {
                            arr.append(sf::Vertex(sf::Vector2f(scale * x, scale * (y + 1))));
                            arr.append(sf::Vertex(sf::Vector2f(scale * (x + 1), scale * (y + 1))));
                        }
                        else {
                            arr.append(sf::Vertex(sf::Vector2f(scale * x, scale * y)));
                            arr.append(sf::Vertex(sf::Vector2f(scale * (x + 1), scale * y)));
                        }
                    }
                }
            }
        }
    }

    return arr;
}

int main()
{
    std::cout << "Controls:\nMouse Wheel -> # Layers\nMouse Wheel + LShift -> Noise Frequency\nG -> Show Local HeightMap\nR -> Randomize Noise\nWASD -> Move Camera\n";
    srand(time(NULL));
    bool gray = false;
    Noise* n = new Noise((unsigned int)rand());
    const int GW = 40, GH = 40;
    float cX = 0, cY = 0;
    float dpos = 0.5f;
    int scale = 20;
    double freq = 0.02;
    double df = 0.001f;
    int octaves = 2;
    double pers = 0.25;
    int layers = 32;
    sf::RenderWindow window(sf::VideoMode(GW * scale, GH * scale), "Perlin Gradients");
    window.setFramerateLimit(60);

    sf::RectangleShape cell(sf::Vector2f(scale, scale));
    cell.setOutlineColor(sf::Color::Black);
    cell.setOutlineThickness(2);

    float grid[GH][GW];

    updateGrid(grid, GH, GW, freq, octaves, pers, n, cX, cY);
    sf::VertexArray arr = formBoundaries(grid, GH, GW, scale, layers);

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    window.close();
                }
                if (event.key.code == sf::Keyboard::G) {
                    gray = !gray;
                }
                if (event.key.code == sf::Keyboard::R) {
                    delete n;
                    n = new Noise((unsigned int)rand());
                    updateGrid(grid, GH, GW, freq, octaves, pers, n, cX, cY);
                    arr = formBoundaries(grid, GH, GW, scale, layers);
                }
            }
            if (event.type == sf::Event::MouseWheelScrolled) {
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift)) {
                    freq += df * (float)event.mouseWheelScroll.delta;
                    //std::cout << "Freq: " << freq << std::endl;
                    updateGrid(grid, GH, GW, freq, octaves, pers, n, cX, cY);
                    arr = formBoundaries(grid, GH, GW, scale, layers);
                }
                else {
                    layers += event.mouseWheelScroll.delta;
                    //std::cout << "Layers: " << layers << std::endl;
                    arr = formBoundaries(grid, GH, GW, scale, layers);
                }
            }
        }

        bool updatedCoords = false;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
            cY -= dpos;
            updatedCoords = true;
            //std::cout << "CY: " << cY << std::endl;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
            cY += dpos;
            updatedCoords = true;
            //std::cout << "CY: " << cY << std::endl;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
            cX -= dpos;
            updatedCoords = true;
            //std::cout << "CX: " << cX << std::endl;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
            cX += dpos;
            updatedCoords = true;
            //std::cout << "CX: " << cX << std::endl;
        }

        if (updatedCoords) {
            updateGrid(grid, GH, GW, freq, octaves, pers, n, cX, cY);
            arr = formBoundaries(grid, GH, GW, scale, layers);
        }

        window.clear();
        if (gray) {
            for (int y = 0; y < GH; y++) {
                for (int x = 0; x < GW; x++) {
                    cell.setPosition(sf::Vector2f(x * scale, y * scale));
                    cell.setFillColor(getGrayCol(grid[y][x]));
                    window.draw(cell);
                }
            }
        }
        window.draw(arr);
        window.display();
    }

    delete n;
    return 0;
}