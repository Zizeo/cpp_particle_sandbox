#include "MainWindow.hpp"
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  setWindowTitle("Particle Sandbox (Qt6)");

  QWidget *central = new QWidget(this);
  setCentralWidget(central);
  QHBoxLayout *mainLayout = new QHBoxLayout(central);

  m_sandboxWidget = new SandboxWidget(this);
  mainLayout->addWidget(m_sandboxWidget, 1);

  QVBoxLayout *ctrlLayout = new QVBoxLayout();
  mainLayout->addLayout(ctrlLayout);

  QGroupBox *typeGroup = new QGroupBox("Material", this);
  QVBoxLayout *typeLayout = new QVBoxLayout(typeGroup);
  m_sandBtn = new QRadioButton("Sand", this);
  m_waterBtn = new QRadioButton("Water", this);
  m_wallBtn = new QRadioButton("Wall", this);
  m_acidBtn = new QRadioButton("Acid", this);
  m_fireBtn = new QRadioButton("Fire", this);
  m_plantBtn = new QRadioButton("Plant", this);
  m_metalBtn = new QRadioButton("Metal", this);
  m_stoneBtn = new QRadioButton("Stone", this);
  m_woodBtn = new QRadioButton("Wood", this);
  m_iceBtn = new QRadioButton("Ice", this);
  m_gasBtn = new QRadioButton("Gas", this);
  m_gunPowderBtn = new QRadioButton("GunPowder", this);
  m_oilBtn = new QRadioButton("Oil", this);
  m_lavaBtn = new QRadioButton("Lava", this);
  m_steamBtn = new QRadioButton("Steam", this);
  m_eraseBtn = new QRadioButton("Erase", this);

  m_sandBtn->setChecked(true);
  typeLayout->addWidget(m_sandBtn);
  typeLayout->addWidget(m_waterBtn);
  typeLayout->addWidget(m_wallBtn);
  typeLayout->addWidget(m_acidBtn);
  typeLayout->addWidget(m_fireBtn);
  typeLayout->addWidget(m_plantBtn);
  typeLayout->addWidget(m_metalBtn);
  typeLayout->addWidget(m_stoneBtn);
  typeLayout->addWidget(m_woodBtn);
  typeLayout->addWidget(m_iceBtn);
  typeLayout->addWidget(m_gasBtn);
  typeLayout->addWidget(m_gunPowderBtn);
  typeLayout->addWidget(m_oilBtn);
  typeLayout->addWidget(m_lavaBtn);
  typeLayout->addWidget(m_steamBtn);
  typeLayout->addWidget(m_eraseBtn);

  ctrlLayout->addWidget(typeGroup);

  connect(m_sandBtn, &QRadioButton::toggled, this, &MainWindow::typeChanged);
  connect(m_waterBtn, &QRadioButton::toggled, this, &MainWindow::typeChanged);
  connect(m_wallBtn, &QRadioButton::toggled, this, &MainWindow::typeChanged);
  connect(m_acidBtn, &QRadioButton::toggled, this, &MainWindow::typeChanged);
  connect(m_fireBtn, &QRadioButton::toggled, this, &MainWindow::typeChanged);
  connect(m_eraseBtn, &QRadioButton::toggled, this, &MainWindow::typeChanged);
  connect(m_plantBtn, &QRadioButton::toggled, this, &MainWindow::typeChanged);
  connect(m_metalBtn, &QRadioButton::toggled, this, &MainWindow::typeChanged);
  connect(m_stoneBtn, &QRadioButton::toggled, this, &MainWindow::typeChanged);
  connect(m_woodBtn, &QRadioButton::toggled, this, &MainWindow::typeChanged);
  connect(m_iceBtn, &QRadioButton::toggled, this, &MainWindow::typeChanged);
  connect(m_gasBtn, &QRadioButton::toggled, this, &MainWindow::typeChanged);
  connect(m_gunPowderBtn, &QRadioButton::toggled, this,
          &MainWindow::typeChanged);
  connect(m_oilBtn, &QRadioButton::toggled, this, &MainWindow::typeChanged);
  connect(m_lavaBtn, &QRadioButton::toggled, this, &MainWindow::typeChanged);
  connect(m_steamBtn, &QRadioButton::toggled, this, &MainWindow::typeChanged);


  ctrlLayout->addWidget(new QLabel("Brush Size:", this));
  m_brushSlider = new QSlider(Qt::Horizontal, this);
  m_brushSlider->setRange(1, 15);
  m_brushSlider->setValue(3);
  ctrlLayout->addWidget(m_brushSlider);
  connect(m_brushSlider, &QSlider::valueChanged, this,
          &MainWindow::brushChanged);

  m_pauseBox = new QCheckBox("Pause", this);
  ctrlLayout->addWidget(m_pauseBox);
  connect(m_pauseBox, &QCheckBox::stateChanged, this,
          &MainWindow::pauseChanged);

  QPushButton *clearBtn = new QPushButton("Clear All", this);
  ctrlLayout->addWidget(clearBtn);
  connect(clearBtn, &QPushButton::clicked, m_sandboxWidget,
          &SandboxWidget::clearSandbox);

  ctrlLayout->addStretch();
}

void MainWindow::typeChanged() {
  if (m_sandBtn->isChecked())
    m_sandboxWidget->setParticleType(ParticleType::Sand);
  else if (m_waterBtn->isChecked())
    m_sandboxWidget->setParticleType(ParticleType::Water);
  else if (m_wallBtn->isChecked())
    m_sandboxWidget->setParticleType(ParticleType::Wall);
  else if (m_acidBtn->isChecked())
    m_sandboxWidget->setParticleType(ParticleType::Acid);
  else if (m_fireBtn->isChecked())
    m_sandboxWidget->setParticleType(ParticleType::Fire);
  else if (m_plantBtn->isChecked())
    m_sandboxWidget->setParticleType(ParticleType::Plant);
  else if (m_metalBtn->isChecked())
    m_sandboxWidget->setParticleType(ParticleType::Metal);
  else if (m_stoneBtn->isChecked())
    m_sandboxWidget->setParticleType(ParticleType::Stone);
  else if (m_woodBtn->isChecked())
    m_sandboxWidget->setParticleType(ParticleType::Wood);
  else if (m_iceBtn->isChecked())
    m_sandboxWidget->setParticleType(ParticleType::Ice);
  else if (m_gasBtn->isChecked())
    m_sandboxWidget->setParticleType(ParticleType::Gas);
  else if (m_gunPowderBtn->isChecked())
    m_sandboxWidget->setParticleType(ParticleType::GunPowder);
  else if (m_oilBtn->isChecked())
    m_sandboxWidget->setParticleType(ParticleType::Oil);
  else if (m_lavaBtn->isChecked())
    m_sandboxWidget->setParticleType(ParticleType::Lava);
  else if (m_eraseBtn->isChecked())
    m_sandboxWidget->setParticleType(ParticleType::Empty);
  else if (m_steamBtn->isChecked())
    m_sandboxWidget->setParticleType(ParticleType::Steam);
}

void MainWindow::brushChanged(int value) {
  m_sandboxWidget->setBrushSize(value);
}

void MainWindow::pauseChanged(int state) {
  m_sandboxWidget->setPaused(state == Qt::Checked);
}
