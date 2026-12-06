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

## Data Modeling :-

```
import mongoose from 'mongoose'

const userSchema = new mongoose.Schema({
  name: {
    type: String,
    required: true
  },
  email: {
    type: String,
    required: true,
    unique: true
  },
  password: {
    type: String,
    required: true
  }
},
{
  timestamps: true
})

export default mongoose.model('User', userSchema)

```

we will use Moon Modeler to create our data model for our backend.
https://www.datensen.com/products/moon-modeler/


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

### Now we see How to Connect our Backend to MongoDB Database using Mongoose :-

DB/index.js file in backend folder ->

```javascript
import mongoose from 'mongoose';
import { DB_NAME } from './constants.js';

const connectDB = async () => {
    try {
        const connectionInstance = await mongoose.connect(`${process.env.MONGODB_URI}/${DB_NAME}`)

        console.log(`MongDB Database Connected Successfully. DB Host: ${connectionInstance.connection.host}`);

    } catch (error) {
        console.log("Failed to connect to the database", error)
        process.exit(1)
    }
}

export default connectDB;

```

index.js file in backend folder ->

```javascript
import 'dotenv/config';
import connectDB from './DB/index.js';


connectDB()
.then(() => {
    app.listen(process.env.PORT || 3000, () => {
        console.log(`⚙️ Server is running on port ${process.env.PORT || 3000}`);
    })
})
.catch((error) => {
    console.log("Failed to connect to the database", error)
    process.exit(1)
})

```

### Now we will install some packages to handle cookies and CORS in our backend.

npm install cookie-parser
npm install cors

To use Cors in our backend ->

app.use(cors({
    origin: 'http://localhost:5173', // Replace with your frontend URL
    credentials: true, // Allow cookies to be sent
}));

To use Cookie Parser in our backend ->

app.use(cookieParser());


### Now we will create Utility functions :-

1. To handle async requests in our backend :-

Utils/asyncHandler.js file in backend folder ->

```javascript

const asyncHandler = (requestHandler) => {
    return (req, res, next) => {
        Promise.resolve(requestHandler(req, res, next)).catch((err) => next(err))
    }
}

```

2. To handle API Errors & Responses in our backend :-

We are going to create two utility classes, one for handling API errors and another for handling API responses. In the `ApiError` class, we will define properties such as `statusCode`, `message`, `errors`, and `stack`. The constructor will initialize these properties based on the provided parameters. The `ApiResponse` class will have properties like `statusCode`, `data`, and `message`, and it will determine the success of the response based on the status code.

Utils/ApiError.js file in backend folder ->

```javascript

class ApiError extends Error {
    constructor(
        statusCode,
        message= "Something went wrong",
        errors = [],
        stack = ""
    ){
        super(message)
        this.statusCode = statusCode
        this.data = null
        this.message = message
        this.success = false;
        this.errors = errors

        if (stack) {
            this.stack = stack
        } else{
            Error.captureStackTrace(this, this.constructor)
        }

    }
}

export {ApiError}

```

Utils/ApiResponse.js file in backend folder ->

```javascript

class ApiResponse {
    constructor(statusCode, data, message = "Success"){
        this.statusCode = statusCode
        this.data = data
        this.message = message
        this.success = statusCode < 400
    }
}

export { ApiResponse }

```

