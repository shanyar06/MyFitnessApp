#include "AppState.h"
#include <QDate>

void AppState::addDummyRun() {
    RunRecord r;
    r.dateIso = QDate::currentDate().toString(Qt::ISODate);
    r.distanceKm = 7.2;
    r.durationSec = 42 * 60 + 15;
    r.avgPaceMinPerKm = 5.87;
    runs.push_back(r);
}
