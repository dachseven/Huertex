
#include <DHT.h>
#include <DHT_U.h>
#include <LiquidCrystal.h>
#include <OneWire.h>
#include <DallasTemperature.h>
LiquidCrystal lcd(8,9,4,5,6,7);


int EntradaBoton=A0; //entrada analogica de los botones select, up, down, left, right.
int Volt=0; //variable usada para almacenar el valor del voltaje que nos devuelve la entrada analogica A0
int Boton; //nos dira el estado de la entrada analogica, es decir, el boton que esta siendo apretado.

int sensor=2; //sensor dht11
DHT dht(sensor,DHT11);

int rele=3;//rele de riego

int sensorHumedadT=A1;//sensor humedad tierra
int sensorTemperaturaT=10;//sensor de temperatura sumergible (tierra)
OneWire ourWire(sensorTemperaturaT);
DallasTemperature sensors(&ourWire);

unsigned long time0; //variables para la funcion times()
unsigned long time1 = 0;

// variables con el valor de lectura de los sensores
int temperatura = 0;
int humedad = 0; 
int humedadT = 0;
int luz = 0;

// variables para la configuracion de los sensores

int Mluz0 = 8; 
int Mluz1 = 16; 
int MhumedadT0 = 40;
int MhumedadT1 = 45;
int Mhumedad0 = 20;
int Mhumedad1 = 35;
int Mtemperatura = 28;
int Mtemperatura0 = 26;
int Mtemperatura1 = 30;



  int ok = 10;
  int up = 11;
  int down = 12;
  int left = 13;
  int right = 14;
  

int estado = 0; //controla el menu en el que estamos
int inicio=0;
int huertec=1;
int config0=2;
int config1=3;
int salir=4;


int valor = 12; //posicion del display donde colocaremos los valores numericos de la temperatura, calor, etc.
int unidad = 15; //posicion del display donde colocaremos el signo de cada tipo de unidad, como C, %, h, etc
int in = 1; //posicion donde queremos que inicien los textos
int b=0; // variable de estado, secundaria, para el control del dysplay
int c=0; // case menu config
int cc=1; //variable que dice si anteriormente subimos o bajamos con los botones
int ab=0; //abajo
int ar=1; //arriba
int cl=0; //variable que controla si hay que hacer clear
int cambio=0;
int mm=0;
int mmcursor=0;

//textos
String opcion0 = "off"; 
String opcion1 = "off";

int vopcion0;
int vopcion1;

int v2opcion0;
int v2opcion1;

String unidad0 = "c";
String unidad1 = "%";


void setup(){
  
  lcd.begin(16, 2);
  dht.begin();
  sensors.begin();
  pinMode(rele,OUTPUT);
    pinMode(sensor,INPUT);
  
}

