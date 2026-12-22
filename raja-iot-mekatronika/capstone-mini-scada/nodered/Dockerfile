FROM nodered/node-red:4.0.9

USER root
RUN cd /usr/src/node-red && npm install --no-audit --no-fund node-red-dashboard@3.6.5
USER node-red
