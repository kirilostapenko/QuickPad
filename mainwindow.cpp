#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    statusBar()->showMessage("Ready", 2000);

    connect(ui->actionNew, &QAction::triggered, this, &MainWindow::onNewTriggered);
    connect(ui->actionOpen, &QAction::triggered, this, &MainWindow::onOpenTriggered);
    connect(ui->actionSave, &QAction::triggered, this, &MainWindow::onSaveTriggered);
    connect(ui->actionSave_As, &QAction::triggered, this, &MainWindow::onSaveAsTriggered);
    connect(ui->actionExit, &QAction::triggered, this, &MainWindow::onExitTriggered);
    connect(ui->actionAbout, &QAction::triggered, this, &MainWindow::onAboutTriggered);

    connect(ui->actionCut, &QAction::triggered, ui->editor, &QPlainTextEdit::cut);
    connect(ui->actionCopy, &QAction::triggered, ui->editor, &QPlainTextEdit::copy);
    connect(ui->actionPaste, &QAction::triggered, ui->editor, &QPlainTextEdit::paste);
    connect(ui->actionSelect_All, &QAction::triggered, ui->editor, &QPlainTextEdit::selectAll);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onNewTriggered()
{
    bool ok = false;
    QString name = QInputDialog::getText(this, "New Document", "Enter document name:", QLineEdit::Normal, "untitled.txt", &ok);

    if (ok && !name.trimmed().isEmpty()) {
        ui->editor->clear();
        statusBar()->showMessage("Created: " + name, 3000);
    }
}

void MainWindow::onOpenTriggered()
{
    QString path = QFileDialog::getOpenFileName(this, "Open File", "", "Text files (*.txt);;All files (*)");
    if (!path.isEmpty()) {
        statusBar()->showMessage("Selected: " + path, 3000);
    }
}

void MainWindow::onSaveTriggered()
{
    statusBar()->showMessage("Saved", 2000);
}

void MainWindow::onSaveAsTriggered()
{
    QString path = QFileDialog::getSaveFileName(this, "Save As", "", "Text files (*.txt);;All files (*)");
    if (!path.isEmpty()) {
        statusBar()->showMessage("Save location: " + path, 3000);
    }
}

void MainWindow::onExitTriggered()
{
    QMessageBox::StandardButton reply = QMessageBox::question(this, "Exit", "Do you really want to exit?", QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        close();
    }
}

void MainWindow::onAboutTriggered()
{
    QMessageBox::about(this, "About QuickPad", "QuickPad - Simple Text Editor\nVersion 1.0\nCreated by Kiril Ostapenko.");
}
