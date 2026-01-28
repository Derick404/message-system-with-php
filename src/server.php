<?php
require 'vendor/autoload.php';
use Ratchet\MessageComponentInterface;
use Ratchet\ConnectionInterface;
use Ratchet\Server\IoServer;
use Ratchet\Http\HttpServer;
use Ratchet\WebSocket\WsServer;

class Chat implements MessageComponentInterface {
    protected $clients;
    protected $pdo;

    public function __construct() {
        $this->clients = new \SplObjectStorage;
        $this->pdo = new PDO('mysql:host=db;dbname=messaging', 'user', 'pass');
    }

    public function onOpen(ConnectionInterface $conn) {
        $this->clients->attach($conn);
    }

    public function onMessage(ConnectionInterface $from, $msg) {
        $data = json_decode($msg, true);
        if ($data['type'] == 'register') {
            // Store user name (simplified; add validation)
            $stmt = $this->pdo->prepare("INSERT INTO users (name) VALUES (?) ON DUPLICATE KEY UPDATE id=id");
            $stmt->execute([$data['name']]);
            $userId = $this->pdo->lastInsertId();
            $from->userId = $userId;
            $from->name = $data['name'];
        } elseif ($data['type'] == 'message') {
            // Save message
            $stmt = $this->pdo->prepare("INSERT INTO messages (user_id, content) VALUES (?, ?)");
            $stmt->execute([$from->userId, $data['content']]);
            // Broadcast with sender name
            foreach ($this->clients as $client) {
                $client->send(json_encode(['name' => $from->name, 'content' => $data['content']]));
            }
        }
    }

    public function onClose(ConnectionInterface $conn) {
        $this->clients->detach($conn);
    }

    public function onError(ConnectionInterface $conn, \Exception $e) {
        $conn->close();
    }
}

$server = IoServer::factory(
    new HttpServer(
        new WsServer(
            new Chat()
        )
    ),
    8081
);
$server->run();