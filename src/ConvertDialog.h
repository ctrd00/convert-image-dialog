#pragma once

#include <QDialog>
#include <QStringList>

class QCheckBox;
class QComboBox;
class QPushButton;

class ConvertDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ConvertDialog(const QStringList &inputFiles, QWidget *parent = nullptr);

private Q_SLOTS:
    void onFormatChanged(int index);
    void onConvert();

private:
    void setupUi();
    bool convertFile(const QString &inputPath, const QString &format,
                     int percent, bool keepMeta);

    QStringList  m_inputFiles;
    QComboBox   *m_formatCombo   = nullptr;
    QComboBox   *m_sizeCombo     = nullptr;
    QCheckBox   *m_metaCheck     = nullptr;
    QPushButton *m_convertButton = nullptr;
};
