<?php
require 'vendor/autoload.php';
use Slim\Factory\AppFactory;

$app = AppFactory::create();
$pdo = new PDO('mysql:host=db;dbname=messaging', 'user', 'pass');

$app->post('/upload', function ($request, $response) {
    $files = $request->getUploadedFiles();
    $file = $files['file'];
    $filename = uniqid() . '_' . $file->getClientFilename();
    $file->moveTo(__DIR__ . '/uploads/' . $filename);
    
    // Save to DB (associate with user/message)
    // ... (add logic here)
    
    return $response->withJson(['path' => $filename]);
});

$app->run();