#pragma once
#include "SandboxWidget.hpp"
#include <QCheckBox>
#include <QMainWindow>
#include <QPushButton>
#include <QRadioButton>
#include <QSlider>

class MainWindow : public QMainWindow {
  Q_OBJECT
public:
  explicit MainWindow(QWidget *parent = nullptr);

private slots:
  void typeChanged();
  void brushChanged(int value);
  void pauseChanged(int state);

private:
  SandboxWidget *m_sandboxWidget;
  QRadioButton *m_sandBtn;
  QRadioButton *m_waterBtn;
  QRadioButton *m_wallBtn;
  QRadioButton *m_acidBtn;
  QRadioButton *m_fireBtn;
  QRadioButton *m_plantBtn;
  QRadioButton *m_stoneBtn;
  QRadioButton *m_metalBtn;
  QRadioButton *m_steamBtn;
  QRadioButton *m_woodBtn;
  QRadioButton *m_iceBtn;
  QRadioButton *m_gasBtn;
  QRadioButton *m_gunPowderBtn;
  QRadioButton *m_oilBtn;
  QRadioButton *m_lavaBtn;
  QRadioButton *m_eraseBtn;
  QSlider *m_brushSlider;
  QCheckBox *m_pauseBox;
};
