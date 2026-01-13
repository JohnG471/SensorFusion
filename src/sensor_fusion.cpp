#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <Eigen/Dense>
#include <filesystem>

using Eigen::Vector2f;
using Eigen::Matrix2f;
using namespace std;

struct Sensor {
	string name; //Sensor name
	float x_position; //x position of sensor relative to vehicle
	float y_position; //y position of sensor relative to vehicle
	Vector2f position_vector;
	float angle; //Angle from the forward facing x axis of vehicle
};

unordered_map<string, Sensor> sensors;

void parse_sensors(){
	ifstream SensorConfigFile("sensor_config.csv");

	if (!SensorConfigFile.is_open()) {
		cout << "Failed to open sensor_config file\n";
		return;
	}

	string line;
	while (getline (SensorConfigFile, line)) {
		stringstream ss(line);
		string field;
		Sensor sensor;

		//Parse CSV
		getline(ss, field, ',');
		sensor.name = field;

		getline(ss, field, ',');
		sensor.x_position = stof(field);

		getline(ss, field, ',');
		sensor.y_position = stof(field);

		getline(ss, field, ',');
		sensor.angle = stof(field) * M_PI / 180.0f; //Degrees
		// sensor.angle = stof(field) //Radians

		sensor.position_vector << sensor.x_position, sensor.y_position;

		//Add sensor to sensors map
		sensors[sensor.name] = sensor;

		cout << "Sensor Loaded: " << sensor.name << endl;
	}

	SensorConfigFile.close();
}

Vector2f transform_sensor_data(const Sensor& sensor, const Vector2f& position_vector){
	Matrix2f R; //Rotation matrix
	R << cos(sensor.angle), -sin(sensor.angle),
		sin(sensor.angle), cos(sensor.angle);
	
		return R * position_vector + sensor.position_vector;
}

int main() {
	parse_sensors();
	for (auto const & [key, val] : sensors){
		cout << key << ":" << val.position_vector.transpose() << endl;
	}

	Vector2f v(1.0f, 2.0f);
	Vector2f v1 = transform_sensor_data(sensors["sensor1"], v);
	cout << v1.transpose() << endl;
	v1 = transform_sensor_data(sensors["sensor2"], v);
	cout << v1.transpose() << endl;
	
	return 0;
}
