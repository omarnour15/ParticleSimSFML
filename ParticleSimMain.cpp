#include <SFML/Graphics.hpp>
#include <SFML/Main.hpp>
#include <cstdlib>
#include <time.h>
#include <chrono>
#include <iostream>
#include <ctime>


//structs
struct Ball {
	sf::CircleShape circle;
	float x_velocity = 0.f;
	float drag = 0.984; //air resistance
	float term_vel = 400.f; // wont use it now, but will probably later
	const float circ_radius = 12.5f;
	bool isFalling;
};

void add_circle(std::vector<Ball>& circleVector, sf::Vector2i mouse_pos = { 0, 0 }) {
	Ball ball;
	ball.circle.setRadius(ball.circ_radius); ball.circle.setFillColor(sf::Color::Green);
	ball.circle.setOrigin({ ball.circ_radius, ball.circ_radius });
	if ((mouse_pos.x + mouse_pos.y) != 0) {
		float x_pos_mouse = mouse_pos.x;
		float y_pos_mouse = mouse_pos.y;
		ball.circle.setPosition({x_pos_mouse, y_pos_mouse});
		std::cout << "Working" << " | x pos: " << x_pos_mouse << " | y pos: " << y_pos_mouse << std::endl;
	}
	circleVector.push_back(ball);
	//std::cout << "Working" << std::endl;
}

int main() {
	srand(time(0));
	const int HEIGHT = 400; const int WIDTH = 400;
	sf::RenderWindow window(sf::VideoMode({ WIDTH, HEIGHT }), "Particles", sf::Style::Default);
	window.setFramerateLimit(60);
	//initializing the circles. Could be more efficient but not as important
	std::vector<Ball> circleVector;
	const int No_of_circles = 1;
	for (int i = 0; i < No_of_circles; i++) {
		add_circle(circleVector);
	}

	//This should be fixed, as it does absolutely nothing but swap the values, so if its hitting the border on side it just puts it on the other border for no reason i think, or it doesnt change it by much igs
	for (auto& ball : circleVector) {
		float x_pos = (rand() % WIDTH - ball.circ_radius) * 1.f;
		if (x_pos < 0) x_pos * -ball.circ_radius; //Have to fix
		float y_pos = (rand() % HEIGHT - ball.circ_radius) * 1.f;
		if (y_pos < 0) y_pos * -1.f; // have to fix
		ball.circle.setPosition({x_pos, y_pos});

		ball.isFalling = true; // Temporary
	}
	//window and game loop
	auto last_time = std::chrono::steady_clock::now();

	//important values
	const auto acceleration = 10.81f;
	const float elasticity = 1.f;
	float last_velocity_value = 0; // temporary
	int no_of_falses = 0;
	int no_of_trues = 0;

	while (window.isOpen()) {
		auto current_time = std::chrono::steady_clock::now();
		auto delta = current_time - last_time;
		//printing it
		/*auto delta_seconds = std::chrono::duration<double>(delta).count();
		std::cout << std::fixed << "delta time in sec: " << delta_seconds << std::endl;*/
		auto delta_time = std::chrono::duration<float>(delta).count();
		last_time = current_time;

		while (const auto event = window.pollEvent()) {
			if (event->is<sf::Event::Closed>()) {
				window.close();
				std::cout << "\nNo. of Falses: " << no_of_falses <<" | No. of Trues: " << no_of_trues << std::endl;
			}

			if (event->is<sf::Event::MouseButtonPressed>()) {
				add_circle(circleVector, sf::Mouse::getPosition(window));
			}
		}

		
		for (auto& ball : circleVector) {
			if (!(ball.circle.getPosition().y + ball.circ_radius >= HEIGHT) && ball.isFalling) {
				ball.x_velocity += acceleration * delta_time;
				ball.x_velocity *= ball.drag;
				ball.circle.move({ 0.f, ball.x_velocity });
				last_velocity_value = ball.x_velocity;
				
				//std::cout << "Falling working" << " | Ball Velocity: " << ball.x_velocity << std::endl;
				//no_of_trues++;
			}
			
			
			if ((ball.circle.getPosition().y + ball.circ_radius >= HEIGHT) || !ball.isFalling) {
				std::cout << "Last velocity: " << last_velocity_value << std::endl;
				if (last_velocity_value > 0) { last_velocity_value *= -1; }
				last_velocity_value -= last_velocity_value * delta_time;
				last_velocity_value *= elasticity;
				ball.x_velocity *= ball.drag;
				ball.circle.move({ 0.f, last_velocity_value });
				//std::cout << "Rebounding working" << " | Ball Velocity: " << last_velocity_value << std::endl;
				//no_of_falses++;
			}

			if ((ball.circle.getPosition().y + ball.circ_radius >= HEIGHT-1) && ball.isFalling) {
				//if (!ball.isFalling) { continue; }
				ball.isFalling = false;
				std::cout << "At border" << " | isFalling: " << ball.isFalling << std::endl;
			}

			if (!ball.isFalling) {
				//std::cout << "Ball Information | Ball is Falling :" << ball.isFalling << std::endl;
				std::cout << "Not falling |||" << std::endl; no_of_falses++;
			}
			else { std::cout << "Falling |||" << std::endl;  no_of_trues++; }
			//quick check to not have any ball be past the border
			if (ball.circle.getPosition().y + ball.circ_radius >= HEIGHT) {
				ball.circle.setPosition({ ball.circle.getPosition().x, HEIGHT - ball.circ_radius });
			}
		}
		/*if (!(circleVector[0].getPosition().y + circ_radius >= HEIGHT))
			circleVector[0].move({ 0, 1.f });*/

		window.clear();
		for (auto circ : circleVector) {
			window.draw(circ.circle);
		}
		
		window.display();
	}
	return 0;
}