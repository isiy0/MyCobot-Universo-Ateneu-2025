#include <MyCobotBasic.h>

MyCobotBasic myCobot;
Angles angles = {0, 0, 0, 0, 0, 0};

// Definição das poses da Dança (Pode ajustar os valores se quiser)
// Ordem: {J1(Base), J2, J3, J4, J5, J6(Ponta)}
Angles danca_lado_esq = {-30, 10, -10, 10, 0, 45}; 
Angles danca_lado_dir = { 30, 10, -10, 10, 0, -45};
Angles danca_agacha   = {  0, 30, -50, 40, 0, 0};

Angles pose_preparacao = {90, -90, 0, -90, 0, 0};
Angles pose_biceps     = {90, -10, 130, -90, -50, 0};


void setup()
{
    Serial.begin(9600);
    myCobot.setup(); 
    delay(100);
    myCobot.powerOn();
    delay(100);
    
    // Move para zero ao iniciar para garantir posição conhecida
    myCobot.writeAngles(angles, 50);
    delay(2000);
}

void loop()
{
    // --- MOVIMENTO 1: J2 (Ombro) ---
    Serial.println("Movimento 1: Ombro sobe");
    // Nota: (Joint)1 é o segundo motor (Ombro). A base é (Joint)0.
    myCobot.writeAngle((Joint)1, 100, 30); 
    delay(3000); // AUMENTADO: Tempo suficiente para chegar lá
    
    myCobot.writeAngles(angles, 50); // Volta pra zero
    delay(3000); 

    // --- MOVIMENTO 2: Tchau com J6 (Ponta) ---
    Serial.println("Movimento 2: Tchauzinho");
    
    // Loop para dar tchau 3 vezes
    for(int i = 0; i < 5; i++) {
        myCobot.writeAngle((Joint)5, 50, 80);  // Direita
        delay(400); 
        myCobot.writeAngle((Joint)5, -50, 80); // Esquerda
        delay(400);
    }
    
    myCobot.writeAngles(angles, 50); // Centraliza
    delay(2000);

    // --- MOVIMENTO 3: A DANÇA ---
    Serial.println("Movimento 3: Dancando!");
    
    // Passo 1: Balança para um lado
    myCobot.writeAngles(danca_lado_esq, 80); 
    delay(1500);
    
    // Passo 2: Balança para o outro
    myCobot.writeAngles(danca_lado_dir, 80);
    delay(1500);
    
    // Passo 3: Repete balanço mais rápido
    myCobot.writeAngles(danca_lado_esq, 90); 
    delay(1000);
    myCobot.writeAngles(danca_lado_dir, 90);
    delay(1000);
    
    // Passo 4: "Agacha" (finalização dramática)
    myCobot.writeAngles(danca_agacha, 60);
    delay(2000);
    Serial.println("   Agachamento dramatico...");
    myCobot.writeAngles(danca_agacha, 50);
    delay(2500);

    // -------------------------------------------------
    // MOVIMENTO 4: O BÍCEPS (Finalização)
    // -------------------------------------------------
    Serial.println("4. Preparando para o Biceps...");
    
    // Prepara
    myCobot.writeAngles(pose_preparacao, 40);
    delay(3500);

    Serial.println("   MONSTRO SAINDO DA JAULA!");
    // Contrai
    myCobot.writeAngles(pose_biceps, 20); // Velocidade lenta para dar efeito de força
    delay(4000); // Fica exibindo o muqui por 4 segundos

    // Volta para a posição de descanso
    Serial.println("Fim do show. Voltando para Zero...");
    myCobot.writeAngles(angles, 50); 
    delay(5000); // Pausa longa antes de recomeçar tudo


}
