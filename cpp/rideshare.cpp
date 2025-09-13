#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

class Ride {
protected:
    std::string rideID;
    std::string pickupLocation;
    std::string dropoffLocation;
    double distance; // miles
public:
    Ride(std::string id, std::string pickup, std::string dropoff, double dist)
        : rideID(id), pickupLocation(pickup), dropoffLocation(dropoff), distance(dist) {}
    virtual ~Ride() = default;

    virtual double fare() const = 0;
    virtual std::string type() const = 0;

    virtual std::string rideDetails() const {
        std::ostringstream oss;
        oss << "Ride[" << type() << "] { id=" << rideID
            << ", from=\"" << pickupLocation << "\""
            << ", to=\"" << dropoffLocation << "\""
            << ", distance=" << std::fixed << std::setprecision(2) << distance << " mi"
            << ", fare=$" << std::fixed << std::setprecision(2) << fare()
            << " }";
        return oss.str();
    }

    double getDistance() const { return distance; }
};

class StandardRide : public Ride {
public:
    using Ride::Ride;
    double fare() const override {
        return 2.00 + 1.75 * getDistance();
    }
    std::string type() const override { return "Standard"; }
};

class PremiumRide : public Ride {
public:
    using Ride::Ride;
    double fare() const override {
        double f = 3.50 + 3.00 * getDistance();
        return f < 10.0 ? 10.0 : f;
    }
    std::string type() const override { return "Premium"; }
};

class Driver {
    std::string driverID;
    std::string name;
    double rating;
    std::vector<std::shared_ptr<Ride>> assignedRides;
public:
    Driver(std::string id, std::string nm, double rt)
        : driverID(id), name(nm), rating(rt) {}

    void addRide(std::shared_ptr<Ride> ride) { assignedRides.push_back(ride); }

    std::string getDriverInfo() const {
        double totalEarnings = 0.0;
        for (auto &r : assignedRides) totalEarnings += r->fare();

        std::ostringstream oss;
        oss << "Driver { id=" << driverID
            << ", name=" << name
            << ", rating=" << std::fixed << std::setprecision(2) << rating
            << ", ridesCompleted=" << assignedRides.size()
            << ", earnings=$" << std::fixed << std::setprecision(2) << totalEarnings
            << " }";
        return oss.str();
    }
};

class Rider {
    std::string riderID;
    std::string name;
    std::vector<std::shared_ptr<Ride>> requestedRides;
public:
    Rider(std::string id, std::string nm) : riderID(id), name(nm) {}
    void requestRide(std::shared_ptr<Ride> ride) { requestedRides.push_back(ride); }

    void viewRides() const {
        std::cout << "Rider { id=" << riderID << ", name=" << name << " } Ride History:\n";
        for (auto &r : requestedRides) {
            std::cout << "  - " << r->rideDetails() << "\n";
        }
    }
};

int main() {
    std::vector<std::shared_ptr<Ride>> rides;
    rides.push_back(std::make_shared<StandardRide>("R001", "Campus Center", "Science Hall", 2.4));
    rides.push_back(std::make_shared<PremiumRide>("R002", "Library", "Downtown", 3.1));
    rides.push_back(std::make_shared<StandardRide>("R003", "Gym", "Student Housing", 0.9));
    rides.push_back(std::make_shared<PremiumRide>("R004", "Airport", "Campus", 18.0));

    Driver d1("D101", "Alex Murphy", 4.92);
    Rider r1("U777", "Jacob Jeffers");

    for (auto &ride : rides) {
        d1.addRide(ride);
        r1.requestRide(ride);
    }

    std::cout << "=== Polymorphic ride listing ===\n";
    for (auto &ride : rides) std::cout << ride->rideDetails() << "\n";

    std::cout << "\n=== Driver Info ===\n" << d1.getDriverInfo() << "\n";

    std::cout << "\n=== Rider History ===\n";
    r1.viewRides();
}
