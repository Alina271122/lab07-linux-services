#!/bin/bash
# Підготовка GitHub Codespace до ЛР7: два "комп'ютери" = два користувачі.
#   PC1 -> student1 (пароль 1111)
#   PC2 -> student2 (пароль 2222)
set -e

echo "=== Встановлення пакетів ==="
sudo apt-get update -qq
sudo apt-get install -y -qq openssh-server openssh-client cron rsyslog iproute2 net-tools gcc make nano

echo "=== Створення користувачів PC1/PC2 ==="
for u in student1:1111 student2:2222; do
  name=${u%%:*}; pass=${u##*:}
  id "$name" &>/dev/null || sudo useradd -m -s /bin/bash "$name"
  echo "$name:$pass" | sudo chpasswd
done

echo "=== Запуск rsyslog (логи sshd і cron) ==="
sudo sed -i 's/^module(load="imklog"/#&/' /etc/rsyslog.conf || true
sudo service rsyslog start || sudo rsyslogd

echo "=== Запуск SSH-сервера на порту 22 ==="
sudo mkdir -p /run/sshd
sudo ssh-keygen -A
sudo pkill -f '/usr/sbin/sshd -p 22' || true
sudo /usr/sbin/sshd -p 22 -o PasswordAuthentication=yes -o PubkeyAuthentication=yes -o KbdInteractiveAuthentication=yes

echo "=== Запуск cron ==="
sudo service cron start

echo
echo "Готово. IP цього 'комп'ютера':"
hostname -I
