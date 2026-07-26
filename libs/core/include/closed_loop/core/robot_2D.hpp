#include <string>
#include <vector>
#include <yaml-cpp/yaml.h>

enum class JointType {
    REVOLUTE,
    PRISMATIC
};

struct Limits {
    double min{0.0};
    double max{0.0};
};

// Joint limits are a pair of 
struct JointLimits {
    Limits position;
    Limits velocity;
    Limits acceleration;
    Limits torque;
    Limits effort;
};

struct JointState {
    double position{0.0};
    double velocity{0.0};
    double acceleration{0.0};
    double torque{0.0};
    double effort{0.0};
};

struct Joint {
    std::string name;
    JointType type;
    JointLimits limits;
};

struct Link {
    std::string name;
    double mass{0.0};
    double length{0.0};
    double inertia{0.0};
};

class Robot {
    public: 
        Robot(YAML::Node config) {
            name_ = config["name"].as<std::string>();
            for (auto joint : config["joints"]) {
                Joint j;
                j.name = joint["name"].as<std::string>();
                std::string type = joint["type"].as<std::string>();
                if (type == . "revolute") {
                    j.type = JointType::REVOLUTE;
                } else if (type == "prismatic") {
                    j.type = JointType::PRISMATIC;
                } else {
                    throw std::runtime_error("Invalid joint type: " + type);
                }
                j.limits.position.min = joint["limits"]["position"]["min"].as<double>();
                j.limits.position.max = joint["limits"]["position"]["max"].as<double>();
                if (j.limits.position.min > j.limits.position.max) {
                    throw std::runtime_error("Invalid position limits: " + j.name);
                }
                j.limits.velocity.min = joint["limits"]["velocity"]["min"].as<double>();
                j.limits.velocity.max = joint["limits"]["velocity"]["max"].as<double>();
                if (j.limits.velocity.min > j.limits.velocity.max) {
                    throw std::runtime_error("Invalid velocity limits: " + j.name);
                }
                j.limits.acceleration.min = joint["limits"]["acceleration"]["min"].as<double>();
                j.limits.acceleration.max = joint["limits"]["acceleration"]["max"].as<double>();
                if (j.limits.acceleration.min > j.limits.acceleration.max) {
                    throw std::runtime_error("Invalid acceleration limits: " + j.name);
                }
                j.limits.torque.min = joint["limits"]["torque"]["min"].as<double>();
                j.limits.torque.max = joint["limits"]["torque"]["max"].as<double>();
                if (j.limits.torque.min > j.limits.torque.max) {
                    throw std::runtime_error("Invalid torque limits: " + j.name);
                }
                j.limits.effort.min = joint["limits"]["effort"]["min"].as<double>();
                j.limits.effort.max = joint["limits"]["effort"]["max"].as<double>();
                if (j.limits.effort.min > j.limits.effort.max) {
                    throw std::runtime_error("Invalid effort limits: " + j.name);
                }
                joints_.push_back(j);
            }
            for (auto link : config["links"]) {
                Link l;
                l.name = link["name"].as<std::string>();
                l.mass = link["mass"].as<double>();
                l.length = link["length"].as<double>();
                l.inertia = link["inertia"].as<double>();
                links_.push_back(l);
            }
        };


    private:
        std::string name_;
        vector<Joint> joints_;
        vector<Link> links_;
};