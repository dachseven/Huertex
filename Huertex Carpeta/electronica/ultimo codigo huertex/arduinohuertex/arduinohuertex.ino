
#include <Adafruit_Sensor.h>

#include <DallasTemperature.h>

#include <DHT.h>// libreria de sensor de humedad y temperatura
#include <DHT_U.h>// libreria de sensor de humedad y temperatura

    #include <Wire.h> // libreria para lectura de datos clock
    #include <RTClib.h> // libreria de clock
    #include <LiquidCrystal.h> // libreria para lcd
    #include <OneWire.h> // libreria para lectura de datos de sensor de calor
    #include <DallasTemperature.h> // libreria para sensor de calor
    LiquidCrystal lcd(8,9,4,5,6,7);  //se definen los puertos de lcd

    int Volt=0; //variable usada para almacenar el valor del voltaje que nos devuelve la entrada analogica A0
    int Boton; //nos dira el estado de la entrada analogica, es decir, el boton que esta siendo apretado.
    
    RTC_DS3231 rtc;         //crea objeto del tipo RTC_DS3231
    bool alarma = true;    //variable de control verdadero
    
    unsigned long time0; //variables para la funcion times()
    unsigned long time1 = 0;
    
    // variables para el valor de lectura de los sensores
    int temperatura = 0;
    int temperaturaL=0;
    int humedad = 0; 
    int humedadT = 0;
    int luz = 0;
   
    // variables para la configuracion de los sensores
    
    int Mluz0 = 8; // variable luz minima
    int Mluz1 = 16; // variable luz maxima
    int MhumedadT0 = 40;// variable humedad minima suelo
    int MhumedadT1 = 50;// variable humedad maxima suelo
    int Mhumedad0 = 20;// variable humedad minima ambiente
    int Mhumedad1 = 35;// variable humedad maxima ambiente
    int Mtemperatura = 28;// variable temperatura perfecta
    int Mtemperatura0 = 26;// variable temperatura minima
    int Mtemperatura1 = 30;// variable temperatura maxima
    int MaximaLosa = 30 ;

    int DragonInfernal = 37; // variable de maxima temperatura de loza radiante
    int brand = 33;// variable temperatura maxima error
    int volibear = 23;// variable temperatura minima error
    int nautilus = (MhumedadT1*1.2); // variable humedad maxima suelo error
    int pyke = (Mhumedad1*1.2);// variable humedad maxima ambiente
    int amumu = (Mhumedad0*0.8);// variable humedad minima ambiente
    int azir = (MhumedadT0*0.8);// variable humedad minima suelo
      
      //definicion de botones
      int ok = 10; // numero de pin de boton ok
      int up = 11;// numero de pin de boton arriba
      int down = 12;// numero de pin de boton abajo
      int left = 13;// numero de pin de boton izquierda
      int right = 14;// numero de pin de boton derecha
      
    // se definen los numero de los casos
    int estado = 0; //estado predefinido
    int inicio=0; //estado de inicio
    int huertex=1; // estado de funcionamiento normal
    int config0=2;// estado de configuracion
    int config1=3; // estado de configuracion 2
    int salir=4;// estado salir
    
    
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
    int opcion0 = "off"; 
    int opcion1 = "off";
     // se inicializan las variables de vopcion                
    int vopcion0;
    int vopcion1;
    
    int v2opcion0;
    int v2opcion1;
    
    int unidad0 = "°c"; // unidad de calor
    int unidad1 = "%";// unidad de humedad
    //salidas

    int luzVioleta=0;
    int losaRadiante = 1;
    int sensor=2; //sensor dht11  //2
    int rele=3;//rele de riego  //3
    DHT dht(sensor,DHT11);
    int ventilacionPasiva = 10;
    int fotocelula = 13;
    int resistenciaS = 12;
    int ventilacionForzada = 11;
    int entradaBoton = A0; //entrada analogica de los botones select, up, down, left, right.
    int sensorHumedadT = A1;//sensor humedad tierra    //a1
    int chicharraYLed = A2; // led y chicharra de error
    int slcClock = A3; //clock
    int sdaClock = A4;    //clock
    int Termostato = A5;//corta la temperatura cuando la loza llega a su temperatura maxima
    
