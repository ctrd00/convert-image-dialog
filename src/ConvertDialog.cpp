#include "ConvertDialog.h"

#include <QCheckBox>
#include <QComboBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QMessageBox>

#ifdef WITH_KDE
#  include <KLocalizedString>
#  include <KMessageBox>
#endif

#include "ImageConverter.h"

// ---------------------------------------------------------------------------
// Static data tables
// ---------------------------------------------------------------------------

struct FormatInfo {
    const char *ext;
    const char *label;
};

static constexpr FormatInfo kFormats[] = {
    { "jpg", "JPEG" },
    { "png", "PNG"  },
};

struct SizePreset {
    const char *label;
    int percent;   // 0 = no resize
};

static constexpr SizePreset kSizes[] = {
    { "Actual Size", 0  },
    { "Large",       80 },
    { "Medium",      50 },
    { "Small",       30 },
};

// ---------------------------------------------------------------------------

ConvertDialog::ConvertDialog(const QStringList &inputFiles, QWidget *parent)
    : QDialog(parent)
    , m_inputFiles(inputFiles)
{
    setWindowTitle(tr("Convert Image"));
    setupUi();
}

void ConvertDialog::setupUi()
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 16);
    mainLayout->setSpacing(12);

    // --- Format row ---
    m_formatCombo = new QComboBox;
    for (const auto &f : kFormats)
        m_formatCombo->addItem(QString::fromLatin1(f.label));

    // --- Image Size row ---
    m_sizeCombo = new QComboBox;
    for (const auto &s : kSizes)
        m_sizeCombo->addItem(QString::fromUtf8(s.label));

    // --- Form layout ---
    auto *form = new QFormLayout;
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setHorizontalSpacing(10);
    form->setVerticalSpacing(10);
    form->addRow(tr("Format:"),     m_formatCombo);
    form->addRow(tr("Image Size:"), m_sizeCombo);
    mainLayout->addLayout(form);

    // --- Preserve Metadata checkbox ---
    m_metaCheck = new QCheckBox(tr("Preserve Metadata"));
    m_metaCheck->setChecked(true);
    mainLayout->addWidget(m_metaCheck);

    // --- Separator ---
    auto *separator = new QFrame;
    separator->setFrameShape(QFrame::HLine);
    separator->setFrameShadow(QFrame::Sunken);
    mainLayout->addWidget(separator);

    // --- Buttons (right-aligned) ---
    auto *btnLayout = new QHBoxLayout;
    btnLayout->setSpacing(8);
    btnLayout->addStretch();

    auto *cancelButton = new QPushButton(tr("Cancel"));
    m_convertButton    = new QPushButton;
    m_convertButton->setDefault(true);

    btnLayout->addWidget(cancelButton);
    btnLayout->addWidget(m_convertButton);
    mainLayout->addLayout(btnLayout);

    // --- Connections ---
    connect(m_formatCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ConvertDialog::onFormatChanged);
    connect(cancelButton,    &QPushButton::clicked, this, &QDialog::reject);
    connect(m_convertButton, &QPushButton::clicked, this, &ConvertDialog::onConvert);

    onFormatChanged(0);  // initialise label and button text

    layout()->setSizeConstraint(QLayout::SetFixedSize);
}

void ConvertDialog::onFormatChanged(int index)
{
    if (index < 0 || index >= static_cast<int>(std::size(kFormats)))
        return;

    m_convertButton->setText(
        tr("Convert to %1").arg(QString::fromLatin1(kFormats[index].label)));
}

void ConvertDialog::onConvert()
{
    const int  fmtIdx  = m_formatCombo->currentIndex();
    const int  sizeIdx = m_sizeCombo->currentIndex();

    if (fmtIdx < 0 || sizeIdx < 0)
        return;

    const QString ext      = QString::fromLatin1(kFormats[fmtIdx].ext);
    const int     percent  = kSizes[sizeIdx].percent;
    const bool    keepMeta = m_metaCheck->isChecked();

    QStringList failures;
    for (const QString &file : std::as_const(m_inputFiles)) {
        if (!convertFile(file, ext, percent, keepMeta))
            failures.append(file);
    }

    if (!failures.isEmpty()) {
#ifdef WITH_KDE
        KMessageBox::errorList(this,
            tr("The following files could not be converted:"),
            failures);
#else
        QMessageBox::critical(this, tr("Conversion Failed"),
            tr("The following files could not be converted:\n\n") +
            failures.join(QLatin1Char('\n')));
#endif
    }

    accept();
}

bool ConvertDialog::convertFile(const QString &inputPath, const QString &format,
                                int percent, bool keepMeta)
{
    return convertImage(inputPath, format, percent, keepMeta);
}
