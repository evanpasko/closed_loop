#include "closed_loop/sim/engine.hpp"
#include "closed_loop/core/2D_robot.hpp"
#include "yaml-cpp/yaml.h"

int main() {
    YAML::Node config = YAML::LoadFile("simple_robot.yaml");
}