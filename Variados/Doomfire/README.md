# Doomfire

O objetivo desse projeto foi explorar a possibilidade de criar aplicações com interfaces gráficas usando a biblioteca ***SDL 3***, seguindo o tutorial do vídeo [pixels em C](https://www.youtube.com/watch?v=wDWKUvTKCaw&list=WL&index=4&t=5425s). A lógica referente à simulação do fogo foi desenvolvida por conta própria.

## OBS: 
Commit 5bda83cdb4b4220202bede3f9ac98d01313b91f1 apresenta uma logica de propagação de temperatura que mais se aproxima do desejado, provavelmente basta adicionar lógica de "vento" e mais cores à paleta para atingir o resultado desejado.
<img width="800" height="499" alt="fogo_caotico-ezgif com-video-to-gif-converter" src="https://github.com/user-attachments/assets/0a6f1185-773a-4e49-ae48-195123811141" />

Commit 492c58a27d8e95936012521485b9cd5233c276f9 utiliza lógica de maior temperatura dentre os 3 píxeis disponíveis abaixo do simulado, atingindo formas mais triangulares e menos caóticas.
<img width="800" height="499" alt="fogo_triangular-ezgif com-video-to-gif-converter" src="https://github.com/user-attachments/assets/451f317d-750d-4701-8fe1-4c9ac34ff0a2" />
