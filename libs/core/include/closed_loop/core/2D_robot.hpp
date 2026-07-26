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
    double mass{0.0};
    double length{0.0};
    double inertia{0.0};
};

class Robot {
    public: 
        std::string definition_file;
        Robot(std::string definition_file) {

        };


    private:
        std::string name_;
        vector<Joint> joints_;
        vector<Link> links_;
};