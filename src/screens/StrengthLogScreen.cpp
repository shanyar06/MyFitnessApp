#include "StrengthLogScreen.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QTextEdit>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QMessageBox>
#include <QDate>
#include <QAbstractSpinBox>
#include <QLayout>


static QLabel* makeErrorLabel(QWidget* parent) {
    auto* l = new QLabel(parent);
    l->setStyleSheet("color: #d32f2f;"); // red-ish
    l->setVisible(false);
    return l;
}

static QWidget* wrapWithStepper(QAbstractSpinBox* spin, QWidget* parent = nullptr) {
    auto* container = new QWidget(parent);
    auto* h = new QHBoxLayout(container);
    h->setContentsMargins(0, 0, 0, 0);
    h->setSpacing(8);

    spin->setButtonSymbols(QAbstractSpinBox::NoButtons);

    spin->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    auto* up = new QPushButton("▲", container);
    auto* down = new QPushButton("▼", container);

    up->setObjectName("SpinStep");
    down->setObjectName("SpinStep");

    up->setFixedSize(28, 18);
    down->setFixedSize(28, 18);

    auto* v = new QVBoxLayout();
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(4);
    v->addWidget(up);
    v->addWidget(down);

    QObject::connect(up, &QPushButton::clicked, spin, &QAbstractSpinBox::stepUp);
    QObject::connect(down, &QPushButton::clicked, spin, &QAbstractSpinBox::stepDown);

    h->addWidget(spin, 1);
    h->addLayout(v);

    return container;
}

StrengthLogScreen::StrengthLogScreen(AppState* state, QWidget* parent)
    : QWidget(parent), state_(state) {
    setupUi();
    setDefaults();
    validateForm();
}

void StrengthLogScreen::setupUi() {
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(24, 24, 24, 24);
    root->setSpacing(14);

    header_ = new QLabel("Log Strength Workout", this);
    QFont hf = header_->font();
    hf.setPointSize(18);
    hf.setBold(true);
    header_->setFont(hf);

    helper_ = new QLabel("Enter sets/reps/weight. Save is disabled until inputs are valid.", this);
    helper_->setObjectName("Muted");

    root->addWidget(header_);
    root->addWidget(helper_);

    //form
    auto* formWrap = new QWidget(this);
    auto* form = new QFormLayout(formWrap);
    form->setLabelAlignment(Qt::AlignRight);
    form->setFormAlignment(Qt::AlignTop);
    form->setHorizontalSpacing(14);
    form->setVerticalSpacing(10);

    exerciseCombo_ = new QComboBox(this);
    exerciseCombo_->addItem("Select an exercise…");
    exerciseCombo_->addItems({
        "Squat", "Bench Press", "Deadlift", "Overhead Press",
        "Pull-up", "Row", "Lunge", "Leg Press", "Lat Pulldown"
    });

    customExercise_ = new QLineEdit(this);
    customExercise_->setPlaceholderText("Or type a custom exercise (optional)");

    sets_ = new QSpinBox(this);
    sets_->setRange(0, 50);
    sets_->setValue(0);

    reps_ = new QSpinBox(this);
    reps_->setRange(0, 200);
    reps_->setValue(0);

    weight_ = new QDoubleSpinBox(this);
    weight_->setRange(-9999.0, 9999.0);     // validate >= 0; allow negative to demo error handling
    weight_->setDecimals(1);
    weight_->setSingleStep(2.5);
    weight_->setValue(0.0);

    notes_ = new QTextEdit(this);
    notes_->setPlaceholderText("Notes (optional): e.g., RPE, tempo, pain/discomfort, cues...");

    //error labels per field
    errorExercise_ = makeErrorLabel(this);
    errorSets_ = makeErrorLabel(this);
    errorReps_ = makeErrorLabel(this);
    errorWeight_ = makeErrorLabel(this);

    form->addRow("Exercise:", exerciseCombo_);
    form->addRow("", errorExercise_);

    form->addRow("Custom name:", customExercise_);

    //wrapped spin controls
    form->addRow("Sets:", wrapWithStepper(sets_, this));
    form->addRow("", errorSets_);

    form->addRow("Reps:", wrapWithStepper(reps_, this));
    form->addRow("", errorReps_);

    form->addRow("Weight (kg):", wrapWithStepper(weight_, this));
    form->addRow("", errorWeight_);

    form->addRow("Notes:", notes_);

    root->addWidget(formWrap, 1);

    //buttons
    auto* row = new QHBoxLayout();
    backBtn_ = new QPushButton("Back", this);
    clearBtn_ = new QPushButton("Clear", this);
    saveBtn_ = new QPushButton("Save Workout", this);
    saveBtn_->setMinimumHeight(40);
    saveBtn_->setObjectName("Primary");

    row->addWidget(backBtn_);
    row->addWidget(clearBtn_);
    row->addStretch(1);
    row->addWidget(saveBtn_);

    root->addLayout(row);

    //connections
    connect(backBtn_, &QPushButton::clicked, this, [this] {
        emit requestNavigate(ScreenId::Home);
    });

    connect(clearBtn_, &QPushButton::clicked, this, &StrengthLogScreen::onClear);
    connect(saveBtn_, &QPushButton::clicked, this, &StrengthLogScreen::onSave);

    //validate on any change
    connect(exerciseCombo_, &QComboBox::currentIndexChanged, this, &StrengthLogScreen::validateForm);
    connect(customExercise_, &QLineEdit::textChanged, this, &StrengthLogScreen::validateForm);
    connect(sets_, qOverload<int>(&QSpinBox::valueChanged), this, &StrengthLogScreen::validateForm);
    connect(reps_, qOverload<int>(&QSpinBox::valueChanged), this, &StrengthLogScreen::validateForm);
    connect(weight_, qOverload<double>(&QDoubleSpinBox::valueChanged), this, &StrengthLogScreen::validateForm);
}

