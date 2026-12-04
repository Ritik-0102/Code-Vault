const express = require('express'); // OR import express from 'express';
require('dotenv').config() 


const app = express()
const port = 3000

app.get('/', (req, res) => {
  res.send('Hello World!')
})

app.get('/myname', (req, res) => {
  res.send('My name is Ritik')
})

app.get('/login', (req, res) => {
  res.send('<h1> This is Login Page </h1>')
})

app.get('/api/data', (req, res) => {
  const jokes = [
    {
      id: 1,
      joke: "Why don't scientists trust atoms? Because they make up everything!"
    },
    {
      id: 2,
      joke: "What do you call a fake noodle? An impasta!"
    },
    {
      id: 3,
      joke: "Why did the scarecrow win an award? Because he was outstanding in his field!"
    },
    {
      id: 4,
      joke: "What do you call a bear with no teeth? A gummy bear!"
    }
  ];
  res.send(jokes);
})

app.listen(process.env.PORT, () => {
  console.log(`Example app listening on port ${process.env.PORT}`)
})