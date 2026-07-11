# nginx:alpine es un servidor web listo para usar, muy liviano (~40 MB).
FROM nginx:1.27-alpine

# nginx sirve por defecto lo que encuentre en esta carpeta interna.
# Copiamos ahí index.html, css/, js/ y assets/.
COPY . /usr/share/nginx/html

# Puerto interno donde escucha nginx (se re-mapea en docker-compose.yml).
EXPOSE 80

# No hace falta CMD: la imagen ya trae nginx configurado para arrancar solo.