void StrengthLogScreen::setDefaults() {
    exerciseCombo_->setCurrentIndex(0);
    customExercise_->clear();
    sets_->setValue(3);      //default
    reps_->setValue(8);      //default
    weight_->setValue(0.0);  //bodyweight default
    notes_->clear();
}

void StrengthLogScreen::validateForm() {
    const bool hasDropdownExercise = (exerciseCombo_->currentIndex() > 0);
    const bool hasCustomExercise = (!customExercise_->text().trimmed().isEmpty());

    const bool exerciseOk = hasDropdownExercise || hasCustomExercise;
    const bool setsOk = (sets_->value() >= 1);
    const bool repsOk = (reps_->value() >= 1);
    const bool weightOk = (weight_->value() >= 0.0);

    //show error messages
    if (!exerciseOk) {
        errorExercise_->setText("Please select an exercise or enter a custom name.");
        errorExercise_->setVisible(true);
    } else {
        errorExercise_->setVisible(false);
    }

    if (!setsOk) {
        errorSets_->setText("Sets must be at least 1.");
        errorSets_->setVisible(true);
    } else {
        errorSets_->setVisible(false);
    }

    if (!repsOk) {
        errorReps_->setText("Reps must be at least 1.");
        errorReps_->setVisible(true);
    } else {
        errorReps_->setVisible(false);
    }

    if (!weightOk) {
        errorWeight_->setText("Weight cannot be negative.");
        errorWeight_->setVisible(true);
    } else {
        errorWeight_->setVisible(false);
    }

    formValid_ = exerciseOk && setsOk && repsOk && weightOk;
    saveBtn_->setEnabled(formValid_);
}

void StrengthLogScreen::onClear() {
    const auto res = QMessageBox::question(
        this,
        "Clear form?",
        "This will reset all fields to default values.",
        QMessageBox::Yes | QMessageBox::No
    );

    if (res == QMessageBox::Yes) {
        setDefaults();
        validateForm();
    }
}

void StrengthLogScreen::onSave() {
    validateForm();
    if (!formValid_) {
        QMessageBox::warning(this, "Cannot save", "Please fix the highlighted fields before saving.");
        return;
    }

    StrengthRecord rec;
    rec.dateIso = QDate::currentDate().toString(Qt::ISODate);

    const QString custom = customExercise_->text().trimmed();
    rec.exercise = (!custom.isEmpty()) ? custom : exerciseCombo_->currentText();

    rec.sets = sets_->value();
    rec.reps = reps_->value();
    rec.weightKg = weight_->value();
    rec.notes = notes_->toPlainText().trimmed();

    state_->strength.push_back(rec);
    emit stateChanged();

    QMessageBox::information(
        this,
        "Saved",
        QString("Saved: %1 — %2x%3 @ %4 kg")
            .arg(rec.exercise)
            .arg(rec.sets)
            .arg(rec.reps)
            .arg(rec.weightKg, 0, 'f', 1)
    );

    //after saving, back to home
    emit requestNavigate(ScreenId::Home);
}