void loop(){ ///////////////0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000

botones();
while (estado==inicio){////////////////////////0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000
botones(); 
 
   if (cl==0){
    lcd.clear();
    cl=1;
   }
   
opcion0="HuerteX";
opcion1="Configuracion";

 
  
if (cc==ab){
  lcd.setCursor(0, 1);
  lcd.print(">");
  lcd.setCursor(in, 0);
  lcd.print(opcion0);
  lcd.setCursor(in, 1);
  lcd.print(opcion1); 
}else if (cc==ar){
  lcd.setCursor(0, 0);
  lcd.print(">");
  lcd.setCursor(in, 0);
  lcd.print(opcion0);
  lcd.setCursor(in, 1);
  lcd.print(opcion1); 
}
   
if (Boton==up){
cc=ar;
delay(250);
lcd.clear();
 }else if (Boton == down){
cc=ab;
delay(250);
lcd.clear(); 
}

if (Boton == ok){
if (cc==ar){
lcd.clear(); 
  lcd.setCursor(in, 0);
  lcd.print("Iniciando"); 
  lcd.setCursor(in, 1);
 carga();
  estado=huertec;
}else if (cc==ab){
lcd.clear(); 
  lcd.setCursor(in, 0);
  lcd.print("Configuracion"); 
  lcd.setCursor(in, 1);
carga();
  estado=config0;
}
cl=0;
c=0; 
cc=1;
}
 
}

 while (estado == huertec){ /////////////////////////////////////////11111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111
botones();
   if (cl==0){
    lcd.clear();
    cl=1;
   }
   
  time0 = millis();
  if (time0 - time1 >= 2000){
    time1=time0;

   
  temperatura = dht.readTemperature();
  humedad = dht.readHumidity();
  humedadT= ((1024 - digitalRead(sensorHumedadT))/10,24);
  sensors.requestTemperatures();
  sensorTemperaturaT = sensors.getTempCByIndex(0);
   if (humedad >= (MhumedadT1)){
     digitalWrite(rele,HIGH);
      
  }else if (humedadT <= (MhumedadT0)){
     digitalWrite(rele,LOW);

  }
lcd.clear();
  if (b<=1){
  
         
         lcd.setCursor(in, 0);
  lcd.print("Temper: ");lcd.setCursor(valor, 0); lcd.print( temperatura );lcd.print("C");
  lcd.setCursor(in, 1);
  lcd.print("Humedad: ");lcd.setCursor(valor, 1); lcd.print( humedad );lcd.print("%");
}else if (b>=2){
   
  lcd.setCursor(in, 0);
  lcd.print("Luz: ");lcd.setCursor(7, 0); lcd.print(Mluz0); lcd.print("h");
  lcd.print(" a "); lcd.print(Mluz1); lcd.print("h");
  lcd.setCursor(in, 1);
  lcd.print("Tierra: ");lcd.setCursor(valor, 1); lcd.print(humedadT); lcd.print("%");
  }
   b+=1;
   if (b>=4){
b=0;
   }
   }

/*
if (time0-time2>=60000){
time2=time0;
if (digitalRead(luz)==0){
digitalWrite(luz,HIGH);
}else if (digitalRead(luz)!=0){
digitalWrite(luz,LOW);
}
}*/
 if (Boton == ok || Boton == left){
  estado=salir;
  lcd.clear();
  delay(300);
 } 
}

while(estado==salir){/////////////////////////////////444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444
  botones();
lcd.setCursor(in,0); lcd.print("Salir");
if (cc==ar){
  lcd.setCursor(11,0); lcd.print(">");
}else if(cc==ab){
  lcd.setCursor(11,1); lcd.print(">");
}

lcd.setCursor(valor,0); lcd.print("No");
lcd.setCursor(valor,1); lcd.print("Si");

if (Boton==up){
cc=ar;
delay(250);
lcd.clear();
 }else if (Boton == down){
cc=ab;
delay(250);
lcd.clear(); 
}else if(Boton==ok){
if (cc==ar){ 
  estado=huertec;
}else if(cc==ab){
estado = inicio;
lcd.clear();
lcd.setCursor(in, 0); lcd.print("Menu");
  lcd.setCursor(in, 1);
carga();
 }
 lcd.clear();
cl=0;
cc=ar;
delay(300);
}
}

while (estado==config0){/////////////////////////////////2222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222
  
   if (cl==0){
    lcd.clear();
    cl=1;
   }
botones();
parametro();
  
if (cc==ab){
  lcd.setCursor(0, 1);
  lcd.print(">");
  lcd.setCursor(in, 0);
  lcd.print(opcion0);
  lcd.setCursor(in, 1);
  lcd.print(opcion1); 
}else if (cc==ar){
  lcd.setCursor(0, 0);
  lcd.print(">");
  lcd.setCursor(in, 0);
  lcd.print(opcion0);
  lcd.setCursor(in, 1);
  lcd.print(opcion1); 
}
   
if (Boton==up){
  if (cc==ab){
cc=ar;
cambio=1;
  }
  if (c>=1){
  if (cambio==0){
  c-=1;
  }
  }
  cambio=0;
delay(250);
lcd.clear();
 }

 if (Boton == down){
   if (cc==ar){
cc=ab;
cambio=1;
  }
if (c<=2){
   if (cambio==0){
c+=1;
  }
}
delay(250);
lcd.clear();
cambio=0;
}

if (Boton == ok){
  if (cc==ab){
    c=c+1;
  }
if (c==4){
estado = inicio;
lcd.clear();
lcd.setCursor(in, 0); lcd.print("Menu");
  lcd.setCursor(in, 1);
carga();
lcd.clear();
c=0; 
cl=0;
cc=ar;
}else{
 
lcd.clear();
lcd.setCursor(in, 0);
if (cc==ar){
  lcd.print(opcion0);
}
if (cc==ab){
  lcd.print(opcion1);
  cc=ar;
}

 lcd.setCursor(1,1);
carga();

estado = config1;
cl=0;
}
}
if (Boton == left){

estado = inicio;
cl=0;
c=0;
lcd.clear();
lcd.setCursor(in,0);lcd.print("Menu");
lcd.setCursor(in,1);
carga();
}
}

  while (estado==config1){    //////////////333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333
botones();

 if (cl==0){
  parametro();
    lcd.clear();
    cl=1;
 }
 
if (cc==ab){
  lcd.setCursor(mmcursor, 1);
  lcd.print(">");
}else if (cc==ar){
  lcd.setCursor(mmcursor, 0);
  lcd.print(">");
}

lcd.setCursor(1, 0);
lcd.print("minima:");
 lcd.setCursor(valor, 0);
 lcd.print(vopcion0);lcd.print(unidad0);
 lcd.setCursor(1, 1);
lcd.print("maxima:");
 lcd.setCursor(valor, 1);
 lcd.print(v2opcion0);lcd.print(unidad0);

switch (mm){  ///////MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM
  case 0:
mmcursor=0;
if (Boton == left){
  estado=config0;
  cl=0;
  cc=ar;
  c=0;
  lcd.clear();
 lcd.setCursor(1,0); lcd.print("Guardando");
 lcd.setCursor(1,1);
carga();
 
}
if (Boton == ok){
  mmcursor=11;
if (cc==ar){ 
  mm=1;
  delay(300);
 }
if (cc==ab){
  mm=2;
  delay(300);
 }
 delay(300);
 lcd.clear();
} 
if (Boton==up){
cc=ar;
delay(250);
lcd.clear();
 }
 if (Boton == down){
cc=ab;
delay(250);
lcd.clear(); 
}
break;

case 1:
if (Boton==left){
mm=0;
cl=0;
mmcursor=0;
delay(300);
lcd.clear();
}
if (Boton==ok){
  delay(300);
mm=0;
cl=0;
mmcursor=0;
switch (c){
case 0:
Mtemperatura0=vopcion0;
break;
case 1:
Mhumedad0=vopcion0;
break;
case 2:
MhumedadT0=vopcion0;
break;
case 3:
Mluz0=vopcion0;
break;
}
}
if (Boton==up){
vopcion0+=1;
delay(200);
lcd.clear();
 }
 if (Boton == down){
vopcion0-=1;
delay(200);
lcd.clear(); 
}
break;
case 2:
if (Boton==left){
mm=0;
cl=0;
mmcursor=0;
delay(300);
lcd.clear();
}
if (Boton==ok){
  delay(300);
mm=0;
mmcursor=0;
lcd.clear();
cl=0;
  switch (c){
case 0:
Mtemperatura1=v2opcion0;
break;
case 1:
Mhumedad1=v2opcion0;
break;
case 2:
MhumedadT1=v2opcion0;
break;
case 3:
Mluz1=v2opcion0;
break;
}
}
if (Boton==up){
v2opcion0+=1;
delay(200);
lcd.clear();
 }
 if (Boton == down){
v2opcion0-=1;
delay(200);
lcd.clear(); 
}
break;
}

  }
  }
  


  /////////////////////VVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVOIDVOIDVVVVVVVVVVVVVVVVVVOIDVVVVVVVVVVVVVVVVVOIDVVVVVVVVVVVVVVVVVVVVVVVVVVv
