#include "Engine.h"
#include <iostream>

Engine::Engine() { m_Window.create(VideoMode::getDesktopMode(), "particle engine"); }

void Engine::run()
{
    Clock clock;
    cout << "Starting Particle unit tests..." << endl;

    Particle p(m_Window, 10, { m_Window.getSize().x / 2, m_Window.getSize().y / 2 });
    p.unitTests();

    cout << "Unit tests complete. Starting engine..." << endl;

    while (m_Window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        input();
        update(dt);
        draw();
    }
}

void Engine::input()
{
    Event event;
    while (m_Window.pollEvent(event))
    {
        if (event.type == Event::Closed) m_Window.close();
        else if (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape)     m_Window.close();
        else if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left)
            for (int i = 0; i < 5; i++)
            {
                int numPoints = (rand() % 10 + 1) + 10;
                Particle p(m_Window, numPoints, { event.mouseButton.x, event.mouseButton.y });
                m_particles.push_back(p);
            }
    }
}

void Engine::update(float dtAsSeconds)
{
    for (auto it = m_particles.begin(); it != m_particles.end();)
        if (it->getTTL() > 0.0)
        {
            it->update(dtAsSeconds);
            it++;
        }
        else    it = m_particles.erase(it);
}

void Engine::draw()
{
    m_Window.clear();

    for (const Particle& particle : m_particles)    m_Window.draw(particle);

    m_Window.display();
}
