#include "HomeScreen.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QListWidget>
#include <QGroupBox>
#include <QListWidgetItem>
#include <QFont>
#include <QColor>

static void addSectionHeader(QListWidget* list, const QString& text) {
    auto* item = new QListWidgetItem(text);
    item->setFlags(Qt::NoItemFlags);  // not selectable

    QFont f = item->font();
    f.setBold(true);
    item->setFont(f);

    item->setForeground(QColor("#ff6a00")); // orange
    list->addItem(item);
}

HomeScreen::HomeScreen(AppState* state, QWidget* parent)
    : QWidget(parent), state_(state) {
    setupUi();
    refresh();
}

void HomeScreen::setupUi() {
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(24, 24, 24, 24);
    root->setSpacing(16);

    header_ = new QLabel("MyFitnessApp", this);
    header_->setObjectName("Title");

    QFont hf = header_->font();
    hf.setPointSize(22);
    hf.setBold(true);
    header_->setFont(hf);

    subtitle_ = new QLabel("Unified run + strength tracking (prototype)", this);
    subtitle_->setObjectName("Muted");

    root->addWidget(header_);
    root->addWidget(subtitle_);

    auto* actionsRow = new QHBoxLayout();
    startRunBtn_ = new QPushButton("Start a Run", this);
    startRunBtn_->setMinimumHeight(40);
    startRunBtn_->setObjectName("Primary");

    strengthLogBtn_ = new QPushButton("Log Strength", this);
    strengthLogBtn_->setMinimumHeight(40);

    addDummyRunBtn_ = new QPushButton("Add Dummy Run (for demo)", this);

    actionsRow->addWidget(startRunBtn_);
    actionsRow->addWidget(strengthLogBtn_);
    actionsRow->addStretch(1);
    actionsRow->addWidget(addDummyRunBtn_);

    root->addLayout(actionsRow);

    auto* box = new QGroupBox("Recent Activity", this);
    box->setObjectName("Card");
    auto* boxLayout = new QVBoxLayout(box);

    activityList_ = new QListWidget(this);
    activityList_->setWordWrap(true);
    activityList_->setUniformItemSizes(false);
    boxLayout->addWidget(activityList_);
    root->addWidget(box, 1);

    connect(startRunBtn_, &QPushButton::clicked, this, [this] {
        emit requestNavigate(ScreenId::RunStart);
    });

    connect(strengthLogBtn_, &QPushButton::clicked, this, [this] {
        emit requestNavigate(ScreenId::StrengthLog);
    });

    connect(addDummyRunBtn_, &QPushButton::clicked, this, [this] {
        state_->addDummyRun();
        emit stateChanged();
    });
    
}

void HomeScreen::refresh() {
    activityList_->clear();

    const bool hasRuns = !state_->runs.isEmpty();
    const bool hasStrength = !state_->strength.isEmpty();

    if (!hasRuns && !hasStrength) {
        activityList_->addItem("No activity yet.");
        return;
    }

    //Runs
    if (hasRuns) {
        addSectionHeader(activityList_, "** Your Run **");
        for (const auto& r : state_->runs) {
            const QString item =
                QString("%1 • %2 km • %3:%4 • pace %5 min/km")
                    .arg(r.dateIso)
                    .arg(r.distanceKm, 0, 'f', 1)
                    .arg(r.durationSec / 60)
                    .arg(r.durationSec % 60, 2, 10, QChar('0'))
                    .arg(r.avgPaceMinPerKm, 0, 'f', 2);

            activityList_->addItem(item);
        }
    }

    //strength
    if (hasStrength) {
        addSectionHeader(activityList_, "** Your Workout **");
        for (const auto& s : state_->strength) {
            const QString item =
                QString("%1 • %2 • %3×%4 @ %5 kg")
                    .arg(s.dateIso)
                    .arg(s.exercise)
                    .arg(s.sets)
                    .arg(s.reps)
                    .arg(s.weightKg, 0, 'f', 1);

            activityList_->addItem(item);
        }
    }
}
