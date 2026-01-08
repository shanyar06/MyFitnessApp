#pragma once
#include <QString>
#include <QVector>

struct RunRecord {
    QString dateIso;
    double distanceKm = 0.0;
    int durationSec = 0;
    double avgPaceMinPerKm = 0.0;
};

struct StrengthRecord {
    QString dateIso;
    QString exercise;
    int sets = 0;
    int reps = 0;
    double weightKg = 0.0;
    QString notes;
};

class AppState {
public:
    //in-memory database
    QVector<RunRecord> runs;
    QVector<StrengthRecord> strength;

    //simulated GPS
    bool gpsReady = false;
    bool runInProgress = false;
    int currentRunElapsedSec = 0;
    double currentRunDistanceKm = 0.0;
    bool hasPendingRun = false;
    RunRecord pendingRun;

    void addDummyRun(); //dummy call
};