void botones(){

  Volt= analogRead(EntradaBoton);
  if (Volt == 0){
  Boton = right;
  }else if (Volt > 120 && Volt < 144){
  Boton = up;
  }else if (Volt > 296 && Volt < 320){
  Boton = down;
  }else if (Volt > 468 && Volt < 492){
  Boton = left;
  }else if (Volt > 710 && Volt < 734){
  Boton = ok;
  }else{
  Boton = 0;
  }

}

void parametro(){

switch (c){
case 0:
opcion0="Temper";
vopcion0=(Mtemperatura0);
v2opcion0=(Mtemperatura1);
opcion1="Humedad";
vopcion1=(Mhumedad0);
v2opcion1=(Mhumedad1);
unidad0="c";
unidad1="%";

break;
case 1:
opcion0="Humedad";
vopcion0=(Mhumedad0);
v2opcion0=(Mhumedad1);
opcion1="Tierra";
vopcion1=(MhumedadT0);
v2opcion1=(MhumedadT1);
unidad0="%";
unidad1="%";
break;
case 2:
opcion0="Tierra";
vopcion0=(MhumedadT0);
v2opcion0=(MhumedadT1);
opcion1="Luz";
vopcion1=(Mluz0);
v2opcion1=(Mluz1);
unidad0="%";
unidad1="hs";
break;
case 3:
opcion0="Luz";
vopcion0=(Mluz0);
v2opcion0=(Mluz1);
opcion1="Exit";
vopcion1=(" ");
v2opcion1 = " ";
unidad0="hs";
unidad1=" ";
break;

}
}

void carga(){
  for(int i=0; i<12; i+=1){
  delay(80);
  lcd.print("."); 
 }
}
