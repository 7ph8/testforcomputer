#include "mainwindow.h"
#include "qforeach.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include<math.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    digitBTNs={{Qt::Key_0,ui->btnNum0},
             {Qt::Key_1,ui->btnNum1},
             {Qt::Key_2,ui->btnNum2},
             {Qt::Key_3,ui->btnNum3},
             {Qt::Key_4,ui->btnNum4},
             {Qt::Key_5,ui->btnNum5},
             {Qt::Key_6,ui->btnNum6},
             {Qt::Key_7,ui->btnNum7},
             {Qt::Key_8,ui->btnNum8},
             {Qt::Key_9,ui->btnNum9},
        };
    foreach(auto btn,digitBTNs)
        connect(btn,SIGNAL(clicked()),this,SLOT(btnNumClicked()));

   // connect(ui->btnNum0,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
   // connect(ui->btnNum1,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
   // connect(ui->btnNum2,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
   // connect(ui->btnNum3,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    //connect(ui->btnNum4,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
   // connect(ui->btnNum5,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
   // connect(ui->btnNum6,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
   // connect(ui->btnNum7,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
   // connect(ui->btnNum8,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
  //  connect(ui->btnNum9,SIGNAL(clicked()),this,SLOT(btnNumClicked()));

    connect(ui->btnPlus,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnMinus,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnMultiple,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnDivide,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));

    connect(ui->btnPercetation,SIGNAL(clicked()),this,SLOT(btnUnaryOperantorClicked()));
    connect(ui->btnInverse,SIGNAL(clicked()),this,SLOT(btnUnaryOperantorClicked()));
    connect(ui->btnSquare,SIGNAL(clicked()),this,SLOT(btnUnaryOperantorClicked()));
    connect(ui->btnSqrt,SIGNAL(clicked()),this,SLOT(btnUnaryOperantorClicked()));

    connect(ui->btnSign,SIGNAL(clicked()),this,SLOT(btnUnaryOperantorClicked()));
}

MainWindow::~MainWindow()
{
    delete ui;
}

QString MainWindow::calculation(bool *ok)
{
    double result=0;

    if (operands.size()==2 &&opcodes.size()>0){
        //取操作数
        double operand1=operands.front().toDouble();
        operands.pop_front();
        double operand2=operands.front().toDouble();
        operands.pop_front();
        //取操作符
        QString op=opcodes.front();
        opcodes.pop_front();

        if(op=="+"){
            result=operand1+operand2;
        }else if(op=="-"){
            result=operand1-operand2;
        }else if(op=="×"){
            result=operand1*operand2;
        }else if(op=="÷"){
            result=operand1/operand2;
        }
        operands.push_back(QString::number(result));


         ui->statusbar->showMessage(QString("calculation is in progress:operands is %1,opcode is %2").arg(operands.size()).arg(opcodes.size()));
    }
    else
        ui->statusbar->showMessage(QString("operands is %1,opcode is %2").arg(operands.size()).arg(opcodes.size()));

    return QString::number(result);
}

void MainWindow:: btnNumClicked()
{

    QString digit = qobject_cast<QPushButton*>(sender())->text();
    if (digit=="0"&&operand=="0")
        digit="";
    if(operand=="0"&&digit!="0")
        operand="";
    operand+=digit;
    //QString str=ui->Display->text();
   // str+=qobject_cast<QPushButton*>(sender())->text();

    ui->Display->setText(operand);
    //ui->statusbar->showMessage(qobject_cast<QPushButton*>(sender())->text()+"btn clicked");

}




void MainWindow::on_btnPeriod_clicked()
{
     //QString str=ui->Display->text();
    if(!operand.contains("."))
        operand+=qobject_cast<QPushButton*>(sender())->text();
    ui->Display->setText(operand);
}


void MainWindow::on_btnDel_clicked()
{
    // QString str=ui->Display->text();
    operand=operand.left(operand.length()-1);
    ui->Display->setText(operand);
}


void MainWindow::on_btnClearAll_clicked()
{
    operand.clear();
    ui->Display->setText(operand);
}
void MainWindow::btnBinaryOperatorClicked()
{
    ui->statusbar->showMessage("last operand"+operand);
    QString opcode = qobject_cast<QPushButton*>(sender())->text();
    qDebug()<<opcode;

    if(operand!="")
    {
        operands.push_back(operand);
        operand ="";

        opcodes.push_back(opcode);


    QString result=calculation();

    ui->Display->setText(result);
    }
}

void MainWindow::btnUnaryOperantorClicked()
{
    if(operand!="")
    {
        double result=operand.toDouble();
        //operands.push_back(operand);
        operand ="";

        QString op =qobject_cast<QPushButton*>(sender())->text();

        if(op=="%")
            result /=100.0;
        else if(op=="1/x")
            result=1/result;
        else if(op=="x^2")
            result *=result;
        else if(op=="√")
            result=sqrt(result);
        else if(op=="±")
            result=-result;

        ui->Display->setText(QString::number(result));

    }

}

void MainWindow::on_btnEqual_clicked()
{
    if(operand!="")
    {
        operands.push_back(operand);
        operand ="";
    }
     QString result=calculation();
     ui->Display->setText(result);

}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
   // qDebug()<<event->key();
    foreach (auto btnKey, digitBTNs.keys())
   {
       if(event->key()==btnKey)
            digitBTNs[btnKey]->animateClick();
   }

    //if(event->key()==Qt::Key_0)
        // qDebug()<<event->key();
     //   ui->btnNum0->animateClick();
    //else if(event->key()==Qt::Key_1)
       //  ui->btnNum1->animateClick();



   // 运算符
   switch (event->key()) {
   case Qt::Key_Plus:
       ui->btnPlus->animateClick();
       break;
   case Qt::Key_Minus:
       ui->btnMinus->animateClick();
       break;
   case Qt::Key_Asterisk:
       ui->btnMultiple->animateClick();
       break;
   case Qt::Key_Slash:
       ui->btnDivide->animateClick();
       break;


   case Qt::Key_Period:
   case Qt::Key_Comma:
       ui->btnPeriod->animateClick();
       break;
   case Qt::Key_Backspace:
       ui->btnDel->animateClick();
       break;
   case Qt::Key_Escape:
       ui->btnClearAll->animateClick();
       break;
   case Qt::Key_Equal:
   case Qt::Key_Return:
       ui->btnEqual->animateClick();
       break;


   case Qt::Key_Percent:
       ui->btnPercetation->animateClick();
       break;
   default:
       break;
   }
}




