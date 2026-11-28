#include "playlistcard.h"
#include "qpainter.h"
#include "qstyle.h"
#include "ui_playlistcard.h"
#include "QDir"
#include <QPainterPath>

PlaylistCard::PlaylistCard(Playlist *playlist,const QString& path,QWidget *parent)
    : QFrame(parent), ui(new Ui::PlaylistCard),playlist(playlist)
{
    ui->setupUi(this);
    ui->text->setText(playlist->getName());
    QString imagePath = path + "/" + playlist->getName() + ".png";
    if(QFile::exists(imagePath)){
        QPixmap originalPixmap(imagePath);

        QPixmap roundedPixmap(originalPixmap.size());
        roundedPixmap.fill(Qt::transparent);

        QPainter painter(&roundedPixmap);
        painter.setRenderHint(QPainter::Antialiasing, true);
        painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

        QPainterPath painterPath;
        painterPath.addRoundedRect(originalPixmap.rect(), 10, 10, Qt::RelativeSize);
        painter.setClipPath(painterPath);
        painter.drawPixmap(0, 0, originalPixmap);
        painter.end();

        ui->image->setPixmap(roundedPixmap);
        ui->image->setProperty("isDefaultImage", false);

        ui->image->style()->unpolish(ui->image);
        ui->image->style()->polish(ui->image);
    }
    else{
        ui->image->setProperty("isDefaultImage",true);
    }
    ui->mainButton->raise();
    connect(ui->mainButton,&QPushButton::clicked,this, [&](){
        emit mainButtonClicked();
    });

    contextMenu = new QMenu(this);
    renameAction = new QAction("Rename Playlist", this);
    connect(renameAction, &QAction::triggered, this, &PlaylistCard::onRenameActionTriggered);
    contextMenu->addAction(renameAction);
    deleteAction = new QAction("Delete Playlist", this);
    connect(deleteAction, &QAction::triggered, this, &PlaylistCard::onDeleteActionTriggered);
    contextMenu->addAction(deleteAction);
    setImageAction = new QAction("Set Image to Playlist", this);
    connect(setImageAction, &QAction::triggered, this, &PlaylistCard::onSetImageActionTriggered);
    contextMenu->addAction(setImageAction);
    deleteImageAction = new QAction("Remove Playlist Image", this);
    connect(deleteImageAction, &QAction::triggered, this, &PlaylistCard::onDeleteImageActionTriggered);
    contextMenu->addAction(deleteImageAction);
    this->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(this,&PlaylistCard::customContextMenuRequested,this,&PlaylistCard::onCustomMenuRequested);
}

void PlaylistCard::onDeleteActionTriggered(){
    emit deleteActionClicked();
}

void PlaylistCard::onRenameActionTriggered(){
    emit renameActionClicked();
}

void PlaylistCard::onSetImageActionTriggered(){
    emit setImageActionClicked();
}

void PlaylistCard::onDeleteImageActionTriggered(){
    emit deleteImageActionClicked();
}

void PlaylistCard::onCustomMenuRequested(const QPoint& pos){
    deleteImageAction->setVisible(playlist->hasImage());
    contextMenu->exec(mapToGlobal(pos));
}

void PlaylistCard::resize(int newSize){
    this->setFixedSize(newSize, newSize);
    ui->mainButton->setFixedSize(newSize,newSize);
    ui->image->setFixedSize(newSize-50,newSize-50);
    ui->text->move(20,newSize-25);
}

PlaylistCard::~PlaylistCard()
{
    delete ui;
    delete renameAction;
    delete setImageAction;
    delete deleteAction;
    delete contextMenu;
}
