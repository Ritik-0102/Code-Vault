// It is important to load the environment variables before importing any other modules that depend on them. Therefore, we import 'dotenv/config' at the very beginning of the file. This ensures that all environment variables are available for use in the application.

// this is old way of importing dotenv, but it is not recommended anymore
// require('dotenv').config();

// this is the new way of importing dotenv, and it is recommended to use this way
import 'dotenv/config';
import connectDB from './DB/index.js';



// Approach 1: using Promises (.then() and .catch()) to handle the asynchronous operation of connecting to the database and starting the server.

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






// Approach 2:

// import 'dotenv/config';
// import mongoose from 'mongoose';
// import express from 'express';
// import { DB_NAME } from './constants.js';

// const app = express();

// This is the IIFE (Immediately Invoked Function Expression) that connects to the database and starts the server

// (async () => {
//     try {
//         const connectionInstance = await mongoose.connect(`${process.env.MONGODB_URI}/${DB_NAME}`)

//         console.log(`MongDB Database Connected Successfully. DB Host: ${connectionInstance.connection.host}`);

//         app.listen(process.env.PORT , () => {
//             console.log(`Server is running on port ${process.env.PORT}`);
//         })

//     } 
//     catch (error) {
//         console.error("Failed to connect to the database", error)
//         process.exit(1)
//     }
// })()