#pragma once
#include <QWidget>

class QLabel;
class QPushButton;
class QLineEdit;
class QComboBox;
class QTextEdit;
class QSpinBox;
class QDoubleSpinBox;

#include "../AppState.h"
#include "../MainWindow.h"

class StrengthLogScreen : public QWidget {
    Q_OBJECT
public:
    explicit StrengthLogScreen(AppState* state, QWidget* parent = nullptr);

signals:
    void requestNavigate(ScreenId id);
    void stateChanged();

private slots:
    void validateForm();
    void onSave();
    void onClear();

private:
    void setupUi();
    void setDefaults();

    AppState* state_ = nullptr;

    QLabel* header_ = nullptr;
    QLabel* helper_ = nullptr;

    QComboBox* exerciseCombo_ = nullptr;
    QLineEdit* customExercise_ = nullptr;

    QSpinBox* sets_ = nullptr;
    QSpinBox* reps_ = nullptr;
    QDoubleSpinBox* weight_ = nullptr;

    QTextEdit* notes_ = nullptr;

    QLabel* errorExercise_ = nullptr;
    QLabel* errorSets_ = nullptr;
    QLabel* errorReps_ = nullptr;
    QLabel* errorWeight_ = nullptr;

    QPushButton* backBtn_ = nullptr;
    QPushButton* clearBtn_ = nullptr;
    QPushButton* saveBtn_ = nullptr;

    bool formValid_ = false;
};
