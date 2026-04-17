#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , isModified(false)
{
    ui->setupUi(this);

    setCurrentFile(QString());
    ui->editor->setFocus();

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

    connect(ui->editor, &QPlainTextEdit::textChanged, this, &MainWindow::onTextChanged);

    ui->actionNew->setShortcut(QKeySequence::New);
    ui->actionOpen->setShortcut(QKeySequence::Open);
    ui->actionSave->setShortcut(QKeySequence::Save);
    ui->actionExit->setShortcut(tr("Ctrl+Q"));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onTextChanged()
{
    if (!isModified) {
        isModified = true;
        setWindowModified(true);
    }
}

void MainWindow::onNewTriggered()
{
    if (maybeSave()) {
        ui->editor->clear();
        setCurrentFile(QString());
    }
}

void MainWindow::onOpenTriggered()
{
    if (maybeSave()) {
        QString fileName = QFileDialog::getOpenFileName(this);
        if (!fileName.isEmpty()) {
            loadFile(fileName);
        }
    }
}

void MainWindow::onSaveTriggered()
{
    if (curFile.isEmpty()) {
        onSaveAsTriggered();
    } else {
        saveFile(curFile);
    }
}

void MainWindow::onSaveAsTriggered()
{
    QString fileName = QFileDialog::getSaveFileName(this);
    if (!fileName.isEmpty()) {
        saveFile(fileName);
    }
}

void MainWindow::onExitTriggered()
{
    close();
}

void MainWindow::onAboutTriggered()
{
    QMessageBox::about(this, tr("About QuickPad"),
                       tr("QuickPad Version 2.0\nText Editor with File I/O support."));
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (maybeSave()) {
        event->accept();
    } else {
        event->ignore();
    }
}

bool MainWindow::maybeSave()
{
    if (!isModified) return true;

    const QMessageBox::StandardButton ret = QMessageBox::warning(this, tr("QuickPad"),
                                                                 tr("The document has been modified.\nDo you want to save your changes?"),
                                                                 QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);

    switch (ret) {
    case QMessageBox::Save:
        onSaveTriggered();
        return !isModified;
    case QMessageBox::Cancel:
        return false;
    default:
        break;
    }
    return true;
}

void MainWindow::loadFile(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QFile::ReadOnly | QFile::Text)) return;

    QTextStream in(&file);
    ui->editor->setPlainText(in.readAll());

    setCurrentFile(fileName);
    statusBar()->showMessage(tr("File loaded"), 2000);
}

void MainWindow::saveFile(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QFile::WriteOnly | QFile::Text)) return;

    QTextStream out(&file);
    out << ui->editor->toPlainText();

    setCurrentFile(fileName);
    statusBar()->showMessage(tr("File saved"), 2000);
}

void MainWindow::setCurrentFile(const QString &fileName)
{
    curFile = fileName;
    isModified = false;
    setWindowModified(false);

    QString shownName = curFile.isEmpty() ? "untitled.txt" : QFileInfo(curFile).fileName();
    setWindowTitle(tr("%1[*] - QuickPad").arg(shownName));
}
