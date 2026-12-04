# Backend Notes

To initialize a new Node.js project, use the command -> npm init

To install any package, use the command -> npm install <package_name>

To install any package globally, use the command -> npm install -g <package_name>


## Express.js Commands :-
To install express.js, use the command -> npm install express
To install express.js globally, use the command -> npm install -g express


## To use Modules in Node.js :-
To use modules in Node.js, we need to set the type of our project to `module` in the package.json file like this -> `"type": "module"`
So we can use the `import` and `export` statements in our project.


## To Use Environment Variables (.env) :-
create a `.env` file in the root directory and install the `dotenv` package using the command -> `npm install dotenv`

Where you want to use the environment variables, require the `dotenv` package and call the `config()` method at the top of your file like this -> `require('dotenv').config()`

To access the environment variables, use `process.env.<variable_name>`



## How to Create Our Own API in Backend & Connect it to Frontend :-

index.js file in backend folder

```javascript
const express = require('express');
const app = express();

app.get('/api/data', (req, res) => {
  res.send('<h1>Hello from the backend!</h1>');
})

app.listen(3000, () => {
  console.log('Server is running on port 3000');
})
```

Now lets come to Frontend ->

App.jsx
```javascript
import axios from 'axios'
import { useState , useEffect } from 'react'

const App = () => {

  const [Jokes, setJokes] = useState([])

  useEffect(() => {
    axios.get('/api/data')
      .then(response => {
        setJokes(response.data);
      })
      .catch(error => {
        console.error('Error fetching jokes:', error);
      });
  });

  return (
    <div>
      <h1>This is My APP</h1>

      <h2>Jokes : </h2>
      {Jokes.map((joke) => 
          <h4 key={joke.id}> - {joke.joke}</h4>
      )}

    </div>
  )
}

export default App
```

To fetch data from our backend API we need to make Proxy in our frontend vite.config.js file

```javascript
import { defineConfig } from 'vite'
import react from '@vitejs/plugin-react'  


export default defineConfig({
  plugins: [react()],
  server: {
    proxy: {
      '/api': 'http://localhost:3000'
    }
  }
})
```
So Whenever we make a request to `/api` from our frontend, it will add https://localhost:3000 in the start of our API URL, which will be proxied to `http://localhost:3000/api` in our backend.


----------------------------------------------------------------------------------------------------

## Project - Youtube Like APP :-

Create a Basic Backend using Node.js and Express.js with the following structure :-

```
npm init
npm install express
npm install dotenv
npm install mongoose
npm install -D nodemon
npm install prettier
```