OneWire oneWire(sensortemperaturaL);
DallasTemperature sensors(&oneWire);
void setup(){
      //se inician los pines y se indica si son salida o entrada de corriente
    pinMode(losaRadiante,OUTPUT); // la bomba caliente es salida
    pinMode(sensor,INPUT);// entrada
    pinMode(rele,OUTPUT);//salida
    pinMode(ventilacionPasiva,OUTPUT);//salida
    pinMode(fotocelula,INPUT);//entrada
    pinMode(temperaturaL,INPUT);//entrada
    pinMode(resistenciaS,OUTPUT);//salida
    pinMode(ventilacionForzada,OUTPUT);//salida
    pinMode(entradaBoton,INPUT);//entrada
    pinMode(sensorHumedadT,INPUT);//entrada
    pinMode(slcClock,INPUT);//entrada
    pinMode(sdaClock,INPUT);//entrada
    lcd.begin(16, 2); // se inicializa el lcd con la cantidad de letras maxima 
    dht.begin(); // se inicializa el sensor de temperatura y humedad
     sensors.begin();
}
void botones(){// se define la funcion botones
// se le indica un voltaje a cada boton
//se varia el voltaje en la electronica mediante resistencias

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

void parametro(){// se definen los apremetros a utilizar en cada config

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

void carga(){// es una pequeña pantalla de carga que nos deja pasar un rato 
             // desde que tocamos el boton, para soltarlo
  for(int i=0; i<12; i+=1){
  delay(80);
  lcd.print("."); 
 }
}


void loop(){ ///////////////0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000
 sensors.requestTemperatures(); 
botones();
while (estado==inicio){////////////////////////0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000
botones(); 
 
   if (cl==0){
    lcd.clear();
    cl=1;
   }
   
opcion0="HuerteX";
opcion1="Configuracion";

 
  
      
    if (cc==ab){   //si se toca el boton de abajo se hace:
      lcd.setCursor(0, 1); //se selecciona el cursor en 0,1
      lcd.print(">");  // se escribe una flecha
      lcd.setCursor(in, 0); //se selecciona el cursor in,0
      lcd.print(opcion0); // se imprime la opcion 0
      lcd.setCursor(in, 1); // se selecciona el el cursor en in, 1
      lcd.print(opcion1); //se imprime la opcion 1
    }else if (cc==ar){ // si se selecciona el boton arriba:
      lcd.setCursor(0, 0); //se selecciona el cursor en 0,0
      lcd.print(">"); // se imprime la flecha indicadora
      lcd.setCursor(in, 0); // se selecciona el cursor en in,0
      lcd.print(opcion0); //se imprime la opcion 0
      lcd.setCursor(in, 1); // se selecciona el cursor en in,1
      lcd.print(opcion1);  // se imprime la opcion1
    }
   
    if (Boton==up){ // si se toca el boton arriba:
    cc=ar; //la variable cc se cambia por :ar
    delay(250); //delay de 205 milisegundos
    lcd.clear(); // se borra la pantalla
     }else if (Boton == down){ // sino, si se toca el boton abajo
    cc=ab;// se cambia la variable cc por an 
    delay(250); //espera de 250ms
    lcd.clear(); // se limpia la pantalla
    }

    if (Boton == ok){ // si se toca el boton de ok :
    if (cc==ar){// si el ultimo boton pulsado fue hacia arriba:
    lcd.clear();  // se limpia el la pantalla
      lcd.setCursor(in, 0); // se selecciona el cursor en in, 0
      lcd.print("Iniciando");  // se imprime la leyenda "iniciando"
      lcd.setCursor(in, 1); // se selecciona el cursor en in, 1
     carga(); // se define carga
      estado=huertex;// el estado se cambia a huertex
    }else if (cc==ab){// si el ultimo movimiento fue hacia abajo:
    lcd.clear(); // se limpia la pantalla
      lcd.setCursor(in, 0); // se selecciona elcursor en in,0
      lcd.print("Configuracion");  // se imprime la leyenda, configuacion
      lcd.setCursor(in, 1); // se selecciona el cursor en in,1
    carga(); // se inicia carga
      estado=config0; // se pasa el estado a config
    }
    cl=0;// la necesidad de limpiar la pantalla se pone en on
    c=0;  // C se define como 0
    cc=1; // cc se define como 1
    }
 
}

 while (estado == huertex){// estado huertex es el estado de funcionamiento normal
botones();// se llama a la  funcion botones
   if (cl==0){// si cl es 00
    lcd.clear();// se limpia la pantalla
    cl=1;// se indica que se limpio la pantalla
   }
   
  time0 = millis();
  if (time0 - time1 >= 2000){
    time1=time0;
  }
   
  temperatura = dht.readTemperature();// se le pone el valor a la variable temperatura
  humedad = dht.readHumidity();// se le pone el valor a la variable humedad
  humedadT= ((1024 - digitalRead(sensorHumedadT))/10,24);// se le pone el  valor a la variable humedadT(humedad de tierra)
  sensors.requestTemperatures();
  sensortemperaturaL = sensors.getTempCByIndex(0);

 // condicionales de humedad de tierra
       if (humedadT <= (MhumedadT0)){  // si la humedad de la tierra es menor a Mhumedad0(la variable de humedad minima)
         digitalWrite(ventilacionPasiva,HIGH); // se enciende el rele de riego
         
    
      }
      else if(humedadT>=(pyke)){ // si la humedad  es mayor que la variable pike(humedad de error maxima)
            lcd.clear(); // se limpia el lcd
        lcd.setCursor(0,0);// se selecciona el cursor en 0,0
        lcd.print("humedad"); // se imprime la palabra "humedad"
            lcd.setCursor(0,0);// se selecciona el cursor en 0,1
        lcd.print("excesiva"); // se imprime la palabra "excesiva"
        analogWrite(chicharraYLed,HIGH); // se enciende la chicharra y el led de error
        delay(200); // se esperan 200ms
         analogWrite(chicharraYLed,LOW); // se apaga la chicharra y el led de error
        lcd.clear();
        }else if (humedadT <= azir){ // de lo contrario, si la humedad del suelo es menor que la de la varibale azir(humedad minima de error)
      lcd.clear(); // se limpia el lcd
        lcd.print("falta de humedad"); // se imprime la leyenda " falta de humedad "
            analogWrite(chicharraYLed,HIGH); // se enciende el led y la chicharra de error
        delay(200);// se esperan 200 ms
         analogWrite(chicharraYLed,LOW); // se apagan el led y la chicharra de error
        lcd.clear();
       }
       
    
    
        // condicionales de temperatura ambiente
       if (temperatura >= (Mtemperatura1)){ // si la temperatura es mayor a la temperatura maxima:
         digitalWrite(ventilacionForzada,HIGH); // se enciende la ventilacion pasiva
          
      }else if (temperatura <= (Mtemperatura0)){// de lo contrario si la temperatura es menor a la de la temperatura menor
         digitalWrite(losaRadiante,HIGH); // se enciende la bomba de agua de piso radiante
      }else if(temperatura == Mtemperatura){ // de lo contrario si la temperatura es igual a la temperatura perfecta
        digitalWrite(losaRadiante,LOW); // se apaga la bomba de agua cde piso radiante
        digitalWrite(ventilacionForzada,LOW); //se apaga la ventilacio pasiva
      }
            else if(temperatura<=volibear){ // si la temperatura es menor que la de volibear(temperatura fria error)
                     lcd.clear(); // se limpia el lcd
        lcd.setCursor(0,0); // se selleciona el cursor en 0,0
        lcd.print("equipo");// se imprime al leyenda "equipo"
        lcd.setCursor(0,1); //se selecciona el cursor en 0,1
         lcd.print("frio"); // se imprime la leyenda "frio"
            analogWrite(chicharraYLed,HIGH); // se enciende la chicharra y el led
        delay(200); // se esperan 200ms
         analogWrite(chicharraYLed,LOW); // se apaga la chicharra y el led de error
          lcd.clear();
          }else if (temperatura>=brand){ //de lo contrario si la temperatura es meyor a la de brand(temperatura de error caliente)
                  lcd.clear(); // se limpia el sensor
        lcd.setCursor(0,0);// se selecciona el cursoen en 0,0
        lcd.print("equipo"); // se imprime la leyenda "equipo"
        lcd.setCursor(0,1);// se selecciona el cursor en 0,1
         lcd.print("caliente"); // se imprime la leyenda "caliente"
            analogWrite(chicharraYLed,HIGH); // se enciende la chicharra y el led de error
        delay(200); // se esperan 200ms
         analogWrite(chicharraYLed,LOW); //se apagan el led y la chicharra de error
          lcd.clear();
            }

// condicionales de temperatura de loza
       if (temperaturaL>=DragonInfernal){
                   lcd.clear();// se limpia el lcd
        lcd.setCursor(0,0);// se selecciona el cursor en 0,0
        lcd.print("loza"); // se imprime la leyenda "suelo"
        lcd.setCursor(0,1);// se selecciona el cursor en 0,1
         lcd.print("caliente");// se imprime la leyenda "caliente"
            analogWrite(chicharraYLed,HIGH);// se enciende la chicharra
        delay(200);// se esperan 200ms
         analogWrite(chicharraYLed,LOW); // se apaga la chicharra
         lcd.clear();
            }
            else if (temperaturaL>=MaximaLosa){
              digitalWrite(Termostato,LOW);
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
     if (Boton == ok || Boton == left){ // si se toca el boton de ok o el de izquierda
      estado=salir;// se selecciona el estado salir
      lcd.clear();// se limpia el lcd
      delay(300);// se esperan 300ms
     } 


    while(estado==salir){//si el estado es salir
      botones();// se llama a la funcion botones
    lcd.setCursor(in,0);// se selecciona el cursor en in,0
    lcd.print("Salir");// se imprime la leyenda "salir"
    if (cc==ar){// si se toco el boton ar
    lcd.setCursor(11,0);// se selecciona el cursor en 11,0
    lcd.print(">");// se imprime la flecha >
    }else if(cc==ab){// si el boton que se toco fue abajo
      lcd.setCursor(11,1);// se selecciona el cursor en 11,1
      lcd.print(">");// se imprime la flecha >
    }
    
    lcd.setCursor(valor,0);// se selecciona el cursor en valor,0
    lcd.print("No");// se imprime la leyenda "No"
    lcd.setCursor(valor,1);// se selecciona el cursor en valor,1
    lcd.print("Si");// se imprime la leyenda "si"
    
    if (Boton==up){// si se oprime el boton arriba
    cc=ar;// se le indica que se toco el boton arriba al arduino
    delay(250);// se esperan 250ms
    lcd.clear();// se limpia la pantalla lcd
     }else if (Boton == down){//se lo contrario si se toca el boton abajo
    cc=ab;// se le indica que se toco el boton abajo al arduino
    delay(250);// se esperan 250ms
    lcd.clear(); // se limpia el lcd
    }else if(Boton==ok){// de lo contrario si se oprime el boton ok 
    if (cc==ar){ // si el ultimo boton que se toco fue el de arriba
      estado=huertex;// se cambia a estado de trabajo
    }else if(cc==ab){// si el ultimo boton que se toco fue el de abajo
    estado = inicio;// se cambia al estado de  menu de inicio
    lcd.clear();// se limpia el lcd
    lcd.setCursor(in, 0);// se selecciona el cursor en in,0
    lcd.print("Menu");// se imprime la leyenda "menu"
      lcd.setCursor(in, 1);// se selecciona el cursor en in,1
    carga();// se llama a la funcion carga
     }
     lcd.clear();// se limpia el lcd
    cl=0;// se indica la existencia de la necesidad de limpiar el lcd
    cc=ar;// se indica que el ultimo boton que se toco fue el de arriba
    delay(300);// se esperan 300ms
    }
    }

    while (estado==config0){// mientras el estado sea el de configuracion0
      
       if (cl==0){// si existe la necesidad de limpiar el lcd
        lcd.clear();// se limpia el lcd
        cl=1;// se indica que se limpio el lcd
       }
    botones();// se llama a la funcion botones
    parametro();// se llama a la funcion parametros
      
    if (cc==ab){// si el ultimo boton que se toco fue el de bajar
      lcd.setCursor(0, 1);// se selecciona el cursor en 0,1
      lcd.print(">");// se imprime la flecha >
      lcd.setCursor(in, 0);// se selecciona el cursor en in,0
      lcd.print(opcion0);// se imprime la opcion0
      lcd.setCursor(in, 1);// se selecciona el cursor en in,1
      lcd.print(opcion1); // se imprime la opcion1
    }else if (cc==ar){// de lo contrario si el ultimo boton que se toco fue el de arriba
      lcd.setCursor(0, 0);// se selecciona el cursor en 0,0
      lcd.print(">");// se imprime la flecha >
      lcd.setCursor(in, 0);// se selecciona el cursor en in,0
      lcd.print(opcion0);// se imprime la opcion 0
      lcd.setCursor(in, 1);// se selecciona el cursor en in,1
      lcd.print(opcion1); // se imprime la opcion 1
    }
       
    if (Boton==up){// si se presiona el boton arriba
      if (cc==ab){// si el ultimo boton que se toco fue abajo
    cc=ar;// se cambia el ultimo boton presionado a arriba
    cambio=1;// se indica el cambio
      }
      if (c>=1){// si la variable c es meyor o igual a 1
      if (cambio==0){// si no hubo cambio
      c-=1;// se le resta 1 a la variable c
      }
      }
      cambio=0;// se indica que no hay cambio
    delay(250);// se esperan 250ms
    lcd.clear();// se limpia el lcd
     }
    
     if (Boton == down){// si se toca el boton de abajo
       if (cc==ar){// si el ultimo boton presionado fue arriba
    cc=ab;// se indica que se ahora se presiono el boton de abajo
    cambio=1;// se indica que hubo un cambio
      }
    if (c<=2){// si c es menor o igual a 2
       if (cambio==0){// si no hubo un cambio
    c+=1;// se suma 1 a la variable c
      }
    }
    delay(250);// se esperan 250ms
    lcd.clear();// se limpia el lcd
    cambio=0;// se indica que cambio es 0
    }
    
    if (Boton == ok){// si el boton presionado es ok
      if (cc==ab){// si el ultimo boton que se presiono fue el de abajo
        c=c+1;// se suma 1 a la variable c
      }
    if (c==4){// si c es igual a 4
    estado = inicio;//se indica el estado de inicio
    lcd.clear();// se limpia el lcd
    lcd.setCursor(in, 0);// se selecciona el cursor en in,0
    lcd.print("Menu");// se imprime la leyenda "menu"
      lcd.setCursor(in, 1);// se selecciona el cursor en in,1
    carga();// se llama a la funcion carga
    lcd.clear();// se limpia el lcd
    c=0; // se reinicia la variable c
    cl=0;// se indica que hace falta una limpieza de lcd
    cc=ar;// se indica que el ultimo botonq ue se toco fue arriba
    }else{// de lo contrario
     
    lcd.clear();// se limpia la pantalla lcd
    lcd.setCursor(in, 0);// se selecciona el cursor en in,1
    if (cc==ar){// si el ultimo boton que se presiono fue arriba
      lcd.print(opcion0);// se imprime la opcion0
    }
    if (cc==ab){//si el ultimo boton que se toco fue abajo
      lcd.print(opcion1);// se imprime la opcion1
      cc=ar;// se indica que el ultimo botonq que se toco fue arriba
    }
    
     lcd.setCursor(1,1);// se seleccioan el cursor en 1,1
    carga();//se llama a la funcion carga
    
    estado = config1;// se indica el estado de configuracion1
    cl=0;// se indica una falta de limpieza de lcd
    }
    }
    if (Boton == left){// si el boton que se presiona es izquierda
    
    estado = inicio;// se indica el estado de menu de inicio
    cl=0;// se indica la falta de limpieza de lcd
    c=0;// se reinicia la varibale c
    lcd.clear();// se limpia el lcd
    lcd.setCursor(in,0);// se selecciona el cursor en in,0
    lcd.print("Menu");//se imprime la leyenda "menu"
    lcd.setCursor(in,1);// se selecciona el cursor en in,1
    carga();// se llama a la funcion carga
    }
    }

 while (estado==config1){// mientras se este en el menu de configuracion
    botones();// se llama la funcion botones
    
     if (cl==0){//si se necesita limpieza
      parametro();// se llama a la funcion parametrps
        lcd.clear();// se limpia el lcd
        cl=1;// se indica que la pantalla fue limpiada
     }
     
    if (cc==ab){ // si se presiona el boton de abajo
      lcd.setCursor(mmcursor, 1);// se selecciona el cursor en mmcursor,1
      lcd.print(">");// se imprime la flecha >
    }else if (cc==ar){// de lo contrario si se presiono el boton de arriba
      lcd.setCursor(mmcursor, 0);// se selecciona el cursor en mmcursor,0
      lcd.print(">");// se imprime la flecha >
    }
    
    lcd.setCursor(1, 0);// se selecciona el cursor en 1,0
    lcd.print("minima:"); // se imprime la layenda "minima"
     lcd.setCursor(valor, 0);// se selecciona el cursor en valor,0
     lcd.print(vopcion0);// se imprime la opcion 0
     lcd.print(unidad0);// se imprime la unidad
     lcd.setCursor(1, 1);// se selecciona el cursor en 1,1
    lcd.print("maxima:");// se imprime la leyenda "maxima"
     lcd.setCursor(valor, 1);// se selecciona el cursor en valor,1
     lcd.print(v2opcion0);// se imprime la v2opcion0
     lcd.print(unidad0); // se imprime la unidad0
    
    switch (mm){  //Menu
      case 0:
    mmcursor=0;
    if (Boton == left){ //si se presiona izquierda
      estado=config0;// se cambia el estado a configuracion0
      cl=0;// se indica la necesidad de limpieza de lcd
      cc=ar;// se indica que el ultimo boton que se toco fue arriba
      c=0;// se reinicia la variable c
      lcd.clear();// se limpia el lcd
     lcd.setCursor(1,0);// se selecciona el cursor en 1,0
     lcd.print("Guardando"); // pantalla de carga
     lcd.setCursor(1,1);// se selecciona el cursor en 1,1
    carga();// se llama a la funcion carga
     
    }
    if (Boton == ok){// si se preciona el boton ok
      mmcursor=11;// se define mmcursor como 11
    if (cc==ar){ // si el ultimomovimiento fue arriba
      mm=1;// se define mm como 1
      delay(300);// se esperan 300ms
     }
    if (cc==ab){ // si se presiona abajo
      mm=2;// se define mm como 2
      delay(300);// se esperan 300ms
     }
     delay(300);// se esperan 300ms
     lcd.clear();// se limpia el lcd
    } 
    if (Boton==up){ // si se presiona arriba
    cc=ar;// se indica que el ultimo boton presionado fue arriba
    delay(250);// se esperan 250ms
    lcd.clear();// se limpia el lcd
     }
     if (Boton == down){ // si se toca el boton abajo
    cc=ab;// se indica que el ultimo boton que se presiono fue el de abajo
    delay(250);// se esperan 250ms
    lcd.clear(); // se limpiaa el lcd
    }
    break;
    
    case 1: // en el caso 1
    if (Boton==left){ // si se toca el botn izquierda
    mm=0;// se define mm como 0
    cl=0;// se indica la falta de limpieza de lcd
    mmcursor=0;// se indica que la posicion del cursor va a estar a la izquierda
    delay(300);// se esperan 300ms
    lcd.clear();// se limpia el lcd
    }
    if (Boton==ok){ // si se preciona el boton ok
      delay(300);// se esperan 300ms
    mm=0;//se define mm como 0
    cl=0;// se indica la falta de limpieza del lcd
    mmcursor=0;// se indica que el cursor estara a la izquierda
    switch (c){ // diferentes variables a cambiar
    case 0:// en caso 0
    Mtemperatura0=vopcion0; //temperatura
    break;
    case 1:// en el caso 1
    Mhumedad0=vopcion0; // humedad
    break;
    case 2:// en el caso 2
    MhumedadT0=vopcion0; // humedAD suelo
    break;
    case 3:// en el caso 3
    Mluz0=vopcion0; // luz
    break;
    }
    }
    if (Boton==up){ // si se preciona el boton arriba
    vopcion0+=1; // se le suma uno a la variable
    delay(200);// se esperan 200ms
    lcd.clear();// se limpia el lcd
     }
     if (Boton == down){ // si se preciona el boton abajo
    vopcion0-=1; // se le resta  1 a la variable
    delay(200);// espera de 200ms
    lcd.clear(); // se limpia el lcd
    }
    break;
    case 2:// en el caso 2
    if (Boton==left){ // si se preciona el boton izquierda
    mm=0;// se define a mm como 0
    cl=0;// se indica la falta de limpieza de lcd
    mmcursor=0;// se indica el cursor a la izquierda
    delay(300);//se esperan 300ms
    lcd.clear();//se limpia e lcd
    }
    if (Boton==ok){ // si se preciona el boton ok:
      delay(300);// se esperan 300ms
    mm=0;// se define mm como 0
    mmcursor=0;// se selecciona el cursor a la ixquierda
    lcd.clear();// se limpia el lcd
    cl=0;// se indica la falta de limpieza de lcd
      switch (c){// se definen los casos
    case 0: // en el caso 0
    Mtemperatura1=v2opcion0; //la tmeperatura1 es igual a la variable v2opcion0
    break;
    case 1:// en el caso 1
    Mhumedad1=v2opcion0; // la humedad1 es igual a la v2 opcion0
    break; 
    case 2:// en el caso 2
    MhumedadT1=v2opcion0;// la MhumedadT1 es igual a la variable v2opcion0
    break;
    case 3: // caso 3
    Mluz1=v2opcion0;// la Mluz es igual a v2opcion0
    break;
    }
    }
    if (Boton==up){ // si se preciona el boton arriba
    v2opcion0+=1; //suma uno a la variable
    delay(200);  //delay
    lcd.clear(); //limpia el lcd
     }  // si se preciona el boton abajo:
     if (Boton == down){ // si se presiona el boton de abajo
    v2opcion0-=1;// se le resta uno a la variable
    delay(200);// se esperan 200ms
    lcd.clear(); // se limpia el lcd
    }
    break;
    }
    
      }}
      
    


  /////////////////////VVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVOIDVOIDVVVVVVVVVVVVVVVVVVOIDVVVVVVVVVVVVVVVVVOIDVVVVVVVVVVVVVVVVVVVVVVVVVVv

