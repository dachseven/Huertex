    #include <Wire.h> // libreria para lectura de datos clock
    #include <RTClib.h> // libreria de clock
    #include <DHT.h> // libreria de sensor de humedad y temperatura
    #include <DHT_U.h> // otra libreria de sensor de temperatura y humedad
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
    int huertec=1; // estado de funcionamiento normal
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
    String opcion0 = "off"; 
    String opcion1 = "off";
     // se inicializan las variables de vopcion                
    int vopcion0;
    int vopcion1;
    
    int v2opcion0;
    int v2opcion1;
    
    String unidad0 = "°c"; // unidad de calor
    String unidad1 = "%";// unidad de humedad
    //salidas
   
    int bombaAgua = 1;
    int sensor=2; //sensor dht11  //2
    int rele=3;//rele de riego  //3
    DHT dht(sensor,DHT11);
    int ventilacionPasiva = 10;
    int resistencia=11;
    int resistenciaS = 12;
    int ventilacionForzada = 13;
    
    
    int entradaBoton = A0; //entrada analogica de los botones select, up, down, left, right.
    int sensorHumedadT = A1;//sensor humedad tierra    //a1
    int sensorTemperaturaT = A2;//sensor de temperatura sumergible (tierra) //a2
    int slcClock = A3; //clock
    int sdaClock=A4;    //clock
    int chicharraYLed=0; // led y chicharra de error
    OneWire ourWire(sensorTemperaturaT);
    DallasTemperature sensors(&ourWire);
    
    void setup(){
      //se inician los pines y se indica si son salida o entrada de corriente
    pinMode(bombaCaliente,OUTPUT);
    pinMode(sensor,INPUT);
    pinMode(rele,OUTPUT);
    pinMode(ventilacionPasiva,OUTPUT);
    pinMode(resistencia,OUTPUT)
    pinMode(resistenciaS,OUTPUT);
    pinMode(ventilacionForzada,OUTPUT);
    pinMode(entradaBoton,INPUT);
    pinMode(sensorHumedadT,INPUT);
    pinMode(slcClock,INPUT);
    pinMode(sdaClock,INPUT);
    lcd.begin(16, 2); // se inicializa el lcd con la cantidad de letras maxima 
    dht.begin(); // se inicializa el sensor de temperatura y humedad
    sensors.begin(); // se inicializan sensores
    if (! rtc.begin())    //en caso de falla al iniciar el modulo
    lcd.setCursor(0,1);
    Serial.println("Modulo RTC no encontrado !");   // muestra mensaje de error
    while (1);// bucle infinito que detiene ejecución del programa
    }
    }
    
    void loop(){ 
    botones();
    while (estado==inicio){// estado principal de menu
    botones(); 
      
       if (cl==0){  // si la necesidad de borrar la pantalla esta en 0, se borra y se cambia a 1
        lcd.clear();
        cl=1;
       }
       
    opcion0="HuerteX";  //opcion 1 de funcionamiento comun de huerta
    opcion1="Configuracion"; //configurqacion de parametros
    
     
      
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
      estado=huertec;// el estado se cambia a huertex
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
    
     while (estado == huertec){ //mientras este en el estado huertec:
    botones(); // se inicializan los bototnes
       if (cl==0){// si cl es 0:
        lcd.clear(); // se limpia la pantalla
        cl=1; // se define cl como 1
       }
       
      time0 = millis();// tiempo0 se define como millis()
      if (time0 - time1 >= 2000){ // si tiempo0 es menor a tiempo1
        time1=time0; // tiempo 1 es gual a tiempo0
    
       
      temperatura = dht.readTemperature();// temperatura se define como la temperatura leida por dht11
      humedad = dht.readHumidity(); // humedad se define como la humedad leida por dht
      humedadT= ((1024 - digitalRead(sensorHumedadT))/10,24);// humedadt se define como la humedad leida por el lector de humedad del suelo
      sensors.requestTemperatures();// se pide la temperatura del sensor
      sensorTemperaturaT = sensors.getTempCByIndex(0);
      DateTime fecha =  rtc.now();    // función que devuelve fecha y horario en formato
                                     // DateTime y asigna a variable fecha(horario de verano)
    if ( fecha.hour() == 20 && fecha.minute() == 00 ){           //  a las 20 pm debería encender la luz
      digitalWrite(Fotocelula,HIGH) ;
      Serial.println( "luz on/noche)" );                  //sale luz on en la pantalla de arduino
      else   ( fecha.hour() == 6 && fecha.minute() == 00 ) // a la 6am se corta la luz
      digitalWrite(Fotocelula,LOW) ;
      Serial.println( "luz off/dia" );                 //sale luz off en la pantalla de arduino
    }
       if (humedad >= (MhumedadT1)){// si la humedad es menor o igual a mhumedadt1 :
         digitalWrite(rele,LOW); // se apaga el rele de bomba de riego 
          
      }else if (humedadT <= (MhumedadT0)){  // si la humedad de la tierra es menor a Mhumedad0(la variable de humedad minima)
         digitalWrite(rele,HIGH); // se enciende el rele de riego
         
    
      }
      else if(humedadT>=(pyke)){ // si la humedad  es mayor que la variable pike(humedad de error maxima)
       b=4;
        }else if (humedadT <= azir){ // de lo contrario, si la humedad del suelo es menor que la de la varibale azir(humedad minima de error)
       b=5;
       }
       }
    
    
        
       if (temperatura >= (Mtemperatura1)){ // si la temperatura es mayor a la temperatura maxima:
         digitalWrite(ventilacionPasiva,HIGH); // se enciende la ventilacion pasiva
          
      }else if (temperatura <= (Mtemperatura0)){// de lo contrario si la temperatura es menor a la de la temperatura menor
         digitalWrite(bombaAgua,HIGH); // se enciende la bomba de agua de piso radiante
      }else if(temperatura == Mtemperatura){ // de lo contrario si la temperatura es igual a la temperatura perfecta
        digitalWrite(bombaAgua,LOW); // se apaga la bomba de agua cde piso radiante
        digitalWrite(ventilacionPasiva,LOW); //se apaga la ventilacio pasiva
      }
      if(temperaturaT>= malphite1){ // si la temperatura del suelo es meyor o igual a malphite1(temperatura maxima tierra)
        digitalWrite(bombaAgua,LOW);// se apaga la bomba de agua 
      
      }else if (temperaturaT<= malphite0){
        digitalWrite(bombaAgua,HIGH);
        }else if(temperaturaT<=volibear){
        b=7;
          }else if (temperaturaT>=brand){
          b=6;
            }
            else if(temperatura<=volibear){ // si la temperatura es menor que la de volibear(temperatura fria error)
                 b=8;
          }else if (temperatura>=brand){ de lo contrario si la temperatura es meyor a la de brand(temperatura de error caliente)
         b=9;
            }
       
       
    lcd.clear(); // se limpia la pantalla lcd
     if (b=1){// si la variable b es igual a 1
      
             
      lcd.setCursor(in, 0); // se selecciona el cursor en in,0
      lcd.print("Temper: ");// se imprime la leyenda "temper:"
      lcd.setCursor(valor, 0);// se selecciona el cursor en valor,0
      lcd.print( temperatura ); // se imprime la temperatura en el lcd
      lcd.print("C"); // se imprime el simbolo c de grados centigrados
      lcd.setCursor(in, 1);// se selecciona el cursor en in,0
      lcd.print("Humedad: "); // se imprime la leyenda "humedad"
      lcd.setCursor(valor, 1);// se selecciona el cursor en valor,1
      lcd.print( humedad );// se imprime la humedad  en el lcd
      lcd.print("%");// se imprime el simpolo de porcentaje de humedad
      delay(5000);
      b+=;
    }else if (b=2){ // si la variable b es igual a 2
       
      lcd.setCursor(in, 0);// se selecciona el cursor en in,0
      lcd.print("Tierra: "); // se imprime la leyenda "tierra: "
      lcd.setCursor(valor, 0); // se selecciona el cursor en valor,0
      lcd.print(humedadT);// se imprime la humedad del suelo
      lcd.print("%");// se imprime el simbolo de porcentaje de humedad1
      delay(5000);// muestra esta opcion durante 5 segundos
      b-=;//vueve a mostrar la opcion anterior
      }
       if (b=4){ // si la variable b es igual a 4
         lcd.clear(); // se limpia el lcd
        lcd.setCursor(0,0);// se selecciona el cursor en 0,0
        lcd.print("humedad"); // se imprime la palabra "humedad"
            lcd.setCursor(0,0);// se selecciona el cursor en 0,1
        lcd.print("excesiva"); // se imprime la palabra "excesiva"
        analogWrite(chicharraYLed,HIGH); // se enciende la chicharra y el led de error
        delay(tiempoError); // se esperan 200ms
         analogWrite(chicharraYLed,LOW); // se apaga la chicharra y el led de error
        lcd.clear();
       }
       else if(b=5){ // si la variable b es igual a 5
                     lcd.clear(); // se limpia el lcd
        lcd.print("falta de humedad"); // se imprime la leyenda " falta de humedad "
            analogWrite(chicharraYLed,HIGH); // se enciende el led y la chicharra de error
        delay(tiempoError);// se esperan 200 ms
         analogWrite(chicharraYLed,LOW); // se apagan el led y la chicharra de error
        lcd.clear();
        }
        else if(b=6){ // si la variable b es igual a 6
          lcd.clear();// se limpia el lcd
        lcd.setCursor(0,0);// se selecciona el cursor en 0,0
        lcd.print("suelo"); // se imprime la leyenda "suelo"
        lcd.setCursor(0,1);// se selecciona el cursor en 0,1
         lcd.print("caliente");// se imprime la leyenda "caliente"
            analogWrite(chicharraYLed,HIGH);// se enciende la chicharra
        delay(tiempoError);// se esperan 200ms
         analogWrite(chicharraYLed,LOW); // se apaga la chicharra
         lcd.clear();
          }
       else if(b=7){// si la variable b es igual a 7
                   lcd.clear();// se limpia la pantalla lcd
        lcd.setCursor(0,0);// se selecciona el cursor en 0,0 
        lcd.print("suelo");// se imprime la leyenda "suelo"
        lcd.setCursor(0,1);// se selecciona el cursor en 0,1
         lcd.print("frio");// se imprime la leyenda "frio"
            analogWrite(chicharraYLed,HIGH);// se enciende la chicharra y led de error
        delay(tiempoError);// se esperan 200ms
         analogWrite(chicharraYLed,LOW);// se apaga la chicharra y led
          lcd.clear();
        }
       else if(b=8){// si la variable b es igual a 8
          lcd.clear(); // se limpia el lcd
        lcd.setCursor(0,0); // se selleciona el cursor en 0,0
        lcd.print("equipo");// se imprime al leyenda "equipo"
        lcd.setCursor(0,1); //se selecciona el cursor en 0,1
         lcd.print("frio"); // se imprime la leyenda "frio"
            analogWrite(chicharraYLed,HIGH); // se enciende la chicharra y el led
        delay(tiempoError); // se esperan 200ms
         analogWrite(chicharraYLed,LOW); // se apaga la chicharra y el led de error
          lcd.clear();
        }
       else if(b=9){// si la variable b es igual a 9
         lcd.clear(); // se limpia el sensor
        lcd.setCursor(0,0);// se selecciona el cursoen en 0,0
        lcd.print("equipo"); // se imprime la leyenda "equipo"
        lcd.setCursor(0,1);// se selecciona el cursor en 0,1
         lcd.print("caliente"); // se imprime la leyenda "caliente"
            analogWrite(chicharraYLed,HIGH); // se enciende la chicharra y el led de error
        delay(tiempoError); // se esperan 200ms
         analogWrite(chicharraYLed,LOW); //se apagan el led y la chicharra de error
          lcd.clear();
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
      estado=huertec;// se cambia a estado de trabajo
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
    if (Boton == left){ si se presiona izquierda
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
    
      }
      }
    void botones(){
     // se definen la entradas de diferentes voltajes para cada boton
      Volt= analogRead(EntradaBoton); // se define volt como la medida de la entrada de voltaje de los botones
      if (Volt == 0){// si volt es 0
      Boton = right;// esto significa que se toco el boton derecha
      }else if (Volt > 120 && Volt < 144){// si volt varia entre 120 y 144 
      Boton = up;//significa que se presiono el boton arriba
      }else if (Volt > 296 && Volt < 320){// si volt varia entre 296 y 320 
      Boton = down;// significa que se presiono el boton abajo
      }else if (Volt > 468 && Volt < 492){// si volt varia entre 468 y 492
      Boton = left;// significa que se preciono el boton izquierda
      }else if (Volt > 710 && Volt < 734){// si volt varia entre 710 y 734
      Boton = ok;// esto significa que se presiono boton ok
      }else{// de lo contrario 
      Boton = 0;// no se presiono ningun boton
      }
    
    }
     // en este void se definen parametros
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
    
    void carga(){// se define la funcion carga
      for(int i=0; i<12; i+=1){
      delay(80);
      lcd.print("."); 
     }
    }
