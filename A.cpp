#include <iostream>
#include <string>
#include <iomanip>
#include <exception>

using namespace std;

class KesslerCascadeException : public exception {
private:
    string alertDetails;

public:
    KesslerCascadeException(string details) : alertDetails(details) {}

    const char* what() const noexcept override {
        return alertDetails.c_str();
    }
};

template <typename T>
class RadarSweepLog {
private:
    T velocities[3];
    int count;

public:
    RadarSweepLog() : count(0) {}

    void recordVelocity(T val) {
        if (count < 3) {
            velocities[count++] = val;
        }
    }

    T getAverageVelocity() const {
        T sum = 0;
        for (int i = 0; i < count; i++) {
            sum += velocities[i];
        }
        return count > 0 ? sum / count : 0;
    }
};

class GroundTrackingArray {
private:
    string radarStationID;
    double elevationAngleDeg;

public:
    GroundTrackingArray(string id, double angle) : radarStationID(id), elevationAngleDeg(angle) {}

    void reportRadarHandover() const {
        cout << "Target telemetry synced with Radar Array [" << radarStationID << "] at "
             << fixed << setprecision(1) << elevationAngleDeg << " deg elevation." << endl;
    }
};

class AdaptiveOpticsMirror {
private:
    double wavefrontErrorNm;

public:
    AdaptiveOpticsMirror(double error) : wavefrontErrorNm(error) {}

    void verifyBeamFocus() const {
        if (wavefrontErrorNm > 45.0) {
            throw KesslerCascadeException("OPTICAL DISTORTION: Adaptive mirror wavefront error exceeded 45 nm.");
        }
        cout << "Adaptive optics mirror locked with " << fixed << setprecision(1)
             << wavefrontErrorNm << " nm wavefront error." << endl;
    }
};

class OrbitalClearingUnit {
protected:
    string turretID;
    bool laserArmed;

public:
    static int activeTurrets;

    OrbitalClearingUnit(string id) : turretID(id), laserArmed(true) {
        activeTurrets++;
    }

    virtual ~OrbitalClearingUnit() {
        activeTurrets--;
    }

    virtual void executeAblationSweep() = 0;

    friend class OrbitalTrafficCommand;

    friend ostream& operator<<(ostream& out, const OrbitalClearingUnit& unit) {
        out << "[Laser Node: " << unit.turretID << " | Array: " << (unit.laserArmed ? "ARMED" : "SAFE") << "]";
        return out;
    }
};

int OrbitalClearingUnit::activeTurrets = 0;

class PhasedRadarModule : virtual public OrbitalClearingUnit {
protected:
    double debrisCrossSectionCm2;

public:
    PhasedRadarModule(string id, double crossSection) : OrbitalClearingUnit(id), debrisCrossSectionCm2(crossSection) {}

    void trackDebrisFragment() {
        cout << "Phased-array tracker [" << turretID << "] locked onto " << debrisCrossSectionCm2 << " cm2 fragment." << endl;
    }
};

class PulsedLaserModule : virtual public OrbitalClearingUnit {
protected:
    double pulseEnergyKJ;

public:
    PulsedLaserModule(string id, double energy) : OrbitalClearingUnit(id), pulseEnergyKJ(energy) {}

    void fireAblationBurst() {
        if (pulseEnergyKJ < 120.0) {
            throw KesslerCascadeException("INSUFFICIENT IMPULSE: Laser pulse below 120 kJ de-orbit threshold.");
        }
        cout << "Pulsed laser emitter [" << turretID << "] firing at " << pulseEnergyKJ << " kJ per burst." << endl;
    }
};

class OrbitalLaserSweeper : public PhasedRadarModule, public PulsedLaserModule {
private:
    AdaptiveOpticsMirror optics;
    GroundTrackingArray* groundRadar;
    RadarSweepLog<double> closingSpeedLog;
    int debrisClearedCount;

public:
    OrbitalLaserSweeper(string id, double crossSection, double energyKJ, double wavefrontNm, GroundTrackingArray* radar, int cleared)
        : OrbitalClearingUnit(id),
          PhasedRadarModule(id, crossSection),
          PulsedLaserModule(id, energyKJ),
          optics(wavefrontNm),
          groundRadar(radar),
          debrisClearedCount(cleared) {
        closingSpeedLog.recordVelocity(7.65);
        closingSpeedLog.recordVelocity(7.72);
        closingSpeedLog.recordVelocity(7.68);
    }

    ~OrbitalLaserSweeper() {
        cout << "Laser sweeper " << turretID << " beam shuttered and capacitors discharged." << endl;
    }

    int operator+(const OrbitalLaserSweeper& other) const {
        return this->debrisClearedCount + other.debrisClearedCount;
    }

    void executeAblationSweep() override {
        cout << "\n--- Orbital Debris Laser Sweeper Telemetry: " << *this << " ---" << endl;
        if (groundRadar != nullptr) {
            groundRadar->reportRadarHandover();
        }
        optics.verifyBeamFocus();
        trackDebrisFragment();
        fireAblationBurst();
        cout << "Mean Relative Orbital Velocity: " << fixed << setprecision(2) << closingSpeedLog.getAverageVelocity() << " km/s" << endl;
        cout << "De-orbited Debris Fragments: " << debrisClearedCount << endl;
    }
};

class OrbitalTrafficCommand {
public:
    void enforceConjunctionHold(OrbitalClearingUnit& unit) {
        unit.laserArmed = false;
        cout << "Traffic Command Override -> Conjunction corridor hold engaged on " << unit.turretID << endl;
    }
};

int main() {
    GroundTrackingArray svalbardRadar("RADAR-SVALBARD-03", 64.5);

    OrbitalLaserSweeper* sweeperAlpha = new OrbitalLaserSweeper("LEO-SWEEPER-01", 18.5, 165.0, 22.0, &svalbardRadar, 42);
    OrbitalLaserSweeper* sweeperBeta = new OrbitalLaserSweeper("LEO-SWEEPER-02", 12.0, 95.0, 31.5, &svalbardRadar, 29);

    OrbitalClearingUnit* defenseGrid[2] = { sweeperAlpha, sweeperBeta };

    for (int i = 0; i < 2; i++) {
        try {
            defenseGrid[i]->executeAblationSweep();
        } catch (const KesslerCascadeException& e) {
            cout << "EXCEPTION CAUGHT -> " << e.what() << endl;
        }
    }

    int totalFragmentsCleared = *sweeperAlpha + *sweeperBeta;
    cout << "\nTotal Combined Debris Fragments Cleared: " << totalFragmentsCleared << endl;

    OrbitalTrafficCommand command;
    command.enforceConjunctionHold(*sweeperAlpha);

    cout << "\nActive Orbital Laser Turrets: " << OrbitalClearingUnit::activeTurrets << endl;

    for (int i = 0; i < 2; i++) {
        delete defenseGrid[i];
    }

    cout << "Active Turrets After Stand-Down: " << OrbitalClearingUnit::activeTurrets << endl;

    return 0;
}
